#include "core.h"
#include "engine/sys/memory.h"
#include "engine/gfx/palette_cache.h"
#include "engine/gfx/sprite_bank_set.h"
#include "game/entities/part_list.h"
#include "game/level/level_state.h"
#include "game/objects/platform.h"

/* Trampolín de Impulso (LaunchPad) */

extern struct sprite_bank_set *gSpriteBankSet;
extern struct palette_cache *gPaletteCache;

struct launch_pad *LaunchPad_Spawn(u16 id, u16 x, u16 y, u16 unused)
{
    struct launch_pad *obj = (struct launch_pad *)mem_alloc(sizeof(struct launch_pad));
    const struct sprite_anim *rec;
    u32 slot;

    (void)unused;
    LaunchPad_Init(obj);
    obj->base.base.base.id = id;
    obj->base.base.base.x = INT_TO_Q8(x);
    obj->base.base.base.y = INT_TO_Q8(y);

    PartList_Add(CollidableList(), &obj->base.base.base);
    obj->base.base.bank = SpriteBankSet_Bank(gSpriteBankSet, 28);
    Sprite_StartAnim(&obj->base.base, 0);
    obj->base.base.mirror &= ~0x30;

    rec = &obj->base.base.bank->anims[obj->base.base.tag];
    slot = PaletteCache_GetSlot(gPaletteCache, rec->paletteId);
    obj->base.base.palette = (u8)slot;
    return obj;
}

void LaunchPad_TouchPlayer(struct launch_pad *self)
{
    if (gPlayer->sprite.base.base.flags >> ENTITY_BIT_COLLIDES) {
        struct aabb box = Sprite_GetAnimHitbox(&self->base.base);
        if (box.w != 0 && Player_TouchesBox(gPlayer, &box))
            Player_HandleEvent(gPlayer, 0, EVENT_LAUNCH_PAD, 0);
    }
}

void LaunchPad_Destroy(struct launch_pad *self)
{
    MovingSprite_Destroy(&self->base);
}

void LaunchPad_ClearVulnerable(struct launch_pad *self)
{
    self->base.base.base.flags &= ~(1 << ENTITY_BIT_VULNERABLE);
}

void LaunchPad_Init(struct launch_pad *self)
{
    MovingSprite_Init(&self->base);
    LaunchPad_ClearVulnerable(self);
}
