#include "core.h"
#include "engine/sys/memory.h"
#include "engine/util/math_util.h"
#include "game/objects/pickups.h"
#include "game/level/level_state.h"
#include "game/ui/hud.h"

/* Actualización por Fotograma, Recogida y Creación de Fruta Wumpa (`wumpa_update.c`)
 * Gestiona el contacto con Crash (recogida normal al HUD o golpe de giro fuera de pantalla),
 * el escalado afín en vuelo y el dispensador de 10 Wumpas.
 */

extern struct moving_sprite *gPlayer;
extern struct level_state *gLevelState;
extern struct hud *gHud;
extern struct sprite_bank_set *gSpriteBankSet;
extern struct palette_cache gPaletteCache;
extern struct part_list *gForegroundList;
extern struct part_list *gTouchableList;
extern const s32 gSineTable[];

extern void PlaySfx(u32 sfxId);

void Wumpa_CheckPickup(struct pickup_obj *self)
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
        Wumpa_PickUp(self, 0);
    }
}

void Wumpa_PickUp(struct pickup_obj *self, u8 randomize)
{
    s32 dx, dy, outX, outY, newX, newY;

    PlaySfx(0x2B);
    if (randomize) {
        u32 rv = (u32)rand();
        self->counter = (u8)(rv & 1);
        dx = INT_TO_Q8((rv & 0x7F) + 0x24);
        dy = INT_TO_Q8((rv & 0x1F) + 0x10);
        self->state = PICKUP_STATE_FLY_OFF;
    } else {
        dx = INT_TO_Q8(16);
        dy = INT_TO_Q8(16);
        self->state = PICKUP_STATE_TO_HUD;
        if (gHud != NULL)
            Hud_ShowWumpa(gHud);
    }

    self->sprite.affine = 0xA0;
    self->sprite.screenSpace = 1;
    self->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);

    WorldToScreen(&self->sprite.base, Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), &outX, &outY);
    newX = INT_TO_Q8(outX);
    self->sprite.base.x = newX;
    self->velX = -FixedDiv(newX - dx, INT_TO_Q8(20));
    newY = INT_TO_Q8(outY);
    self->sprite.base.y = newY;
    self->velY = -FixedDiv(newY - dy, INT_TO_Q8(20));
}

void Wumpa_Update(struct pickup_obj *self)
{
    if (self->state == PICKUP_STATE_TO_HUD) {
        self->sprite.base.x += self->velX;
        self->sprite.base.y += self->velY;
        if (self->sprite.affine != 0) {
            self->sprite.affine += 4;
            if (self->sprite.affine > 0x100)
                self->sprite.affine = 0;
        }
        if (Q8_TO_INT(self->sprite.base.x) <= 0x10 && Q8_TO_INT(self->sprite.base.y) <= 0x10) {
            PlaySfx(0x2D);
            LevelState_AddWumpa(gLevelState, 1);
            self->sprite.base.f.b.gone = 1;
        }
    } else if (self->state == PICKUP_STATE_FLY_OFF) {
        self->sprite.base.x += self->velX;
        self->sprite.base.y += self->velY;
        self->sprite.affine -= 4;
        if (self->sprite.affine < 0x40)
            self->sprite.base.f.b.gone = 1;
    } else if (self->state == WUMPA_STATE_PAYOUT) {
        if (++self->counter > 10) {
            self->counter = 0;
            EntitySpawner_DropWumpa(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), 0, 0, 1);
            if (++self->phase > 9)
                self->sprite.base.f.b.gone = 1;
        }
        if (gPlayer != NULL) {
            self->sprite.base.x = gPlayer->sprite.base.x - INT_TO_Q8(4);
            self->sprite.base.y = gPlayer->sprite.base.y - INT_TO_Q8(14);
        }
    } else {
        if (self->mode == PICKUP_MODE_BOB) {
            self->counter++;
            self->sprite.base.y = self->anchor.y + FixedMul(gSineTable[(self->counter & 0x7F) * 2], 0x280);
        } else {
            if (++self->phase > 0x1F)
                self->mode = PICKUP_MODE_BOB;
            Wumpa_UpdateHop(self);
        }
    }
    Sprite_Update(&self->sprite);
}

struct pickup_obj *Wumpa_Create(u16 id, u16 x, u16 y, u16 special)
{
    struct pickup_obj *self = (struct pickup_obj *)mem_alloc(sizeof(struct pickup_obj), MEM_HEAP_EWRAM);

    Wumpa_Init(self);
    Wumpa_SetHome(self, x, y);
    (void)id;

    if (special == 0xFFFF && gForegroundList != NULL)
        PartList_Add(gForegroundList, &self->sprite);
    else if (gTouchableList != NULL)
        PartList_Add(gTouchableList, &self->sprite);

    self->sprite.bank = SpriteBankSet_Bank(gSpriteBankSet, 35);
    Sprite_SetAnim(&self->sprite, 1);
    self->sprite.mirrorBits.flipX = 0;
    self->sprite.mirrorBits.flipY = 0;
    self->counter = 0;
    self->mode = PICKUP_MODE_BOB;
    self->phase = 0;
    self->sprite.palette = (u8)PaletteCache_GetSlot(&gPaletteCache, self->sprite.bank->anims->paletteId);
    return self;
}

void Wumpa_Spawn(u32 id, u16 x, u16 y, u16 param)
{
    if (gLevelState->timeTrialState == TIME_TRIAL_NONE)
        Wumpa_Create((u16)id, x, y, param);
}
