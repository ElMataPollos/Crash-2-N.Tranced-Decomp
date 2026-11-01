#include "core.h"
#include "engine/util/math_util.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"

/* Colisión Jugador-Caja, Rotura en Pila, Explosiones y Premios (`crate_break.c`)
 * Implementa `QueuePlayerCollision`, `ApplyCollision`, rotura de cajas básicas/interrogación/slot,
 * encendido de TNT, apertura de Checkpoint, caída de cajas superiores y onda expansiva (`BlastNearby`).
 */

extern struct moving_sprite *gPlayer;
extern struct level_state *gLevelState;
extern struct crate_list *gCrateList;
extern struct part_list *gTouchableList;
extern struct palette_cache gPaletteCache;
extern const u8 gCrateKindExplosive[];
extern const u8 gCrateKindUnbreakable[];
extern const u8 gCrateKindCounted[];

extern void PlaySfx(u32 sfxId);
extern void *EntitySpawner_DropWumpa(s32 x, s32 y, u32 p3, u32 p4, u8 toHud);
extern void *EntitySpawner_DropExtraLife(s32 x, s32 y, u32 p3, u32 p5, u8 toHud);
extern struct moving_sprite *EntitySpawner_SpawnEffectPart(s32 anim, s32 tag, s32 x, s32 y, s32 mirror);
extern void Wumpa_PickUp(void *wumpa, u8 randomize);

void Crate_ClearStackTouched(struct crate *self)
{
    struct crate *cur;

    for (cur = self->above; cur != NULL; cur = cur->above) {
        if (cur->state == CRATE_STATE_ACTIVE)
            cur->sprite.base.f.b.bit3 = 0;
    }
    for (cur = self->below; cur != NULL; cur = cur->below) {
        if (cur->state == CRATE_STATE_ACTIVE)
            cur->sprite.base.f.b.bit3 = 0;
    }
}

void Crate_MarkStackTouched(struct crate *self, struct aabb *box)
{
    s32 step = box->h;
    struct crate *cur;

    for (cur = self->above; cur != NULL; cur = cur->above) {
        if (cur->state == CRATE_STATE_ACTIVE) {
            cur->sprite.base.f.b.bit3 = 1;
            box->y -= step;
            box->h += step;
        }
    }
    for (cur = self->below; cur != NULL; cur = cur->below) {
        if (cur->state == CRATE_STATE_ACTIVE) {
            cur->sprite.base.f.b.bit3 = 1;
            box->h += step;
        }
    }
}

void Crate_DropAbove(struct crate *self)
{
    struct crate *n = self->above;

    while (n != NULL) {
        n->isFalling = 1;
        n->fallSpeed = 0;
        n->fallAccel = 0x100;
        n->fallTarget = 0x800;
        n->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
        CrateList_LinkActive(gCrateList, n);
        n = n->above;
    }
}

void Crate_LightTnt(struct crate *self)
{
    self->tntTimer = 1;
    Sprite_SetAnim(&self->sprite, 0x14);
    self->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
    CrateList_LinkActive(gCrateList, self);
    self->sprite.palette = (u8)PaletteCache_GetSlot(&gPaletteCache, self->sprite.bank->anims[self->sprite.tag].paletteId);
    PlaySfx(0x28);
}

void Crate_OpenCheckpoint(struct crate *self)
{
    s32 px = Q8_TO_INT(self->sprite.base.x) - 10;
    s32 py = Q8_TO_INT(self->sprite.base.y);
    struct moving_sprite *puff;

    puff = EntitySpawner_SpawnEffectPart(0x2A, 0, px, py, 0);
    if (puff != NULL) {
        MovingSprite_StartMotionY(puff, -0x180, 0x08, -0x10);
    }
    Sprite_SetAnim(&self->sprite, 0x1B);
    PlaySfx(0x2C);
    if (self->entityIndex != 0xFFFF)
        LevelEntityFlags_SetFlag1(gLevelState->entityFlags, self->entityIndex);
    if (gCrateKindCounted[self->kind])
        LevelState_AddBrokenCrate(gLevelState);
    SetCheckpointAtPlayer(self->entityIndex);
    self->state = CRATE_STATE_BROKEN;
}

void Crate_OpenMystery(struct crate *self, u8 chained)
{
    u8 prize = self->prizeCount;

    PlaySfx(0x26);
    if (prize == 9) {
        u8 r = (u8)(rand() >> 8);
        if (r <= 0x56)
            prize = 1;
        else if (r <= 0xD3)
            prize = 4;
        else if (r <= 0xEC)
            prize = 7;
        else
            prize = 8;
    }

    switch (prize) {
    case 10:
        EntitySpawner_DropWumpa(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), 0, 0xFF, 0);
        break;
    case 8:
        Crate_OpenLife(self);
        break;
    case 7:
        Crate_OpenAkuAku(self);
        break;
    default:
        EntitySpawner_DropWumpa(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y) + 3, 0, 3, chained);
        break;
    }
}

void Crate_Explode(struct crate *self, u8 nearPlayer)
{
    if (self->state == CRATE_STATE_BROKEN)
        return;

    self->tntTimer = 0;
    self->state = CRATE_STATE_BROKEN;
    self->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
    CrateList_LinkActive(gCrateList, self);
    Sprite_SetAnim(&self->sprite, (self->kind == CRATE_KIND_NITRO) ? 1 : 0x21);

    if (gCrateKindCounted[self->kind])
        LevelState_AddBrokenCrate(gLevelState);
    if (self->entityIndex != 0xFFFF)
        LevelEntityFlags_SetFlag0(gLevelState->entityFlags, self->entityIndex);

    PlaySfx(0x2A);
    Crate_DropAbove(self);

    if (nearPlayer && gPlayer != NULL) {
        gPlayer->sprite.base.vtable->HandleEvent(gPlayer, 0, 14, 0);
    }
}

void Crate_OpenSlot(struct crate *self, u8 chained)
{
    PlaySfx(0x26);
    switch (self->slotChoiceIdx) {
    case 0:
        break;
    case 1:
        Crate_OpenLife(self);
        break;
    case 2:
        Crate_OpenMystery(self, chained);
        break;
    case 3:
        Crate_Explode(self, 1);
        break;
    }
}

void Crate_BounceWumpa(struct crate *self)
{
    if (self->hitsLeft > 0) {
        self->hitsLeft--;
        EntitySpawner_DropWumpa(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y) - 6, 0, 0x0E, 1);
        EntitySpawner_DropWumpa(Q8_TO_INT(self->sprite.base.x) + 3, Q8_TO_INT(self->sprite.base.y), 0, 0, 1);
        if (self->hitsLeft == 0) {
            Crate_BreakInStack(self, 0, 0, 0);
        }
    } else {
        Crate_BreakInStack(self, 0, 0, 0);
    }
}

void Crate_Break(struct crate *self)
{
    u8 chained;

    if (self->state == CRATE_STATE_BROKEN)
        return;

    chained = (self->above != NULL) ? 1 : 0;
    self->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
    CrateList_LinkActive(gCrateList, self);
    self->state = CRATE_STATE_BROKEN;
    Sprite_SetAnim(&self->sprite, 0x1D);

    if (gCrateKindCounted[self->kind])
        LevelState_AddBrokenCrate(gLevelState);
    if (self->entityIndex != 0xFFFF)
        LevelEntityFlags_SetFlag0(gLevelState->entityFlags, self->entityIndex);

    Crate_DropAbove(self);

    switch (self->kind) {
    case CRATE_KIND_AKU_AKU:
        Crate_OpenAkuAku(self);
        break;
    case CRATE_KIND_LIFE:
        Crate_OpenLife(self);
        break;
    case CRATE_KIND_IRON_SWITCH:
        Crate_ActivateIronSwitch(self);
        break;
    case CRATE_KIND_NITRO_SWITCH:
        Crate_ActivateNitroSwitch(self);
        break;
    case CRATE_KIND_RANDOM_ITEM:
        Crate_OpenMystery(self, chained);
        break;
    case CRATE_KIND_NITRO:
    case CRATE_KIND_TNT:
        Crate_Explode(self, 0);
        break;
    case CRATE_KIND_SLOT:
        Crate_OpenSlot(self, chained);
        break;
    case CRATE_KIND_TIME_FREEZE_1:
        LevelState_FreezeTimeTrial(gLevelState, 1);
        break;
    case CRATE_KIND_TIME_FREEZE_2:
        LevelState_FreezeTimeTrial(gLevelState, 2);
        break;
    case CRATE_KIND_TIME_FREEZE_3:
        LevelState_FreezeTimeTrial(gLevelState, 3);
        break;
    case CRATE_KIND_BASIC:
        EntitySpawner_DropWumpa(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y) + 3, 0, 3, chained);
        PlaySfx(0x26);
        break;
    default:
        PlaySfx(0x26);
        break;
    }
}

void Crate_BreakInStack(struct crate *self, u8 flag, u8 once, u32 dir)
{
    struct crate *target = self;
    (void)flag;
    (void)once;

    if (dir == 4) {
        while (target->below != NULL && target->below->state != CRATE_STATE_BROKEN)
            target = target->below;
    } else if (dir == 8) {
        while (target->above != NULL && target->above->state != CRATE_STATE_BROKEN)
            target = target->above;
    }

    if (!gCrateKindUnbreakable[target->kind])
        Crate_Break(target);
}

void Crate_BlastNearby(struct crate *self, s32 dist)
{
    s32 i;
    s32 cx = Q8_TO_INT(self->sprite.base.x);
    s32 cy = Q8_TO_INT(self->sprite.base.y);

    for (i = 0; i < gCrateList->count; i++) {
        struct crate *o = gCrateList->crates[i];
        if (o != NULL && o->state != CRATE_STATE_BROKEN) {
            s32 dx = cx - Q8_TO_INT(o->sprite.base.x);
            s32 dy = cy - Q8_TO_INT(o->sprite.base.y);
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            if (dx + dy <= dist) {
                if (gCrateKindExplosive[o->kind])
                    Crate_Explode(o, 0);
                else if (Crate_IsKindBreakable(o->kind))
                    Crate_BreakInStack(o, 1, 0, 0);
                else if (o->kind == CRATE_KIND_IRON_SWITCH)
                    Crate_ActivateIronSwitch(o);
                else if (o->kind == CRATE_KIND_NITRO_SWITCH)
                    Crate_ActivateNitroSwitch(o);
            }
        }
    }

    if (gTouchableList != NULL) {
        for (i = 0; i < gTouchableList->count; i++) {
            struct sprite_obj *item = gTouchableList->items[i];
            if (item != NULL && item->base.vtable->GetClassId(item) == 2) {
                s32 dx = cx - Q8_TO_INT(item->base.x);
                s32 dy = cy - Q8_TO_INT(item->base.y);
                if (dx < 0) dx = -dx;
                if (dy < 0) dy = -dy;
                if (dx + dy <= dist) {
                    Wumpa_PickUp(item, 1);
                    item->base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
                }
            }
        }
    }
}

void Crate_ApplyCollision(struct crate *self, s32 attack, s32 code, s32 edge, s32 depth,
                          struct vec2 pos, s32 hit, u8 limited, u8 above, u8 forcedIn)
{
    (void)attack;
    (void)edge;
    (void)depth;
    (void)pos;
    (void)hit;
    (void)limited;
    (void)above;
    (void)forcedIn;

    switch (code) {
    case 1:
        if (self->kind == CRATE_KIND_NITRO_SWITCH)
            Crate_ActivateNitroSwitch(self);
        else if (self->kind == CRATE_KIND_IRON_SWITCH)
            Crate_ActivateIronSwitch(self);
        break;
    case 2:
        if (self->kind == CRATE_KIND_TNT)
            Crate_LightTnt(self);
        else if (self->kind == CRATE_KIND_BOUNCY_WOOD)
            Crate_BounceWumpa(self);
        break;
    case 3:
        Crate_BreakInStack(self, 0, 0, edge);
        break;
    case 4:
        Crate_Explode(self, 1);
        break;
    case 5:
        Crate_OpenCheckpoint(self);
        break;
    }
}

void Crate_QueuePlayerCollision(struct crate *self, s32 idx)
{
    (void)idx;
    Crate_CollideWithPlayer(self);
}
