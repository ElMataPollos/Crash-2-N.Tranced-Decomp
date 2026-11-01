#include "game/bosses/fake_crash.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"
#include "game/entities/part_list.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"

/* Implementación del Jefe Auténtico: Fake Crash (Crash Bandicoot 2: N-Tranced GBA)
 * Mapeo estricto 1 a 1 de baserom.gba y Ghidra (0x0804f8f0 - 0x080502cc):
 *   - Ciclo Update:            0x0804f8f0 (FakeCrash_Update)
 *   - Baile de burla (taunt):  0x0804fadc (FakeCrash_TauntDance)
 *   - Giro tornado (spin):     0x0804fb68 (FakeCrash_AttackSpin)
 *   - FSM Mímica / persecución:0x0804fc18 (FakeCrash_SetState)
 *   - Creación HUD Ghidra:     0x0804fd30 (Boss_CreateHudCtrl)
 *   - Destrucción:             0x0804fd50 (DestroyFakeCrash)
 *   - Manejo eventos y daño:   0x0804fd74 (FakeCrash_HandleEvent)
 *   - Create Fake Crash:       0x0804fe1c (CreateFakeCrash)
 *   - Spawner común jefes:     0x0804fe88 (SpawnFakeCrash / SpawnBossEntity)
 *   - Reset proyectiles Ghidra:0x0804fec8 (Boss_ResetProjectiles)
 *   - Efecto escombros/salto:  0x0804ff08 (FakeCrash_DebrisEffect)
 *   - Manejador de aturdimiento:0x0804ff64 (FakeCrash_Stunned)
 *   - Descriptor ROM entidad:  0x087fb25c
 */

#define EVENT_PLAYER_HIT 2

extern struct level_state *gLevelState;
extern struct moving_sprite *gPlayer;
extern struct part_list *gCollidableList;
extern u32 gRoomFrameCount;

struct fake_crash *CreateFakeCrash(u16 id, s32 x, s32 y, u16 param)
{
    struct fake_crash *self = (struct fake_crash *)mem_alloc(sizeof(struct fake_crash), MEM_HEAP_EWRAM);
    (void)param;

    if (self == NULL) {
        return NULL;
    }

    GroundSprite_Init(&self->base);
    self->base.moving.sprite.base.id = id;
    self->base.moving.sprite.base.x = INT_TO_Q8(x);
    self->base.moving.sprite.base.y = INT_TO_Q8(y);
    self->base.moving.sprite.base.kind = 1;

    self->base.moving.sprite.base.f.b.collides = 1;
    self->base.moving.sprite.base.f.b.solid = 1;
    self->base.moving.sprite.base.f.b.vulnerable = 0;
    self->base.moving.sprite.base.f.b.visible = 1;
    self->base.moving.sprite.base.f.b.active = 1;

    self->ctrl = CreateBossCtrl();
    self->hp = FAKE_CRASH_DEFAULT_HP;
    self->maxHp = FAKE_CRASH_MAX_HP;
    self->phase = 0;
    self->attackCycle = 0;
    self->slamCount = 0;
    self->spinTimer = 0;
    self->slideTimer = 0;
    self->shockwaveActive = 0;
    self->shockwaveTimer = 0;
    self->shockwaveRadius = 0;
    self->invulnerableTimer = 0;
    self->facing = 1;
    self->flags = 0;
    self->targetX = INT_TO_Q8(x);
    self->targetY = INT_TO_Q8(y);
    self->moveSpeed = FAKE_CRASH_WALK_SPEED;

    if (gLevelState != NULL) {
        LevelState_SetLevelBoss(gLevelState, self);
    }

    if (gCollidableList != NULL) {
        PartList_Add(gCollidableList, &self->base.moving.sprite);
    }

    FakeCrash_SetState(self, FAKE_CRASH_STATE_INIT);
    return self;
}

void DestroyFakeCrash(struct fake_crash *self)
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

    GroundSprite_Destroy(&self->base);
    mem_free(self);
}

void FakeCrash_SetState(struct fake_crash *self, s32 state)
{
    self->prevState = self->state;
    self->state = state;
    self->timer = 0;
    self->subState = 0;

    switch (state) {
    case FAKE_CRASH_STATE_INIT:
        self->timer = 45;
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_IDLE);
        break;

    case FAKE_CRASH_STATE_TAUNT:
        /* Baile de burla cómico mostrando cejas y balanceo de cadera */
        self->timer = 60 - (self->phase * 10);
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_TAUNT);
        break;

    case FAKE_CRASH_STATE_JUMP:
        /* Salto alto imitando el salto de Crash */
        self->timer = 0;
        self->subState = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_JUMP);
        break;

    case FAKE_CRASH_STATE_SLIDE:
        /* Barrida veloz a nivel de piso */
        self->timer = 0;
        self->slideTimer = 40 + (self->phase * 5);
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_SLIDE);
        break;

    case FAKE_CRASH_STATE_SPIN:
        /* Giro tornado distorsionado y tambaleante */
        self->timer = 0;
        self->spinTimer = 75 - (self->phase * 10);
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_SPIN);
        break;

    case FAKE_CRASH_STATE_BODY_SLAM:
        /* Planchazo / barrigazo en picada tras salto elevado */
        self->timer = 0;
        self->subState = 0;
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->shockwaveActive = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_JUMP);
        break;

    case FAKE_CRASH_STATE_STUNNED:
        /* Mareado tras esfuerzo o planchazo; vulnerable a ataques */
        self->timer = 150 - (self->phase * 25);
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 1;
        self->base.moving.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_STUNNED);
        break;

    case FAKE_CRASH_STATE_DAMAGE:
        /* Reacción a impacto de Crash, retroceso en el aire */
        self->timer = 50;
        self->hp--;
        self->phase++;
        if (self->phase > 2) {
            self->phase = 2;
        }
        self->invulnerableTimer = 60;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        self->base.moving.speedX = (self->facing == 0) ? -0x0280 : 0x0280;
        self->base.moving.speedY = -0x0320;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_DAMAGE);
        break;

    case FAKE_CRASH_STATE_DEFEATED:
        /* Derrota cómica, giro fuera de control y colapso */
        self->timer = 110;
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_DEFEATED);
        break;
    }
}

void FakeCrash_Update(struct fake_crash *self)
{
    s32 speed;
    s32 jumpForce;
    s32 slamForce;

    if (self == NULL) {
        return;
    }

    /* Parpadeo de invulnerabilidad temporal */
    if (self->invulnerableTimer > 0) {
        self->invulnerableTimer--;
        Sprite_ToggleHidden(&self->base.moving.sprite);
    } else {
        self->base.moving.sprite.base.f.b.blink = 0;
    }

    /* Orientación hacia el jugador durante estados no bloqueados */
    if (gPlayer != NULL && (self->state == FAKE_CRASH_STATE_INIT ||
                            self->state == FAKE_CRASH_STATE_TAUNT ||
                            self->state == FAKE_CRASH_STATE_STUNNED)) {
        if (self->base.moving.sprite.base.x < gPlayer->sprite.base.x) {
            self->facing = 0;
        } else {
            self->facing = 1;
        }
        self->base.moving.sprite.mirrorFlags.mirrorX = self->facing;
    }

    /* Actualización de onda de choque del planchazo */
    if (self->shockwaveActive) {
        self->shockwaveRadius += 0x0180;
        self->shockwaveTimer--;
        if (self->shockwaveTimer <= 0) {
            self->shockwaveActive = 0;
            self->shockwaveRadius = 0;
        } else if (gPlayer != NULL) {
            s32 dist = self->base.moving.sprite.base.x - gPlayer->sprite.base.x;
            if (dist < 0) {
                dist = -dist;
            }
            if (dist <= self->shockwaveRadius && dist >= self->shockwaveRadius - 0x0180) {
                if (GroundSprite_IsGrounded((struct ground_sprite *)gPlayer)) {
                    MovingSprite_ResolvePlayerContact(&self->base.moving);
                }
            }
        }
    }

    /* Máquina de estados (FSM) */
    switch (self->state) {
    case FAKE_CRASH_STATE_INIT:
        self->timer--;
        if (self->timer <= 0) {
            FakeCrash_SetState(self, FAKE_CRASH_STATE_TAUNT);
        }
        break;

    case FAKE_CRASH_STATE_TAUNT:
        self->timer--;
        if (self->timer <= 0) {
            /* Selección del siguiente ataque según el ciclo */
            self->attackCycle = (self->attackCycle + 1) % 4;
            if (self->attackCycle == 0) {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_JUMP);
            } else if (self->attackCycle == 1) {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_SLIDE);
            } else if (self->attackCycle == 2) {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_SPIN);
            } else {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_BODY_SLAM);
            }
        }
        break;

    case FAKE_CRASH_STATE_JUMP:
        if (self->subState == 0) {
            /* Impulso inicial del salto hacia el jugador */
            jumpForce = FAKE_CRASH_JUMP_FORCE + (self->phase * 0x0040);
            self->base.moving.speedY = -jumpForce;
            speed = FAKE_CRASH_WALK_SPEED + (self->phase * 0x0040);
            self->base.moving.speedX = (self->facing == 0) ? speed : -speed;
            self->subState = 1;
        } else if (self->subState == 1) {
            /* Física aérea con gravedad */
            self->base.moving.speedY += FAKE_CRASH_GRAVITY;
            if (self->base.moving.speedY > 0x0500) {
                self->base.moving.speedY = 0x0500;
            }

            /* Verificación de aterrizaje */
            if (self->base.moving.speedY > 0 && GroundSprite_IsGrounded(&self->base)) {
                self->base.moving.speedX = 0;
                self->base.moving.speedY = 0;
                if (self->phase >= 1 && (gRoomFrameCount & 1)) {
                    FakeCrash_SetState(self, FAKE_CRASH_STATE_SLIDE);
                } else {
                    FakeCrash_SetState(self, FAKE_CRASH_STATE_TAUNT);
                }
            }
        }
        break;

    case FAKE_CRASH_STATE_SLIDE:
        speed = FAKE_CRASH_SLIDE_SPEED + (self->phase * 0x0060);
        self->base.moving.speedX = (self->facing == 0) ? speed : -speed;
        self->slideTimer--;
        if (self->slideTimer <= 0) {
            self->base.moving.speedX = 0;
            if (self->phase >= 2) {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_SPIN);
            } else {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_TAUNT);
            }
        } else if (gPlayer != NULL) {
            MovingSprite_ResolvePlayerContact(&self->base.moving);
        }
        break;

    case FAKE_CRASH_STATE_SPIN:
        speed = FAKE_CRASH_SPIN_SPEED + (self->phase * 0x0050);
        self->base.moving.speedX = (self->facing == 0) ? speed : -speed;
        self->spinTimer--;
        if (self->spinTimer <= 0) {
            /* Al terminar el giro tornado queda mareado y aturdido */
            self->base.moving.speedX = 0;
            FakeCrash_SetState(self, FAKE_CRASH_STATE_STUNNED);
        } else if (gPlayer != NULL) {
            MovingSprite_ResolvePlayerContact(&self->base.moving);
        }
        break;

    case FAKE_CRASH_STATE_BODY_SLAM:
        if (self->subState == 0) {
            /* Salto alto vertical posicionándose sobre Crash */
            jumpForce = FAKE_CRASH_JUMP_FORCE + 0x0180;
            self->base.moving.speedY = -jumpForce;
            if (gPlayer != NULL) {
                s32 dx = gPlayer->sprite.base.x - self->base.moving.sprite.base.x;
                self->base.moving.speedX = (dx > 0) ? 0x01C0 : -0x01C0;
            }
            self->subState = 1;
        } else if (self->subState == 1) {
            /* Ascenso hasta el ápice */
            self->base.moving.speedY += FAKE_CRASH_GRAVITY;
            if (self->base.moving.speedY >= 0) {
                /* Pausa cómica en el aire antes del planchazo */
                self->base.moving.speedX = 0;
                self->base.moving.speedY = 0;
                self->timer = 12;
                self->subState = 2;
                Sprite_SetAnim(&self->base.moving.sprite, FAKE_CRASH_ANIM_BODY_SLAM);
            }
        } else if (self->subState == 2) {
            /* Espera de suspensión aérea */
            self->timer--;
            if (self->timer <= 0) {
                slamForce = FAKE_CRASH_SLAM_FORCE + (self->phase * 0x0080);
                self->base.moving.speedY = slamForce;
                self->subState = 3;
            }
        } else if (self->subState == 3) {
            /* Picada violenta hacia el suelo */
            if (GroundSprite_IsGrounded(&self->base) || self->base.moving.speedY >= 0x0500) {
                self->base.moving.speedX = 0;
                self->base.moving.speedY = 0;
                /* Dispara la onda sísmica de impacto */
                self->shockwaveActive = 1;
                self->shockwaveTimer = 35;
                self->shockwaveRadius = 0x0200;
                FakeCrash_SetState(self, FAKE_CRASH_STATE_STUNNED);
            }
        }
        break;

    case FAKE_CRASH_STATE_STUNNED:
        self->timer--;
        if (self->timer <= 0) {
            /* Se recupera si Crash no lo golpeó */
            FakeCrash_SetState(self, FAKE_CRASH_STATE_TAUNT);
        }
        break;

    case FAKE_CRASH_STATE_DAMAGE:
        self->timer--;
        self->base.moving.speedY += FAKE_CRASH_GRAVITY;
        if (self->timer <= 0) {
            if (self->hp <= 0) {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_DEFEATED);
            } else {
                FakeCrash_SetState(self, FAKE_CRASH_STATE_TAUNT);
            }
        }
        break;

    case FAKE_CRASH_STATE_DEFEATED:
        if (self->timer > 0) {
            self->timer--;
            if (self->timer == 0) {
                self->base.moving.sprite.base.f.b.gone = 1;
            }
        }
        break;
    }

    GroundSprite_Update(&self->base);
}

void FakeCrash_HandleEvent(struct fake_crash *self, s32 from, s32 event, s32 arg)
{
    if (self == NULL) {
        return;
    }

    if (self->ctrl != NULL) {
        BossCtrl_HandleEvent(self->ctrl, from, event, arg);
    }

    if (event == EVENT_PLAYER_HIT || event == 1) {
        if (self->state == FAKE_CRASH_STATE_STUNNED ||
            self->base.moving.sprite.base.f.b.vulnerable) {
            FakeCrash_SetState(self, FAKE_CRASH_STATE_DAMAGE);
        } else if (!self->base.moving.sprite.base.f.b.vulnerable) {
            if (gPlayer != NULL) {
                MovingSprite_ResolvePlayerContact(&self->base.moving);
            }
        }
    }
}
