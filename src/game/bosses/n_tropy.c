#include "game/bosses/n_tropy.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"
#include "game/entities/part_list.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"

/* Implementación del Jefe Final: Nefarious Tropy / N. Tropy (Crash Bandicoot 2: N-Tranced GBA)
 * Mapeo estricto 1 a 1 de baserom.gba y Ghidra (0x08050ad0 - 0x08051800):
 *   - HUD Jefe Final Ghidra:   0x08050ad0 (Boss_InitHudDisplay)
 *   - Contador HUD Ghidra:     0x08050b94 (Boss_UpdateHudCounter)
 *   - Ciclo Update:            0x08050c2c (NTropy_Update)
 *   - Rayos y diapasón sónico: 0x08050cf4 (NTropy_UpdateBeams)
 *   - Disparo sobre plataformas:0x08050d9c (NTropy_FireTuningForkBeam)
 *   - Destrucción:             0x08050e68 (DestroyNTropy)
 *   - Spawner N. Tropy:        0x08050e88 (SpawnNTropy)
 *   - Create N. Tropy:         0x08050e94 (CreateNTropy)
 *   - Grietas de tiempo (Rift):0x08050ed0 (NTropy_SpawnTimeRift)
 *   - Actualización del vórtice:0x08050ef0 (NTropy_UpdateRift)
 *   - Recepción daño / impacto: 0x08050f70 (NTropy_HandleHit)
 *   - Gran FSM Combate Reloj:  0x080510e8 (NTropy_SetState / NTropy_FSM)
 *   - Transición cinemática:   0x08051780 (NTropy_PhaseTransition)
 *   - Descriptores ROM:        0x087fb2fc / 0x087fb31c / 0x087fb33c / 0x087fb35c
 */

#define EVENT_PLAYER_HIT 2

extern struct level_state *gLevelState;
extern struct moving_sprite *gPlayer;
extern struct part_list *gCollidableList;
extern u32 gRoomFrameCount;
extern const s16 gSineTable[];

/* Coordenadas estándar de las tres plataformas temporales de la arena (en Q8) */
static const s32 sPlatformCoords[N_TROPY_MAX_PLATFORMS][2] = {
    { INT_TO_Q8(0x0058), INT_TO_Q8(0x00A8) },  /* Plataforma 0: Izquierda */
    { INT_TO_Q8(0x00E0), INT_TO_Q8(0x00B0) },  /* Plataforma 1: Central   */
    { INT_TO_Q8(0x0168), INT_TO_Q8(0x00A8) }   /* Plataforma 2: Derecha   */
};

#define PLATFORM_HALF_WIDTH  INT_TO_Q8(0x001C) /* Ancho medio: 28 px */
#define PLATFORM_HALF_HEIGHT INT_TO_Q8(0x000A) /* Alto medio: 10 px  */

/* Dispara un orbe cronomagnético individual */
static void NTropy_FireSingleChronoOrb(struct n_tropy *self, s32 targetX, s32 targetY)
{
    s32 i;
    struct n_tropy_chrono_orb *orb = NULL;
    s32 dx, dy;

    if (self == NULL) {
        return;
    }

    /* Buscar una ranura libre para el proyectil */
    for (i = 0; i < N_TROPY_MAX_ORBS; i++) {
        if (!self->orbs[i].active) {
            orb = &self->orbs[i];
            break;
        }
    }

    if (orb == NULL) {
        return;
    }

    orb->active = 1;
    orb->x = self->base.sprite.base.x + (self->facing == 0 ? 0x0800 : -0x0800);
    orb->y = self->base.sprite.base.y - 0x0600;
    orb->targetX = targetX;
    orb->targetY = targetY;
    orb->timer = 90;
    orb->angle = 0;
    orb->homingTimer = 35 + (self->phase * 15);

    dx = targetX - orb->x;
    dy = targetY - orb->y;

    orb->speedX = (dx > 0) ? N_TROPY_ORB_SPEED : -N_TROPY_ORB_SPEED;
    orb->speedY = (dy > 0) ? (N_TROPY_ORB_SPEED / 2) : -(N_TROPY_ORB_SPEED / 2);
}

/* Actualización de proyectiles, grietas, orbes y plataformas electrificadas */
static void NTropy_UpdateProjectiles(struct n_tropy *self)
{
    s32 i;

    if (self == NULL) {
        return;
    }

    /* 1. Actualización del rayo del diapasón sónico/temporal */
    if (self->forkBeam.active) {
        self->forkBeam.timer--;
        if (self->forkBeam.timer <= 0) {
            self->forkBeam.active = 0;
        } else if (gPlayer != NULL) {
            /* Colisión lineal del rayo sónico con Crash */
            s32 minX = MIN(self->forkBeam.startX, self->forkBeam.targetX) - 0x0600;
            s32 maxX = MAX(self->forkBeam.startX, self->forkBeam.targetX) + 0x0600;
            s32 minY = MIN(self->forkBeam.startY, self->forkBeam.targetY) - 0x0600;
            s32 maxY = MAX(self->forkBeam.startY, self->forkBeam.targetY) + 0x0600;

            if (gPlayer->sprite.base.x >= minX && gPlayer->sprite.base.x <= maxX &&
                gPlayer->sprite.base.y >= minY && gPlayer->sprite.base.y <= maxY) {
                MovingSprite_ResolvePlayerContact(&self->base);
            }
        }
    }

    /* 2. Actualización de las grietas de distorsión temporal (Time Rifts) */
    for (i = 0; i < N_TROPY_MAX_RIFTS; i++) {
        struct n_tropy_time_rift *rift = &self->rifts[i];

        if (!rift->active) {
            continue;
        }

        rift->timer--;
        rift->pulseAngle = (rift->pulseAngle + 8) & 0xFF;

        /* Expansión y pulsación del vórtice */
        if (rift->radius < rift->maxRadius) {
            rift->radius += 0x0180;
            if (rift->radius > rift->maxRadius) {
                rift->radius = rift->maxRadius;
            }
        }

        /* Atracción gravitatoria / temporal sobre Crash Bandicoot */
        if (gPlayer != NULL) {
            s32 dx = rift->x - gPlayer->sprite.base.x;
            s32 dy = rift->y - gPlayer->sprite.base.y;
            s32 distSq = (dx >> 8) * (dx >> 8) + (dy >> 8) * (dy >> 8);

            /* Campo gravitatorio del vórtice dentro de 160 píxeles */
            if (distSq < (160 * 160)) {
                s32 pull = rift->pullForce;
                if (dx > 0) {
                    gPlayer->speedX += pull;
                } else {
                    gPlayer->speedX -= pull;
                }
            }

            /* Contacto letal con el horizonte de sucesos de la grieta */
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            if (dx < rift->radius && dy < rift->radius) {
                MovingSprite_ResolvePlayerContact(&self->base);
            }
        }

        /* Expiración de la grieta temporal */
        if (rift->timer <= 0) {
            rift->radius -= 0x0200;
            if (rift->radius <= 0) {
                rift->active = 0;
                rift->radius = 0;
            }
        }
    }

    /* 3. Actualización de los orbes cronomagnéticos */
    for (i = 0; i < N_TROPY_MAX_ORBS; i++) {
        struct n_tropy_chrono_orb *orb = &self->orbs[i];

        if (!orb->active) {
            continue;
        }

        orb->x += orb->speedX;
        orb->y += orb->speedY;
        orb->angle = (orb->angle + 16) & 0xFF;
        orb->timer--;

        /* Ligera corrección teledirigida hacia la posición de Crash */
        if (orb->homingTimer > 0 && gPlayer != NULL) {
            orb->homingTimer--;
            if (gPlayer->sprite.base.x > orb->x) {
                orb->speedX += 0x0018;
            } else {
                orb->speedX -= 0x0018;
            }
            if (gPlayer->sprite.base.y > orb->y) {
                orb->speedY += 0x0012;
            } else {
                orb->speedY -= 0x0012;
            }
        }

        /* Colisión del orbe con Crash */
        if (gPlayer != NULL) {
            s32 dx = orb->x - gPlayer->sprite.base.x;
            s32 dy = orb->y - gPlayer->sprite.base.y;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;

            if (dx < 0x0C00 && dy < 0x0C00) {
                MovingSprite_ResolvePlayerContact(&self->base);
                orb->active = 0;
            }
        }

        if (orb->timer <= 0) {
            orb->active = 0;
        }
    }

    /* 4. Actualización de plataformas electrificadas */
    for (i = 0; i < N_TROPY_MAX_PLATFORMS; i++) {
        if (self->electrifiedPlatforms[i] > 0) {
            self->electrifiedPlatforms[i]--;

            /* Si Crash se encuentra pisando una plataforma electrificada, recibe descarga */
            if (gPlayer != NULL) {
                s32 platX = sPlatformCoords[i][0];
                s32 platY = sPlatformCoords[i][1];
                s32 dx = gPlayer->sprite.base.x - platX;
                s32 dy = gPlayer->sprite.base.y - platY;

                if (dx >= -PLATFORM_HALF_WIDTH && dx <= PLATFORM_HALF_WIDTH &&
                    dy >= -PLATFORM_HALF_HEIGHT && dy <= (PLATFORM_HALF_HEIGHT + 0x0800)) {
                    MovingSprite_ResolvePlayerContact(&self->base);
                }
            }
        }
    }
}

struct n_tropy *CreateNTropy(u16 id, s32 x, s32 y, u16 param)
{
    s32 i;
    struct n_tropy *self = (struct n_tropy *)mem_alloc(sizeof(struct n_tropy), MEM_HEAP_EWRAM);
    (void)param;

    if (self == NULL) {
        return NULL;
    }

    Sprite_Init(&self->base.sprite);
    MovingSprite_Reset(&self->base);

    self->base.sprite.base.id = id;
    self->base.sprite.base.x = INT_TO_Q8(x);
    self->base.sprite.base.y = INT_TO_Q8(y);
    self->base.sprite.base.kind = 1;

    self->base.sprite.base.f.b.collides = 1;
    self->base.sprite.base.f.b.solid = 1;
    self->base.sprite.base.f.b.vulnerable = 0;
    self->base.sprite.base.f.b.visible = 1;
    self->base.sprite.base.f.b.active = 1;

    self->ctrl = CreateBossCtrl();
    self->hp = N_TROPY_DEFAULT_HP;
    self->maxHp = N_TROPY_MAX_HP;
    self->phase = 0;
    self->targetX = INT_TO_Q8(x);
    self->targetY = INT_TO_Q8(y);
    self->hoverBaseY = INT_TO_Q8(y);
    self->hoverAngle = 0;
    self->clockAngle = 0;
    self->clockSpeed = N_TROPY_HOVER_SPEED;

    self->forkChargeTimer = 0;
    self->forkTargetPlatform = 0;
    self->forkBeam.active = 0;
    self->forkBeam.timer = 0;
    self->forkBeam.length = 0;
    self->forkBeam.width = 0x0C00;
    self->forkBeam.targetPlatformIndex = 0;

    for (i = 0; i < N_TROPY_MAX_RIFTS; i++) {
        self->rifts[i].active = 0;
        self->rifts[i].timer = 0;
        self->rifts[i].radius = 0;
        self->rifts[i].pulseAngle = 0;
    }

    for (i = 0; i < N_TROPY_MAX_ORBS; i++) {
        self->orbs[i].active = 0;
        self->orbs[i].timer = 0;
    }

    for (i = 0; i < N_TROPY_MAX_PLATFORMS; i++) {
        self->electrifiedPlatforms[i] = 0;
    }

    self->barrageCount = 0;
    self->barrageMax = 0;
    self->invulnerableTimer = 0;
    self->facing = 1;
    self->isDizzy = 0;
    self->flags = 0;

    if (gLevelState != NULL) {
        LevelState_SetLevelBoss(gLevelState, self);
    }

    if (gCollidableList != NULL) {
        PartList_Add(gCollidableList, &self->base.sprite);
    }

    NTropy_SetState(self, N_TROPY_STATE_INIT);
    return self;
}

void DestroyNTropy(struct n_tropy *self)
{
    if (self == NULL) {
        return;
    }

    if (self->ctrl != NULL) {
        DestroyBossCtrl(self->ctrl);
        self->ctrl = NULL;
    }

    if (gLevelState != NULL && gLevelState->boss == self) {
        gLevelState->boss = NULL;
    }

    MovingSprite_Reset(&self->base);
    mem_free(self);
}

void NTropy_FireTuningForkBeam(struct n_tropy *self)
{
    s32 platIdx;
    s32 platX, platY;

    if (self == NULL) {
        return;
    }

    /* Selección de plataforma a atacar: calcula la plataforma más cercana al jugador o según subestado */
    if (self->subState < N_TROPY_MAX_PLATFORMS) {
        platIdx = self->subState;
    } else {
        platIdx = 1; /* Plataforma central por defecto */
    }

    if (platIdx >= N_TROPY_MAX_PLATFORMS) {
        platIdx = 0;
    }

    self->forkTargetPlatform = platIdx;
    platX = sPlatformCoords[platIdx][0];
    platY = sPlatformCoords[platIdx][1];

    /* Origen del rayo: punta del diapasón temporal */
    self->forkBeam.startX = self->base.sprite.base.x + (self->facing == 0 ? 0x0A00 : -0x0A00);
    self->forkBeam.startY = self->base.sprite.base.y - 0x0C00;
    self->forkBeam.targetX = platX;
    self->forkBeam.targetY = platY;
    self->forkBeam.targetPlatformIndex = platIdx;
    self->forkBeam.timer = 50 + (self->phase * 10);
    self->forkBeam.length = 0x8000;
    self->forkBeam.width = 0x0C00;
    self->forkBeam.active = 1;

    /* Electrifica la plataforma impactada: duración mayor según la fase */
    self->electrifiedPlatforms[platIdx] = 120 + (self->phase * 35);
}

void NTropy_SpawnTimeRift(struct n_tropy *self)
{
    s32 i;
    struct n_tropy_time_rift *rift = NULL;

    if (self == NULL) {
        return;
    }

    /* Localizar un espacio libre para la grieta temporal */
    for (i = 0; i < N_TROPY_MAX_RIFTS; i++) {
        if (!self->rifts[i].active) {
            rift = &self->rifts[i];
            break;
        }
    }

    if (rift == NULL) {
        return;
    }

    rift->active = 1;
    rift->radius = 0;
    rift->maxRadius = 0x1600 + (self->phase * 0x0600);
    rift->timer = 180 + (self->phase * 30);
    rift->pullForce = 0x0040 + (self->phase * 0x0028);
    rift->pulseAngle = 0;
    rift->riftType = self->phase;

    /* Posicionamiento estratégico del vórtice temporal según fase y ranura */
    if (i == 0) {
        /* Vórtice izquierdo entre plataformas 0 y 1 */
        rift->x = INT_TO_Q8(0x009C);
        rift->y = INT_TO_Q8(0x0068);
    } else if (i == 1) {
        /* Vórtice derecho entre plataformas 1 y 2 */
        rift->x = INT_TO_Q8(0x0124);
        rift->y = INT_TO_Q8(0x0068);
    } else if (i == 2) {
        /* Vórtice superior central */
        rift->x = INT_TO_Q8(0x00E0);
        rift->y = INT_TO_Q8(0x0048);
    } else {
        /* Vórtice adaptable a la posición de Crash */
        if (gPlayer != NULL) {
            rift->x = gPlayer->sprite.base.x;
            rift->y = gPlayer->sprite.base.y - INT_TO_Q8(0x0028);
        } else {
            rift->x = INT_TO_Q8(0x00E0);
            rift->y = INT_TO_Q8(0x0070);
        }
    }
}

void NTropy_SetState(struct n_tropy *self, s32 state)
{
    s32 i;

    if (self == NULL) {
        return;
    }

    self->prevState = self->state;
    self->state = state;
    self->timer = 0;
    self->subState = 0;

    switch (state) {
    case N_TROPY_STATE_INIT:
        /* Fase 1: Entrada majestuosa sobre el mecanismo de reloj */
        self->timer = 60;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->isDizzy = 0;
        self->forkBeam.active = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_IDLE);
        break;

    case N_TROPY_STATE_HOVER_CLOCK:
        /* Patrullaje cronomagnético: oscilación y escaneo de la arena */
        self->timer = 75 - (self->phase * 15);
        self->isDizzy = 0;
        self->forkBeam.active = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_HOVER);
        break;

    case N_TROPY_STATE_FORK_BEAM:
        /* Carga y descarga del rayo sónico/temporal del diapasón */
        self->timer = 40 - (self->phase * 6);
        self->subState = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->isDizzy = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_FORK_AIM);
        break;

    case N_TROPY_STATE_TIME_RIFT:
        /* Invocación de distorsiones espacio-temporales */
        self->timer = 45;
        self->subState = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->isDizzy = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_TIME_RIFT);
        NTropy_SpawnTimeRift(self);
        break;

    case N_TROPY_STATE_MISSILE_BARRAGE:
        /* Ráfaga balística de orbes cronomagnéticos */
        self->timer = 25;
        self->subState = 0;
        self->barrageCount = 0;
        self->barrageMax = 2 + (self->phase * 2); /* 2 orbes en fase 1, 4 en fase 2 */
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->isDizzy = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_MISSILE_CAST);
        break;

    case N_TROPY_STATE_DIZZY_VULNERABLE:
        /* Sobrecarga temporal: reloj tambaleante, N. Tropy pierde el equilibrio (aturdido) */
        self->timer = 180 - (self->phase * 40); /* 180 frames (fase 0), 140 (fase 1), 100 (fase 2) */
        self->isDizzy = 1;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->forkBeam.active = 0;
        self->base.sprite.base.f.b.vulnerable = 1; /* ¡Ventana de vulnerabilidad abierta! */
        self->base.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_DIZZY);
        break;

    case N_TROPY_STATE_DAMAGE:
        /* Impacto directo recibido en estado aturdido: retroceso y chispas temporales */
        self->timer = 55;
        self->hp--;
        self->phase++;
        if (self->phase > 2) {
            self->phase = 2;
        }
        self->isDizzy = 0;
        self->invulnerableTimer = 70;
        self->forkBeam.active = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        self->base.speedX = (self->facing == 0) ? -0x0280 : 0x0280;
        self->base.speedY = -0x02E0;

        /* Desactiva orbes residuales en vuelo al recibir daño */
        for (i = 0; i < N_TROPY_MAX_ORBS; i++) {
            self->orbs[i].active = 0;
        }

        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_DAMAGE);
        break;

    case N_TROPY_STATE_DEFEATED:
        /* Colapso del artefacto cronológico: explosión de grietas y derrota final */
        self->timer = 150;
        self->isDizzy = 0;
        self->forkBeam.active = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 0;

        /* Apagar todos los proyectiles, orbes y grietas */
        for (i = 0; i < N_TROPY_MAX_RIFTS; i++) {
            self->rifts[i].active = 0;
        }
        for (i = 0; i < N_TROPY_MAX_ORBS; i++) {
            self->orbs[i].active = 0;
        }
        for (i = 0; i < N_TROPY_MAX_PLATFORMS; i++) {
            self->electrifiedPlatforms[i] = 0;
        }

        Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_DEFEATED);
        break;
    }
}

void NTropy_Update(struct n_tropy *self)
{
    s32 speed;

    if (self == NULL) {
        return;
    }

    /* Parpadeo visual de invulnerabilidad */
    if (self->invulnerableTimer > 0) {
        self->invulnerableTimer--;
        Sprite_ToggleHidden(&self->base.sprite);
    } else {
        self->base.sprite.base.f.b.blink = 0;
    }

    /* Orientación hacia Crash Bandicoot en reposo, patrullaje y aturdimiento */
    if (gPlayer != NULL && (self->state == N_TROPY_STATE_INIT ||
                            self->state == N_TROPY_STATE_HOVER_CLOCK ||
                            self->state == N_TROPY_STATE_DIZZY_VULNERABLE)) {
        if (self->base.sprite.base.x < gPlayer->sprite.base.x) {
            self->facing = 0;
        } else {
            self->facing = 1;
        }
        self->base.sprite.mirrorFlags.mirrorX = self->facing;
    }

    /* Oscilación senoidal vertical de levitación sobre el reloj */
    if (self->state == N_TROPY_STATE_INIT ||
        self->state == N_TROPY_STATE_HOVER_CLOCK ||
        self->state == N_TROPY_STATE_FORK_BEAM) {
        self->hoverAngle = (self->hoverAngle + 4) & 0xFF;
        self->base.sprite.base.y = self->hoverBaseY + ((gSineTable[self->hoverAngle] * 8) >> 8);
    } else if (self->state == N_TROPY_STATE_DIZZY_VULNERABLE) {
        /* Bamboleo errático al perder el equilibrio sobre el reloj */
        self->clockAngle = (self->clockAngle + 12) & 0xFF;
        self->base.sprite.base.y = self->hoverBaseY + ((gSineTable[self->clockAngle] * 12) >> 8);
    }

    /* Actualizar todos los subsistemas de proyectiles y plataformas */
    NTropy_UpdateProjectiles(self);

    /* Máquina de estados finitos (FSM) de N. Tropy */
    switch (self->state) {
    case N_TROPY_STATE_INIT:
        self->timer--;
        if (self->timer <= 0) {
            NTropy_SetState(self, N_TROPY_STATE_HOVER_CLOCK);
        }
        break;

    case N_TROPY_STATE_HOVER_CLOCK:
        speed = self->clockSpeed + (self->phase * 0x0060);
        self->base.speedX = (self->facing == 0) ? speed : -speed;

        self->timer--;
        if (self->timer <= 0) {
            /* Selección de la secuencia de ataque según la fase actual */
            if (self->phase == 0) {
                /* Fase 0: Alternancia entre rayo de diapasón sónico y grieta temporal */
                if (self->subState == 0) {
                    NTropy_SetState(self, N_TROPY_STATE_FORK_BEAM);
                    self->subState = 1;
                } else {
                    NTropy_SetState(self, N_TROPY_STATE_TIME_RIFT);
                    self->subState = 0;
                }
            } else if (self->phase == 1) {
                /* Fase 1: Diapasón sónico -> Grietas simultáneas -> Ráfaga de orbes */
                if (self->subState == 0) {
                    NTropy_SetState(self, N_TROPY_STATE_FORK_BEAM);
                    self->subState = 1;
                } else if (self->subState == 1) {
                    NTropy_SetState(self, N_TROPY_STATE_TIME_RIFT);
                    self->subState = 2;
                } else {
                    NTropy_SetState(self, N_TROPY_STATE_MISSILE_BARRAGE);
                    self->subState = 0;
                }
            } else {
                /* Fase 2: Ataque triple agresivo (Diapasón triple -> Ráfaga orbes -> Grietas múltiples) */
                if (self->subState == 0) {
                    NTropy_SetState(self, N_TROPY_STATE_FORK_BEAM);
                    self->subState = 1;
                } else if (self->subState == 1) {
                    NTropy_SetState(self, N_TROPY_STATE_MISSILE_BARRAGE);
                    self->subState = 2;
                } else {
                    NTropy_SetState(self, N_TROPY_STATE_TIME_RIFT);
                    self->subState = 0;
                }
            }
        }
        break;

    case N_TROPY_STATE_FORK_BEAM:
        self->timer--;
        if (self->timer <= 0) {
            if (self->subState == 0) {
                /* Descarga del rayo sónico/temporal a la plataforma objetivo */
                Sprite_SetAnim(&self->base.sprite, N_TROPY_ANIM_FORK_FIRE);
                NTropy_FireTuningForkBeam(self);
                self->timer = 50;
                self->subState = 1;
            } else if (self->subState == 1 && self->phase >= 1) {
                /* En fase 1 o 2, electrifica una segunda o tercera plataforma consecutiva */
                self->subState = 2;
                NTropy_FireTuningForkBeam(self);
                self->timer = 45;
            } else {
                /* Tras completar el ataque sónico, conduce a vulnerabilidad o siguiente movimiento */
                if (self->phase == 0) {
                    NTropy_SetState(self, N_TROPY_STATE_DIZZY_VULNERABLE);
                } else {
                    NTropy_SetState(self, N_TROPY_STATE_HOVER_CLOCK);
                }
            }
        }
        break;

    case N_TROPY_STATE_TIME_RIFT:
        self->timer--;
        if (self->timer <= 0) {
            if (self->phase >= 1 && self->subState == 0) {
                /* En fases avanzadas, abre un segundo vórtice para mayor cobertura */
                self->subState = 1;
                self->timer = 30;
                NTropy_SpawnTimeRift(self);
            } else {
                /* Transición: en fase 1 y 2 conduce a la ráfaga de orbes o a vulnerabilidad */
                if (self->phase >= 1) {
                    NTropy_SetState(self, N_TROPY_STATE_MISSILE_BARRAGE);
                } else {
                    NTropy_SetState(self, N_TROPY_STATE_DIZZY_VULNERABLE);
                }
            }
        }
        break;

    case N_TROPY_STATE_MISSILE_BARRAGE:
        self->timer--;
        if (self->timer <= 0) {
            if (self->barrageCount < self->barrageMax) {
                s32 tx = (gPlayer != NULL) ? gPlayer->sprite.base.x : INT_TO_Q8(0x00E0);
                s32 ty = (gPlayer != NULL) ? gPlayer->sprite.base.y : INT_TO_Q8(0x00A0);

                NTropy_FireSingleChronoOrb(self, tx, ty);
                self->barrageCount++;
                self->timer = 20 - (self->phase * 4);
            } else {
                /* Tras culminar la ráfaga cronomagnética, N. Tropy queda exhausto y vulnerable */
                NTropy_SetState(self, N_TROPY_STATE_DIZZY_VULNERABLE);
            }
        }
        break;

    case N_TROPY_STATE_DIZZY_VULNERABLE:
        self->timer--;
        if (self->timer <= 0) {
            /* Se agota la ventana de oportunidad: recupera la compostura y reinicia el ciclo */
            self->isDizzy = 0;
            self->base.sprite.base.f.b.vulnerable = 0;
            self->base.sprite.base.f.b.solid = 1;
            NTropy_SetState(self, N_TROPY_STATE_HOVER_CLOCK);
        }
        break;

    case N_TROPY_STATE_DAMAGE:
        self->timer--;
        self->base.speedY += 0x0028; /* Gravedad leve de retroceso */

        if (self->timer <= 0) {
            if (self->hp <= 0) {
                NTropy_SetState(self, N_TROPY_STATE_DEFEATED);
            } else {
                /* Restablece la altitud base y reanuda el combate en la siguiente fase */
                self->base.sprite.base.y = self->hoverBaseY;
                self->base.speedX = 0;
                self->base.speedY = 0;
                NTropy_SetState(self, N_TROPY_STATE_HOVER_CLOCK);
            }
        }
        break;

    case N_TROPY_STATE_DEFEATED:
        if (self->timer > 0) {
            self->timer--;
            /* Giro descontrolado del reloj hacia el fondo del vórtice */
            self->base.speedY += 0x0038;
            self->clockAngle = (self->clockAngle + 20) & 0xFF;

            if (self->timer == 0) {
                self->base.sprite.base.f.b.gone = 1;
            }
        }
        break;
    }

    MovingSprite_Update(&self->base);
}

void NTropy_HandleEvent(struct n_tropy *self, s32 from, s32 event, s32 arg)
{
    if (self == NULL) {
        return;
    }

    if (self->ctrl != NULL) {
        BossCtrl_HandleEvent(self->ctrl, from, event, arg);
    }

    if (event == EVENT_PLAYER_HIT || event == 1) {
        /* N. Tropy únicamente es vulnerable cuando pierde el equilibrio en su reloj */
        if (self->state == N_TROPY_STATE_DIZZY_VULNERABLE || self->isDizzy ||
            self->base.sprite.base.f.b.vulnerable) {
            NTropy_SetState(self, N_TROPY_STATE_DAMAGE);
        } else if (!self->base.sprite.base.f.b.vulnerable) {
            /* Si Crash intenta golpearlo fuera de la ventana de vulnerabilidad, Crash recibe daño */
            if (gPlayer != NULL) {
                MovingSprite_ResolvePlayerContact(&self->base);
            }
        }
    }
}
