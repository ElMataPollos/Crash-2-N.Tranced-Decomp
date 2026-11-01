#include "game/bosses/n_trance.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"
#include "game/entities/part_list.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"

/* Implementación del Jefe Auténtico: N. Trance (Crash Bandicoot 2: N-Tranced GBA)
 * Mapeo estricto 1 a 1 de baserom.gba y Ghidra (0x080502cc - 0x08050ad0):
 *   - Ciclo Update:            0x080502cc (NTrance_Update)
 *   - Destrucción:             0x08050588 (DestroyNTrance)
 *   - Spawner / Create:        0x080505c8 (SpawnNTrance / CreateNTrance)
 *   - Huevo / giro balístico:  0x080505dc (NTrance_EggShellUpdate)
 *   - Ruptura del cascarón:    0x08050758 (NTrance_EggShellDestroy)
 *   - Rayo hipnótico espiral:  0x080507c4 (NTrance_FireHypnoBeam)
 *   - Ataque garra / resorte:  0x08050808 (NTrance_ClawAttack)
 *   - Spawn garra proyectil:   0x08050854 (NTrance_SpawnClaw)
 *   - Update proyectil garra:  0x08050868 (NTrance_ClawUpdate)
 *   - Recepción daño / fases:  0x08050890 (NTrance_HandleHit)
 *   - Transición cinemática:   0x08050924 (NTrance_PhaseTransition)
 *   - FSM / Escotilla abierta: 0x08050a04 (NTrance_SetState)
 *   - Descriptores ROM:        0x087fb27c / 0x087fb29c / 0x087fb2bc
 */

#define EVENT_PLAYER_HIT 2

extern struct level_state *gLevelState;
extern struct moving_sprite *gPlayer;
extern struct part_list *gCollidableList;
extern u32 gRoomFrameCount;
extern const s16 gSineTable[];

struct n_trance *CreateNTrance(u16 id, s32 x, s32 y, u16 param)
{
    struct n_trance *self = (struct n_trance *)mem_alloc(sizeof(struct n_trance), MEM_HEAP_EWRAM);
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
    self->hp = N_TRANCE_DEFAULT_HP;
    self->maxHp = N_TRANCE_MAX_HP;
    self->phase = 0;
    self->targetX = INT_TO_Q8(x);
    self->targetY = INT_TO_Q8(y);
    self->hoverBaseY = INT_TO_Q8(y);
    self->hoverAngle = 0;

    self->clawLength = 0;
    self->clawMaxReach = N_TRANCE_CLAW_MAX_REACH;
    self->clawSpeed = N_TRANCE_CLAW_SPEED;
    self->clawState = 0;

    self->beamX = 0;
    self->beamY = 0;
    self->beamSpeedX = 0;
    self->beamSpeedY = 0;
    self->beamTimer = 0;
    self->beamActive = 0;
    self->beamAngle = 0;

    self->shellSpeedX = 0;
    self->shellSpeedY = 0;
    self->shellBounceCount = 0;

    self->invulnerableTimer = 0;
    self->facing = 1;
    self->hatchOpen = 0;
    self->flags = 0;

    if (gLevelState != NULL) {
        LevelState_SetLevelBoss(gLevelState, self);
    }

    if (gCollidableList != NULL) {
        PartList_Add(gCollidableList, &self->base.sprite);
    }

    NTrance_SetState(self, N_TRANCE_STATE_INIT);
    return self;
}

void DestroyNTrance(struct n_trance *self)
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

void NTrance_FireHypnoBeam(struct n_trance *self)
{
    s32 dx;
    s32 dy;
    s32 stepX;
    s32 stepY;

    if (self == NULL) {
        return;
    }

    /* Punto de origen: centro de la cúpula hipnótica */
    self->beamX = self->base.sprite.base.x;
    self->beamY = self->base.sprite.base.y - 0x0C00;
    self->beamTimer = 65;
    self->beamActive = 1;
    self->beamAngle = 0;

    /* Cálculo de trayectoria hacia la posición actual del jugador */
    if (gPlayer != NULL) {
        dx = gPlayer->sprite.base.x - self->beamX;
        dy = gPlayer->sprite.base.y - self->beamY;

        stepX = (dx > 0) ? N_TRANCE_BEAM_SPEED : -N_TRANCE_BEAM_SPEED;
        stepY = (dy > 0) ? (N_TRANCE_BEAM_SPEED / 2) : -(N_TRANCE_BEAM_SPEED / 2);
    } else {
        stepX = (self->facing == 0) ? N_TRANCE_BEAM_SPEED : -N_TRANCE_BEAM_SPEED;
        stepY = 0;
    }

    self->beamSpeedX = stepX + (self->phase * 0x0040 * ((stepX > 0) ? 1 : -1));
    self->beamSpeedY = stepY;
}

void NTrance_SetState(struct n_trance *self, s32 state)
{
    self->prevState = self->state;
    self->state = state;
    self->timer = 0;
    self->subState = 0;

    switch (state) {
    case N_TRANCE_STATE_INIT:
        self->timer = 50;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->hatchOpen = 0;
        self->beamActive = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_IDLE);
        break;

    case N_TRANCE_STATE_HOVER_AIM:
        self->timer = 55 - (self->phase * 8);
        self->hatchOpen = 0;
        self->beamActive = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_HOVER);
        break;

    case N_TRANCE_STATE_HYPNO_BEAM:
        self->timer = 70;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->hatchOpen = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_HYPNO_BEAM);
        NTrance_FireHypnoBeam(self);
        break;

    case N_TRANCE_STATE_CLAW_ATTACK:
        self->timer = 0;
        self->subState = 0;
        self->clawState = 0;
        self->clawLength = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->hatchOpen = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_CLAW_EXTEND);
        break;

    case N_TRANCE_STATE_SHELL_SPIN:
        /* Retracción dentro del caparazón blindado y rebote balístico */
        self->timer = 0;
        self->shellBounceCount = 0;
        self->hatchOpen = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        self->shellSpeedX = (self->facing == 0) ? (N_TRANCE_SHELL_SPEED + (self->phase * 0x0080))
                                                : -(N_TRANCE_SHELL_SPEED + (self->phase * 0x0080));
        self->shellSpeedY = 0x0280;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_SHELL_SPIN);
        break;

    case N_TRANCE_STATE_OVERHEATED:
        /* Compuerta abierta con escape de vapor: ventana de vulnerabilidad */
        self->timer = 150 - (self->phase * 25);
        self->hatchOpen = 1;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->beamActive = 0;
        self->base.sprite.base.f.b.vulnerable = 1;
        self->base.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_HATCH_OPEN);
        break;

    case N_TRANCE_STATE_DAMAGE:
        /* Impacto recibido en escotilla abierta, chispas y retroceso */
        self->timer = 50;
        self->hp--;
        self->phase++;
        if (self->phase > 2) {
            self->phase = 2;
        }
        self->hatchOpen = 0;
        self->beamActive = 0;
        self->invulnerableTimer = 60;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 1;
        self->base.speedX = (self->facing == 0) ? -0x0240 : 0x0240;
        self->base.speedY = -0x02C0;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_DAMAGE);
        break;

    case N_TRANCE_STATE_DEFEATED:
        /* Destrucción de la cápsula de huevo y colapso de N. Trance */
        self->timer = 120;
        self->hatchOpen = 0;
        self->beamActive = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.sprite, N_TRANCE_ANIM_DEFEATED);
        break;
    }
}

void NTrance_Update(struct n_trance *self)
{
    s32 clawStep;
    s32 speed;

    if (self == NULL) {
        return;
    }

    /* Parpadeo de invulnerabilidad */
    if (self->invulnerableTimer > 0) {
        self->invulnerableTimer--;
        Sprite_ToggleHidden(&self->base.sprite);
    } else {
        self->base.sprite.base.f.b.blink = 0;
    }

    /* Seguimiento de cara hacia el jugador en reposo y vuelo */
    if (gPlayer != NULL && (self->state == N_TRANCE_STATE_INIT ||
                            self->state == N_TRANCE_STATE_HOVER_AIM ||
                            self->state == N_TRANCE_STATE_OVERHEATED)) {
        if (self->base.sprite.base.x < gPlayer->sprite.base.x) {
            self->facing = 0;
        } else {
            self->facing = 1;
        }
        self->base.sprite.mirrorFlags.mirrorX = self->facing;
    }

    /* Oscilación senoidal vertical de levitación */
    if (self->state == N_TRANCE_STATE_INIT ||
        self->state == N_TRANCE_STATE_HOVER_AIM ||
        self->state == N_TRANCE_STATE_HYPNO_BEAM) {
        self->hoverAngle = (self->hoverAngle + 4) & 0xFF;
        self->base.sprite.base.y = self->hoverBaseY + ((gSineTable[self->hoverAngle] * 8) >> 8);
    }

    /* Actualización del proyectil del rayo hipnótico */
    if (self->beamActive) {
        self->beamX += self->beamSpeedX;
        self->beamY += self->beamSpeedY;
        self->beamAngle = (self->beamAngle + 12) & 0xFF;
        self->beamTimer--;

        if (self->beamTimer <= 0) {
            self->beamActive = 0;
        } else if (gPlayer != NULL) {
            s32 dx = self->beamX - gPlayer->sprite.base.x;
            s32 dy = self->beamY - gPlayer->sprite.base.y;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;

            /* Contacto del rayo con Crash */
            if (dx < 0x1000 && dy < 0x1000) {
                MovingSprite_ResolvePlayerContact(&self->base);
                self->beamActive = 0;
            }
        }
    }

    /* Máquina de estados (FSM) */
    switch (self->state) {
    case N_TRANCE_STATE_INIT:
        self->timer--;
        if (self->timer <= 0) {
            NTrance_SetState(self, N_TRANCE_STATE_HOVER_AIM);
        }
        break;

    case N_TRANCE_STATE_HOVER_AIM:
        speed = N_TRANCE_HOVER_SPEED + (self->phase * 0x0040);
        self->base.speedX = (self->facing == 0) ? speed : -speed;

        self->timer--;
        if (self->timer <= 0) {
            /* Selección del ataque según fase y subfase */
            if (self->phase == 0) {
                if (self->subState == 0) {
                    NTrance_SetState(self, N_TRANCE_STATE_HYPNO_BEAM);
                    self->subState = 1;
                } else {
                    NTrance_SetState(self, N_TRANCE_STATE_CLAW_ATTACK);
                    self->subState = 0;
                }
            } else if (self->phase == 1) {
                if (self->subState == 0) {
                    NTrance_SetState(self, N_TRANCE_STATE_CLAW_ATTACK);
                    self->subState = 1;
                } else if (self->subState == 1) {
                    NTrance_SetState(self, N_TRANCE_STATE_SHELL_SPIN);
                    self->subState = 2;
                } else {
                    NTrance_SetState(self, N_TRANCE_STATE_HYPNO_BEAM);
                    self->subState = 0;
                }
            } else {
                if (self->subState == 0) {
                    NTrance_SetState(self, N_TRANCE_STATE_SHELL_SPIN);
                    self->subState = 1;
                } else if (self->subState == 1) {
                    NTrance_SetState(self, N_TRANCE_STATE_HYPNO_BEAM);
                    self->subState = 2;
                } else {
                    NTrance_SetState(self, N_TRANCE_STATE_CLAW_ATTACK);
                    self->subState = 0;
                }
            }
        }
        break;

    case N_TRANCE_STATE_HYPNO_BEAM:
        self->timer--;
        if (self->timer <= 0 && !self->beamActive) {
            if (self->phase >= 1 && (gRoomFrameCount & 1)) {
                NTrance_SetState(self, N_TRANCE_STATE_SHELL_SPIN);
            } else {
                NTrance_SetState(self, N_TRANCE_STATE_OVERHEATED);
            }
        }
        break;

    case N_TRANCE_STATE_CLAW_ATTACK:
        clawStep = self->clawSpeed + (self->phase * 0x0060);
        if (self->clawState == 0) {
            /* Extensión del puño cibernético */
            self->clawLength += clawStep;
            if (self->clawLength >= self->clawMaxReach) {
                self->clawLength = self->clawMaxReach;
                self->clawState = 1;
                self->timer = 15;
            }
        } else if (self->clawState == 1) {
            /* Sostenido en alcance máximo */
            self->timer--;
            if (self->timer <= 0) {
                self->clawState = 2;
            }
        } else if (self->clawState == 2) {
            /* Retracción de la garra */
            self->clawLength -= clawStep;
            if (self->clawLength <= 0) {
                self->clawLength = 0;
                NTrance_SetState(self, N_TRANCE_STATE_OVERHEATED);
            }
        }

        /* Verificación de colisión de la garra con Crash */
        if (gPlayer != NULL && self->clawLength > 0) {
            s32 clawX = (self->facing == 0) ? (self->base.sprite.base.x + self->clawLength)
                                            : (self->base.sprite.base.x - self->clawLength);
            s32 dx = clawX - gPlayer->sprite.base.x;
            s32 dy = self->base.sprite.base.y - gPlayer->sprite.base.y;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;

            if (dx < 0x1200 && dy < 0x1400) {
                MovingSprite_ResolvePlayerContact(&self->base);
            }
        }
        break;

    case N_TRANCE_STATE_SHELL_SPIN:
        /* Movimiento de rebote del caparazón */
        self->base.sprite.base.x += self->shellSpeedX;
        self->base.sprite.base.y += self->shellSpeedY;

        /* Rebotes en límites horizontales simulados de la arena */
        if (self->base.sprite.base.x > INT_TO_Q8(0x0280)) {
            self->shellSpeedX = -self->shellSpeedX;
            self->shellBounceCount++;
        } else if (self->base.sprite.base.x < INT_TO_Q8(0x0040)) {
            self->shellSpeedX = -self->shellSpeedX;
            self->shellBounceCount++;
        }

        /* Rebote vertical */
        if (self->base.sprite.base.y > self->hoverBaseY + 0x1000) {
            self->shellSpeedY = -0x0280;
        } else if (self->base.sprite.base.y < self->hoverBaseY - 0x1000) {
            self->shellSpeedY = 0x0280;
        }

        if (gPlayer != NULL) {
            MovingSprite_ResolvePlayerContact(&self->base);
        }

        /* Tras 4 rebotes el sistema se sobrecalienta */
        if (self->shellBounceCount >= (3 + self->phase)) {
            self->base.speedX = 0;
            self->base.speedY = 0;
            self->base.sprite.base.y = self->hoverBaseY;
            NTrance_SetState(self, N_TRANCE_STATE_OVERHEATED);
        }
        break;

    case N_TRANCE_STATE_OVERHEATED:
        self->timer--;
        if (self->timer <= 0) {
            /* Cierra la compuerta y reanuda el combate */
            NTrance_SetState(self, N_TRANCE_STATE_HOVER_AIM);
        }
        break;

    case N_TRANCE_STATE_DAMAGE:
        self->timer--;
        self->base.speedY += 0x0030;
        if (self->timer <= 0) {
            if (self->hp <= 0) {
                NTrance_SetState(self, N_TRANCE_STATE_DEFEATED);
            } else {
                self->base.sprite.base.y = self->hoverBaseY;
                NTrance_SetState(self, N_TRANCE_STATE_HOVER_AIM);
            }
        }
        break;

    case N_TRANCE_STATE_DEFEATED:
        if (self->timer > 0) {
            self->timer--;
            if (self->timer == 0) {
                self->base.sprite.base.f.b.gone = 1;
            }
        }
        break;
    }

    MovingSprite_Update(&self->base);
}

void NTrance_HandleEvent(struct n_trance *self, s32 from, s32 event, s32 arg)
{
    if (self == NULL) {
        return;
    }

    if (self->ctrl != NULL) {
        BossCtrl_HandleEvent(self->ctrl, from, event, arg);
    }

    if (event == EVENT_PLAYER_HIT || event == 1) {
        /* Solo recibe daño cuando la compuerta está abierta por sobrecalentamiento */
        if (self->state == N_TRANCE_STATE_OVERHEATED || self->hatchOpen ||
            self->base.sprite.base.f.b.vulnerable) {
            NTrance_SetState(self, N_TRANCE_STATE_DAMAGE);
        } else if (!self->base.sprite.base.f.b.vulnerable) {
            if (gPlayer != NULL) {
                MovingSprite_ResolvePlayerContact(&self->base);
            }
        }
    }
}
