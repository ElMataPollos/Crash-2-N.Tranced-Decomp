#include "core.h"
#include "engine/sys/memory.h"
#include "game/objects/pickups.h"
#include "game/level/level_state.h"

/* Spawner Central de Entidades, Efectos y Pickups (`EntitySpawner`)
 * Despacha la creación de entidades por índice de tabla (`gEntitySpawnFuncs`) e instancia
 * partículas `EffectCtrl`, frutas Wumpa y vidas extra.
 */

extern struct level_state *gLevelState;
extern struct sprite_bank_set *gSpriteBankSet;
extern struct part_list *gCollidableList;
extern struct entity_spawner *gEntitySpawner;
extern void (* const gEntitySpawnFuncs[])(u32 id, u16 x, u16 y, u16 param);
extern void EffectCtrl_Init(void *self);

struct pickup_obj *EntitySpawner_DropExtraLife(s32 x, s32 y, u32 p3, u32 p5, u8 toHud)
{
    struct pickup_obj *part = NULL;

    if (gLevelState->timeTrialState == TIME_TRIAL_NONE) {
        part = ExtraLife_Create(0xFFFF, (u16)x, (u16)y, 0);
        part->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
        part->counter = (u8)p3;
        part->mode = (u8)p5;
        part->phase = 0;
        part->sprite.bank = SpriteBankSet_Bank(gSpriteBankSet, 47);
        Sprite_SetAnim(&part->sprite, 0x0A);
        part->sprite.palette = Sprite_GetAnimPaletteSlot(&part->sprite);
        if (toHud)
            ExtraLife_SendToHud(part);
    }
    return part;
}

struct moving_sprite *EntitySpawner_SpawnEffectPart(s32 anim, s32 tag, s32 x, s32 y, s32 mirror)
{
    struct moving_sprite *part;
    struct ctrl *mgr;

    if (x < 0) x = 0;
    if (y < 0) y = 0;

    part = MovingSprite_Create(0xFFFF, (u16)x, (u16)y, 0);
    part->sprite.mirrorBits.flipX = mirror ? -1 : 0;
    part->sprite.bank = SpriteBankSet_Bank(gSpriteBankSet, anim);
    Sprite_SetAnim(&part->sprite, (u8)tag);
    part->sprite.palette = Sprite_GetAnimPaletteSlot(&part->sprite);

    mgr = (struct ctrl *)mem_alloc(sizeof(struct ctrl), MEM_HEAP_EWRAM);
    EffectCtrl_Init(mgr);
    part->mover = mgr;
    if (gCollidableList != NULL)
        PartList_Add(gCollidableList, &part->sprite);
    return part;
}

struct moving_sprite *EntitySpawner_LaunchEffectPart(s32 anim, s32 tag, s32 margin, s32 z,
                                                     s32 speed, struct moving_sprite *src)
{
    s32 x0 = Q8_TO_INT(src->sprite.base.x);
    s32 y0 = Q8_TO_INT(src->sprite.base.y);
    s32 m = src->sprite.mirrorBits.flipX < 0;
    struct moving_sprite *part = EntitySpawner_SpawnEffectPart(anim, tag, x0, y0, m);
    struct aabb a = Sprite_GetAnimHitbox(&part->sprite);
    struct aabb b = Sprite_GetAnimHitbox(&src->sprite);
    s32 dist = (a.w / 2) + (b.w / 2) + margin;
    s32 ox = Q8_TO_INT(part->sprite.base.x);
    s32 nx = (part->sprite.mirrorBits.flipX < 0) ? (ox - dist) : (ox + dist);
    s32 ny = Q8_TO_INT(part->sprite.base.y) + z;

    part->sprite.base.x = INT_TO_Q8(nx);
    part->sprite.base.y = INT_TO_Q8(ny);
    if (part->sprite.mirrorBits.flipX < 0)
        MovingSprite_StartMotionX(part, -speed, 0x40, -speed);
    else
        MovingSprite_StartMotionX(part, speed, 0x40, speed);
    return part;
}

struct pickup_obj *EntitySpawner_DropWumpa(s32 x, s32 y, u32 p3, u32 p4, u8 toHud)
{
    struct pickup_obj *part = NULL;

    if (gLevelState->timeTrialState == TIME_TRIAL_NONE) {
        u16 special = (toHud || p4 == WUMPA_MODE_PAYOUT) ? 0xFFFF : 0;
        part = Wumpa_Create(0xFFFF, (u16)x, (u16)y, special);
        part->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
        part->counter = (u8)p3;
        part->mode = (u8)p4;
        part->phase = 0;
        if (p4 == WUMPA_MODE_PAYOUT)
            Wumpa_StartPayout(part);
        if (toHud)
            Wumpa_SendToHud(part);
    }
    return part;
}

void EntitySpawner_Spawn(struct entity_spawner *self, u32 id, const u16 *rec)
{
    u16 type = rec[0];
    u16 px = rec[1];
    u16 py = rec[2];
    u16 param = rec[3];

    if (self->funcs != NULL && type < self->count && self->funcs[type] != NULL) {
        self->funcs[type](id, px, py, param);
    }
}

void EntitySpawner_SetTable(struct entity_spawner *self, void (**table)(u32, u16, u16, u16), s32 n)
{
    self->count = n;
    self->funcs = table;
}

void EntitySpawner_Destroy(struct entity_spawner *self)
{
    (void)self;
}

void EntitySpawner_Init(struct entity_spawner *self)
{
    self->funcs = NULL;
    self->count = 0;
}

void EntitySpawner_DestroyGlobal(void)
{
    if (gEntitySpawner != NULL) {
        mem_free(gEntitySpawner);
        gEntitySpawner = NULL;
    }
}

void EntitySpawner_CreateGlobal(void)
{
    gEntitySpawner = (struct entity_spawner *)mem_alloc(sizeof(struct entity_spawner), MEM_HEAP_EWRAM);
    EntitySpawner_Init(gEntitySpawner);
    EntitySpawner_SetTable(gEntitySpawner, (void (**)(u32, u16, u16, u16))gEntitySpawnFuncs, 92);
}
