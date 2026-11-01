#include "core.h"
#include "engine/sys/memory.h"
#include "engine/util/math_util.h"
#include "game/objects/pickups.h"
#include "game/level/level_state.h"
#include "game/ui/hud.h"

/* Objeto de Vida Extra (`ExtraLife`)
 * Flota o salta en el sitio hasta que Crash lo toca y vuela hacia el marcador de vidas
 * en la esquina superior derecha (`x = 180, y = 12`).
 */

extern struct moving_sprite *gPlayer;
extern struct level_state *gLevelState;
extern struct hud *gHud;
extern struct sprite_renderer *gSpriteRenderer;
extern struct part_list *gTouchableList;
extern const s32 gSineTable[];
extern const s32 gExtraLifeHopWidths[3];

extern void PlaySfx(u32 sfxId);

void ExtraLife_CheckPickup(struct pickup_obj *self)
{
    struct aabb box;
    struct aabb playerBox;

    if (self->mode != PICKUP_MODE_BOB && self->phase <= 0x16)
        return;
    if ((self->sprite.base.f.flags >> ENTITY_BIT_TOUCHED) & 1)
        return;
    if (!((self->sprite.base.f.flags >> ENTITY_BIT_CONTACT) & 1))
        return;

    box = Sprite_GetAnimHitbox(&self->sprite);
    playerBox = Sprite_GetAnimHitbox(&gPlayer->sprite);
    if (AabbOverlaps(&playerBox, &box)) {
        self->sprite.base.f.b.bit3 = 1;
        ExtraLife_PickUp(self, 0);
    }
}

void ExtraLife_PickUp(struct pickup_obj *self, u8 randomize)
{
    s32 dx, dy, outX, outY, newX, newY;

    PlaySfx(0x2E);
    self->sprite.affine = 0xA0;

    if (randomize) {
        u32 rv = (u32)rand();
        self->counter = (u8)(rv & 1);
        dx = INT_TO_Q8((rv & 0x7F) + 0x24);
        dy = INT_TO_Q8((rv & 0x1F) + 0x10);
        self->state = PICKUP_STATE_FLY_OFF;
    } else {
        dx = INT_TO_Q8(180);
        dy = INT_TO_Q8(12);
        self->state = PICKUP_STATE_TO_HUD;
        if (gHud != NULL)
            Hud_ShowLives(gHud);
    }

    self->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
    self->sprite.screenSpace = 1;

    WorldToScreen(&self->sprite.base, Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), &outX, &outY);
    newX = INT_TO_Q8(outX);
    self->sprite.base.x = newX;
    self->velX = -FixedDiv(newX - dx, INT_TO_Q8(20));
    newY = INT_TO_Q8(outY);
    self->sprite.base.y = newY;
    self->velY = -FixedDiv(newY - dy, INT_TO_Q8(20));
}

void ExtraLife_Update(struct pickup_obj *self)
{
    if (self->state == PICKUP_STATE_TO_HUD) {
        self->sprite.base.x += self->velX;
        self->sprite.base.y += self->velY;
        if (Q8_TO_INT(self->sprite.base.x) <= 180 && Q8_TO_INT(self->sprite.base.y) <= 12) {
            PlaySfx(0x2D);
            LevelState_AddLives(gLevelState, 1);
            self->sprite.base.f.b.gone = 1;
        }
    } else if (self->state == PICKUP_STATE_FLY_OFF) {
        self->sprite.base.x += self->velX;
        self->sprite.base.y += self->velY;
        self->sprite.affine -= 4;
        if (self->sprite.affine < 0x40)
            self->sprite.base.f.b.gone = 1;
    } else {
        if (self->mode == PICKUP_MODE_BOB) {
            self->counter++;
            self->sprite.base.y = self->anchor.y + FixedMul(gSineTable[(self->counter & 0x7F) * 2], 0x280);
        } else {
            if (++self->phase > 0x1F)
                self->mode = PICKUP_MODE_BOB;
            ExtraLife_UpdateHop(self);
        }
    }
    Sprite_Update(&self->sprite);
}

struct pickup_obj *ExtraLife_Create(u16 id, u16 x, u16 y, s32 unused)
{
    struct pickup_obj *self = (struct pickup_obj *)mem_alloc(sizeof(struct pickup_obj), MEM_HEAP_EWRAM);
    (void)id;
    (void)unused;

    ExtraLife_Init(self);
    ExtraLife_SetHome(self, x, y);
    if (gTouchableList != NULL)
        PartList_Add(gTouchableList, &self->sprite);

    self->sprite.mirrorBits.flipX = 0;
    self->sprite.mirrorBits.flipY = 0;
    self->counter = 0;
    self->mode = PICKUP_MODE_BOB;
    self->phase = 0;
    return self;
}

void ExtraLife_SendToHud(struct pickup_obj *self)
{
    s32 outX, outY, newX, newY;

    PlaySfx(0x2E);
    self->state = PICKUP_STATE_TO_HUD;
    self->sprite.base.x -= INT_TO_Q8(self->mode);
    self->sprite.screenSpace = 1;

    WorldToScreen(&self->sprite.base, Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), &outX, &outY);
    newX = INT_TO_Q8(outX);
    self->sprite.base.x = newX;
    self->velX = -FixedDiv(newX - INT_TO_Q8(180), INT_TO_Q8(20));
    newY = INT_TO_Q8(outY);
    self->sprite.base.y = newY;
    self->velY = -FixedDiv(newY - INT_TO_Q8(12), INT_TO_Q8(20));

    if (gHud != NULL)
        Hud_ShowLives(gHud);
}

void ExtraLife_UpdateHop(struct pickup_obj *self)
{
    s32 sn = gSineTable[self->phase * 4];
    self->sprite.base.y = self->anchor.y - FixedMul(sn, INT_TO_Q8(8));
    sn = FixedMul(gSineTable[self->phase * 2], gExtraLifeHopWidths[self->mode - 1]);

    if (self->mode == PICKUP_MODE_HOP_LEFT)
        self->sprite.base.x = self->anchor.x - sn;
    else if (self->mode == PICKUP_MODE_HOP_RIGHT)
        self->sprite.base.x = self->anchor.x + sn;
    else
        self->sprite.base.x = self->anchor.x;
}

void ExtraLife_Draw(struct pickup_obj *self)
{
    SpriteRenderer_Draw(gSpriteRenderer, &self->sprite);
    if (self->sprite.animDone != 0)
        self->sprite.base.f.b.bit3 = 0;
}

s32 ExtraLife_GetClassId(struct pickup_obj *self)
{
    (void)self;
    return 2;
}

void ExtraLife_Destroy(struct pickup_obj *self)
{
    Sprite_Destroy(&self->sprite);
}

void ExtraLife_Reset(struct pickup_obj *self)
{
    self->state = PICKUP_STATE_IDLE;
}

void ExtraLife_Init(struct pickup_obj *self)
{
    Sprite_Init(&self->sprite);
    ExtraLife_Reset(self);
}

s32 ExtraLife_CheckPlayerContact(struct pickup_obj *self)
{
    if (self->state == PICKUP_STATE_IDLE && gPlayer != NULL && gPlayer->sprite.base.f.b.collides)
        ExtraLife_CheckPickup(self);
    return 0;
}

void ExtraLife_SetHome(struct pickup_obj *self, s32 px, s32 py)
{
    self->sprite.base.x = INT_TO_Q8(px);
    self->sprite.base.y = INT_TO_Q8(py);
    self->anchor.x = self->sprite.base.x;
    self->anchor.y = self->sprite.base.y;
}

void ExtraLife_SetHop(struct pickup_obj *self, u8 mode)
{
    self->mode = mode;
    self->phase = 0;
}

void ExtraLife_SetCounter(struct pickup_obj *self, u8 value)
{
    self->counter = value;
}
