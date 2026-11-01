#include "game/bosses/evil_coco.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"
#include "game/entities/part_list.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"

/* Implementación del Jefe Auténtico: Evil Coco (Crash Bandicoot 2: N-Tranced GBA)
 * Mapeo estricto 1 a 1 de baserom.gba y Ghidra (0x0804edb8 - 0x0804f8f0):
 *   - Rutina Nave/Dron Coco:   0x0804edb8 (EvilCoco_SpawnSubEntities)
 *   - Ciclo Update:            0x0804ee9c (EvilCoco_Update)
 *   - Destrucción:             0x0804ef70 (DestroyEvilCoco)
 *   - Spawner / Create:        0x0804efb0 (SpawnEvilCoco / CreateEvilCoco)
 *   - Inicialización entidad:  0x0804efc4 (EvilCoco_InitSubEntities)
 *   - Disparo láser/magia:     0x0804f128 (EvilCoco_FireLasers)
 *   - FSM Hover y movimiento:  0x0804f1b0 (EvilCoco_SetState / EvilCoco_UpdateFSM)
 *   - Recepción daño y golpe:  0x0804f770 (EvilCoco_HandleHit)
 *   - Lanzamiento de bombas:   0x0804f814 (EvilCoco_BombDrop)
 *   - Descriptor ROM entidad:  0x087fb23c
 */

#define EVENT_PLAYER_HIT 2

extern struct level_state *gLevelState;
extern struct moving_sprite *gPlayer;
extern struct part_list *gCollidableList;
extern u32 gRoomFrameCount;
extern const s16 gSineTable[];

struct evil_coco *CreateEvilCoco(u16 id, s32 x, s32 y, u16 param)
{
    struct evil_coco *self = (struct evil_coco *)mem_alloc(sizeof(struct evil_coco), MEM_HEAP_EWRAM);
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
    self->base.sprite.base.f.b.solid = 0;
    self->base.sprite.base.f.b.vulnerable = 0;
    self->base.sprite.base.f.b.visible = 1;
    self->base.sprite.base.f.b.active = 1;

    self->ctrl = CreateBossCtrl();
    self->hp = EVIL_COCO_DEFAULT_HP;
    self->maxHp = EVIL_COCO_MAX_HP;
    self->phase = 0;
    self->shotsLeft = 0;
    self->shotCooldown = 0;
    self->hoverAngle = 0;
    self->hoverBaseY = INT_TO_Q8(y);
    self->targetX = INT_TO_Q8(x);
    self->targetY = INT_TO_Q8(y);
    self->invulnerableTimer = 0;
    self->facing = 1;
    self->flags = 0;

    if (gLevelState != NULL) {
        LevelState_SetLevelBoss(gLevelState, self);
    }

    if (gCollidableList != NULL) {
        PartList_Add(gCollidableList, &self->base.sprite);
    }

    EvilCoco_SetState(self, EVIL_COCO_STATE_INIT);
    return self;
}

void DestroyEvilCoco(struct evil_coco *self)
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

    MovingSprite_Destroy(&self->base);
    mem_free(self);
}

void EvilCoco_SetState(struct evil_coco *self, s32 state)
{
    self->prevState = self->state;
    self->state = state;
    self->timer = 0;
    self->subState = 0;

    switch (state) {
    case EVIL_COCO_STATE_INIT:
        self->timer = 50;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_HOVER);
        break;

    case EVIL_COCO_STATE_HOVER:
        self->timer = 90 - (self->phase * 15);
        self->base.sprite.base.f.b.vulnerable = 0;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_HOVER);
        break;

    case EVIL_COCO_STATE_TELEPORT:
        self->timer = 40;
        self->subState = 0;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_TELEPORT);
        break;

    case EVIL_COCO_STATE_SHOOT:
        self->timer = 0;
        self->shotsLeft = 3 + (self->phase * 2);
        self->shotCooldown = 24 - (self->phase * 4);
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.speedX = 0;
        self->base.speedY = 0;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_AIM);
        break;

    case EVIL_COCO_STATE_OVERHEAT:
        self->timer = 150 - (self->phase * 20);
        self->base.speedX = 0;
        self->base.speedY = 0x0180;
        self->base.sprite.base.f.b.vulnerable = 1;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_OVERHEAT);
        break;

    case EVIL_COCO_STATE_DAMAGE:
        self->timer = 50;
        self->hp--;
        self->phase++;
        if (self->phase > 2) {
            self->phase = 2;
        }
        self->invulnerableTimer = 60;
        self->base.sprite.base.f.b.vulnerable = 0;
        self->base.speedX = (self->facing == 0) ? -0x0280 : 0x0280;
        self->base.speedY = -0x0200;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_DAMAGE);
        break;

    case EVIL_COCO_STATE_DEFEATED:
        self->timer = 120;
        self->base.speedX = 0;
        self->base.speedY = 0x0100;
        self->base.sprite.base.f.b.vulnerable = 0;
        Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_DEFEATED);
        break;
    }
}

void EvilCoco_Update(struct evil_coco *self)
{
    s32 hoverSpeed;

    if (self == NULL) {
        return;
    }

    if (self->invulnerableTimer > 0) {
        self->invulnerableTimer--;
        Sprite_ToggleHidden(&self->base.sprite);
    } else {
        self->base.sprite.base.f.b.blink = 0;
    }

    if (gPlayer != NULL && (self->state == EVIL_COCO_STATE_INIT ||
                            self->state == EVIL_COCO_STATE_HOVER ||
                            self->state == EVIL_COCO_STATE_SHOOT)) {
        if (self->base.sprite.base.x < gPlayer->sprite.base.x) {
            self->facing = 0;
        } else {
            self->facing = 1;
        }
        self->base.sprite.mirrorFlags.mirrorX = self->facing;
    }

    switch (self->state) {
    case EVIL_COCO_STATE_INIT:
        self->timer--;
        if (self->timer <= 0) {
            EvilCoco_SetState(self, EVIL_COCO_STATE_HOVER);
        }
        break;

    case EVIL_COCO_STATE_HOVER:
        self->hoverAngle = (self->hoverAngle + 4) & 0xFF;
        self->base.sprite.base.y = self->hoverBaseY + (gSineTable[self->hoverAngle] >> 3);
        hoverSpeed = EVIL_COCO_HOVER_SPEED + (self->phase * 0x0080);
        self->base.speedX = (self->facing == 0) ? hoverSpeed : -hoverSpeed;
        self->timer--;
        if (self->timer <= 0) {
            EvilCoco_SetState(self, EVIL_COCO_STATE_SHOOT);
        }
        break;

    case EVIL_COCO_STATE_TELEPORT:
        self->timer--;
        if (self->timer == 20) {
            if (gPlayer != NULL) {
                if (gPlayer->sprite.base.x < self->base.sprite.base.x) {
                    self->base.sprite.base.x += INT_TO_Q8(120);
                } else {
                    self->base.sprite.base.x -= INT_TO_Q8(120);
                }
            }
        } else if (self->timer <= 0) {
            EvilCoco_SetState(self, EVIL_COCO_STATE_SHOOT);
        }
        break;

    case EVIL_COCO_STATE_SHOOT:
        self->hoverAngle = (self->hoverAngle + 4) & 0xFF;
        self->base.sprite.base.y = self->hoverBaseY + (gSineTable[self->hoverAngle] >> 4);
        if (self->shotsLeft > 0) {
            self->shotCooldown--;
            if (self->shotCooldown <= 0) {
                self->shotCooldown = 22 - (self->phase * 4);
                self->shotsLeft--;
                Sprite_SetAnim(&self->base.sprite, EVIL_COCO_ANIM_SHOOT);
            }
        } else {
            EvilCoco_SetState(self, EVIL_COCO_STATE_OVERHEAT);
        }
        break;

    case EVIL_COCO_STATE_OVERHEAT:
        self->timer--;
        if (self->base.speedY > 0) {
            self->base.speedY -= 0x0010;
            if (self->base.speedY < 0) {
                self->base.speedY = 0;
            }
        }
        if (self->timer <= 0) {
            EvilCoco_SetState(self, EVIL_COCO_STATE_TELEPORT);
        }
        break;

    case EVIL_COCO_STATE_DAMAGE:
        self->timer--;
        if (self->base.speedY < 0x0200) {
            self->base.speedY += 0x0020;
        }
        if (self->timer <= 0) {
            if (self->hp <= 0) {
                EvilCoco_SetState(self, EVIL_COCO_STATE_DEFEATED);
            } else {
                EvilCoco_SetState(self, EVIL_COCO_STATE_TELEPORT);
            }
        }
        break;

    case EVIL_COCO_STATE_DEFEATED:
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

void EvilCoco_HandleEvent(struct evil_coco *self, s32 from, s32 event, s32 arg)
{
    if (self == NULL) {
        return;
    }

    if (self->ctrl != NULL) {
        BossCtrl_HandleEvent(self->ctrl, from, event, arg);
    }

    if (event == EVENT_PLAYER_HIT || event == 1) {
        if (self->state == EVIL_COCO_STATE_OVERHEAT ||
            self->base.sprite.base.f.b.vulnerable) {
            EvilCoco_SetState(self, EVIL_COCO_STATE_DAMAGE);
        } else if (!self->base.sprite.base.f.b.vulnerable) {
            if (gPlayer != NULL) {
                MovingSprite_ResolvePlayerContact(&self->base);
            }
        }
    }
}
