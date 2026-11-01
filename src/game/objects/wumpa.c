#include "core.h"
#include "engine/util/math_util.h"
#include "game/objects/pickups.h"
#include "game/ui/hud.h"

/* Fruta Wumpa: Vuelo al HUD, Salto Sinusoidal, Payout de 10 Frutas y Métodos Base (`wumpa.c`)
 * Controla la trayectoria hacia el marcador de Wumpas del HUD y la física de bote.
 */

extern struct hud *gHud;
extern struct moving_sprite *gPlayer;
extern struct sprite_renderer *gSpriteRenderer;
extern const s32 gSineTable[];
extern const s32 gWumpaHopWidths[3];

extern void PlaySfx(u32 sfxId);

void Wumpa_SendToHud(struct pickup_obj *self)
{
    s32 outX, outY, newX, newY;

    PlaySfx(0x2B);
    self->state = PICKUP_STATE_TO_HUD;
    self->sprite.base.x -= INT_TO_Q8(self->mode);
    self->sprite.affine = 0xA0;
    self->sprite.screenSpace = 1;

    WorldToScreen(&self->sprite.base, Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), &outX, &outY);
    newX = INT_TO_Q8(outX);
    self->sprite.base.x = newX;
    self->velX = -FixedDiv(newX - INT_TO_Q8(16), INT_TO_Q8(20));
    newY = INT_TO_Q8(outY);
    self->sprite.base.y = newY;
    self->velY = -FixedDiv(newY - INT_TO_Q8(16), INT_TO_Q8(20));

    if (gHud != NULL)
        Hud_ShowWumpa(gHud);
}

void Wumpa_StartPayout(struct pickup_obj *self)
{
    self->state = WUMPA_STATE_PAYOUT;
    self->counter = 10;
}

void Wumpa_UpdateHop(struct pickup_obj *self)
{
    s32 sn = gSineTable[self->phase * 4];
    self->sprite.base.y = self->anchor.y - FixedMul(sn, INT_TO_Q8(48));
    sn = FixedMul(gSineTable[self->phase * 2], gWumpaHopWidths[self->mode - 1]);

    if (self->mode == PICKUP_MODE_HOP_LEFT)
        self->sprite.base.x = self->anchor.x - sn;
    else if (self->mode == PICKUP_MODE_HOP_RIGHT)
        self->sprite.base.x = self->anchor.x + sn;
    else
        self->sprite.base.x = self->anchor.x;
}

void Wumpa_Draw(struct pickup_obj *self)
{
    SpriteRenderer_Draw(gSpriteRenderer, &self->sprite);
    if (self->sprite.animDone != 0)
        self->sprite.base.f.b.bit3 = 0;
}

s32 Wumpa_GetClassId(struct pickup_obj *self)
{
    (void)self;
    return 2;
}

void Wumpa_Destroy(struct pickup_obj *self)
{
    Sprite_Destroy(&self->sprite);
}

void Wumpa_Reset(struct pickup_obj *self)
{
    self->sprite.base.f.b.vulnerable = 1;
    self->state = PICKUP_STATE_IDLE;
}

void Wumpa_Init(struct pickup_obj *self)
{
    Sprite_Init(&self->sprite);
    Wumpa_Reset(self);
}

s32 Wumpa_CheckPlayerContact(struct pickup_obj *self)
{
    if (self->state == PICKUP_STATE_IDLE && gPlayer != NULL && gPlayer->sprite.base.f.b.collides)
        Wumpa_CheckPickup(self);
    return 0;
}

void Wumpa_SetHome(struct pickup_obj *self, s32 px, s32 py)
{
    self->sprite.base.x = INT_TO_Q8(px);
    self->sprite.base.y = INT_TO_Q8(py);
    self->anchor.x = self->sprite.base.x;
    self->anchor.y = self->sprite.base.y;
}

void Wumpa_SetHop(struct pickup_obj *self, s32 mode)
{
    self->mode = (u8)mode;
    self->phase = 0;
    if (mode == WUMPA_MODE_PAYOUT)
        Wumpa_StartPayout(self);
}

void Wumpa_SetCounter(struct pickup_obj *self, u8 value)
{
    self->counter = value;
}
