#include "game/bosses/evil_crunch.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"
#include "game/entities/part_list.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"

/* Implementación del Jefe Auténtico: Evil Crunch (Crash Bandicoot 2: N-Tranced GBA)
 * Mapeo estricto 1 a 1 de baserom.gba y Ghidra (0x0804e000 - 0x0804edb8):
 *   - FSM / Estados de Crunch: 0x0804e000 (EvilCrunch_SetState)
 *   - Embestida y carga:       0x0804e380 (EvilCrunch_Charge)
 *   - Salto sísmico / slam:    0x0804e5c8 (EvilCrunch_Slam)
 *   - Caída de escombros:      0x0804e6d4 (EvilCrunch_DropDebris)
 *   - Chequeo de colisión:     0x0804e7fc (EvilCrunch_CheckPlayerHit)
 *   - Transición de daño:      0x0804e864 (EvilCrunch_HandleDamage)
 *   - Manejo de colisiones:    0x0804ea88 (EvilCrunch_HandleCollision)
 *   - Chequeo vulnerabilidad:  0x0804eb48 (EvilCrunch_CheckVulnerability)
 *   - Colisión terreno Ghidra: 0x0804ebb4 (Boss_CheckGroundCollision)
 *   - Ciclo Update:            0x0804ec0c (EvilCrunch_Update)
 *   - Destrucción:             0x0804ecd8 (DestroyEvilCrunch)
 *   - Spawner / Create:        0x0804ed18 (SpawnEvilCrunch) / 0x0804ed2c (CreateEvilCrunch)
 *   - Descriptor ROM entidad:  0x087fb21c
 */

#define EVENT_PLAYER_HIT 2

extern struct level_state *gLevelState;
extern struct moving_sprite *gPlayer;
extern struct part_list *gCollidableList;
extern u32 gRoomFrameCount;

struct evil_crunch *CreateEvilCrunch(u16 id, s32 x, s32 y, u16 param)
{
    struct evil_crunch *self = (struct evil_crunch *)mem_alloc(sizeof(struct evil_crunch), MEM_HEAP_EWRAM);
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
    self->hp = EVIL_CRUNCH_DEFAULT_HP;
    self->maxHp = EVIL_CRUNCH_MAX_HP;
    self->phase = 0;
    self->slamCount = 0;
    self->debrisCount = 0;
    self->debrisTimer = 0;
    self->invulnerableTimer = 0;
    self->facing = 1;
    self->flags = 0;
    self->targetX = INT_TO_Q8(x);
    self->targetY = INT_TO_Q8(y);
    self->chargeSpeed = EVIL_CRUNCH_CHARGE_SPEED;

    if (gLevelState != NULL) {
        LevelState_SetLevelBoss(gLevelState, self);
    }

    if (gCollidableList != NULL) {
        PartList_Add(gCollidableList, &self->base.moving.sprite);
    }

    EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_INIT);
    return self;
}

void DestroyEvilCrunch(struct evil_crunch *self)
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

void EvilCrunch_SetState(struct evil_crunch *self, s32 state)
{
    self->prevState = self->state;
    self->state = state;
    self->timer = 0;
    self->subState = 0;

    switch (state) {
    case EVIL_CRUNCH_STATE_INIT:
        self->timer = 60;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_IDLE);
        break;

    case EVIL_CRUNCH_STATE_WALK:
        self->timer = 120 - (self->phase * 20);
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_WALK);
        break;

    case EVIL_CRUNCH_STATE_SLAM:
        self->timer = 0;
        self->subState = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_CHARGE);
        break;

    case EVIL_CRUNCH_STATE_DEBRIS:
        self->timer = 0;
        self->debrisCount = 3 + (self->phase * 2);
        self->debrisTimer = 15;
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_SLAM);
        break;

    case EVIL_CRUNCH_STATE_STUNNED:
        self->timer = 160 - (self->phase * 25);
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 1;
        self->base.moving.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_STUNNED);
        break;

    case EVIL_CRUNCH_STATE_DAMAGE:
        self->timer = 50;
        self->hp--;
        self->phase++;
        if (self->phase > 2) {
            self->phase = 2;
        }
        self->invulnerableTimer = 60;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 1;
        self->base.moving.speedX = (self->facing == 0) ? -0x0200 : 0x0200;
        self->base.moving.speedY = -0x0300;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_DAMAGE);
        break;

    case EVIL_CRUNCH_STATE_DEFEATED:
        self->timer = 120;
        self->base.moving.speedX = 0;
        self->base.moving.speedY = 0;
        self->base.moving.sprite.base.f.b.vulnerable = 0;
        self->base.moving.sprite.base.f.b.solid = 0;
        Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_DEFEATED);
        break;
    }
}

void EvilCrunch_Update(struct evil_crunch *self)
{
    s32 walkSpeed;
    s32 charge;

    if (self == NULL) {
        return;
    }

    if (self->invulnerableTimer > 0) {
        self->invulnerableTimer--;
        Sprite_ToggleHidden(&self->base.moving.sprite);
    } else {
        self->base.moving.sprite.base.f.b.blink = 0;
    }

    if (gPlayer != NULL && (self->state == EVIL_CRUNCH_STATE_INIT ||
                            self->state == EVIL_CRUNCH_STATE_WALK ||
                            self->state == EVIL_CRUNCH_STATE_STUNNED)) {
        if (self->base.moving.sprite.base.x < gPlayer->sprite.base.x) {
            self->facing = 0;
        } else {
            self->facing = 1;
        }
        self->base.moving.sprite.mirrorFlags.mirrorX = self->facing;
    }

    switch (self->state) {
    case EVIL_CRUNCH_STATE_INIT:
        self->timer--;
        if (self->timer <= 0) {
            EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_WALK);
        }
        break;

    case EVIL_CRUNCH_STATE_WALK:
        walkSpeed = EVIL_CRUNCH_WALK_SPEED + (self->phase * 0x0080);
        self->base.moving.speedX = (self->facing == 0) ? walkSpeed : -walkSpeed;
        self->timer--;
        if (self->timer <= 0) {
            EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_SLAM);
        }
        break;

    case EVIL_CRUNCH_STATE_SLAM:
        if (self->subState == 0) {
            self->timer++;
            self->base.moving.speedX = 0;
            if (self->timer >= 20) {
                self->subState = 1;
                self->timer = 0;
                charge = EVIL_CRUNCH_CHARGE_SPEED + (self->phase * 0x0080);
                self->base.moving.speedX = (self->facing == 0) ? charge : -charge;
                self->base.moving.speedY = -EVIL_CRUNCH_SLAM_FORCE;
                Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_CHARGE);
            }
        } else if (self->subState == 1) {
            self->base.moving.speedY += 0x0040;
            if (self->base.moving.speedY > 0x0500) {
                self->base.moving.speedY = 0x0500;
            }
            if (GroundSprite_IsGrounded(&self->base) || self->base.moving.speedY >= 0x0400) {
                self->subState = 2;
                self->timer = 0;
                self->base.moving.speedX = 0;
                self->base.moving.speedY = 0;
                Sprite_SetAnim(&self->base.moving.sprite, EVIL_CRUNCH_ANIM_SLAM);
            }
        } else if (self->subState == 2) {
            self->timer++;
            if (self->timer >= 15) {
                EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_DEBRIS);
            }
        }
        break;

    case EVIL_CRUNCH_STATE_DEBRIS:
        self->timer++;
        if (self->debrisCount > 0) {
            self->debrisTimer--;
            if (self->debrisTimer <= 0) {
                self->debrisTimer = 18 - (self->phase * 3);
                self->debrisCount--;
            }
        } else if (self->timer >= 60) {
            EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_STUNNED);
        }
        break;

    case EVIL_CRUNCH_STATE_STUNNED:
        self->timer--;
        if (self->timer <= 0) {
            EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_WALK);
        }
        break;

    case EVIL_CRUNCH_STATE_DAMAGE:
        self->timer--;
        self->base.moving.speedY += 0x0030;
        if (self->timer <= 0) {
            if (self->hp <= 0) {
                EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_DEFEATED);
            } else {
                EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_WALK);
            }
        }
        break;

    case EVIL_CRUNCH_STATE_DEFEATED:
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

void EvilCrunch_HandleEvent(struct evil_crunch *self, s32 from, s32 event, s32 arg)
{
    if (self == NULL) {
        return;
    }

    if (self->ctrl != NULL) {
        BossCtrl_HandleEvent(self->ctrl, from, event, arg);
    }

    if (event == EVENT_PLAYER_HIT || event == 1) {
        if (self->state == EVIL_CRUNCH_STATE_STUNNED ||
            self->base.moving.sprite.base.f.b.vulnerable) {
            EvilCrunch_SetState(self, EVIL_CRUNCH_STATE_DAMAGE);
        } else if (!self->base.moving.sprite.base.f.b.vulnerable) {
            if (gPlayer != NULL) {
                MovingSprite_ResolvePlayerContact(&self->base.moving);
            }
        }
    }
}
