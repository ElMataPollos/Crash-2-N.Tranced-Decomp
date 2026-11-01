#include "core.h"
#include "engine/sys/memory.h"
#include "engine/gfx/palette_cache.h"
#include "engine/gfx/sprite_bank_set.h"
#include "game/entities/part_list.h"
#include "game/level/level_state.h"
#include "game/objects/platform.h"

/* Constructor y Fábrica de Plataformas de Nivel (Platform_Create) */

extern struct sprite_bank_set *gSpriteBankSet;
extern struct palette_cache *gPaletteCache;
extern const struct entity_params *EntityParams(u16 index);
extern struct platform_mover *CortexBossPlatformMover_New(void);

struct platform *Platform_Create(u16 id, u16 x, u16 y, u16 index, s32 kind)
{
    struct platform *obj = (struct platform *)mem_alloc(sizeof(struct platform));
    const struct entity_params *rec;
    u32 type;
    struct platform_mover *m;
    const struct sprite_anim *r;
    u32 slot;

    Platform_Init(obj);
    obj->base.base.base.id = id;
    obj->base.base.base.x = INT_TO_Q8(x);
    obj->base.base.base.y = INT_TO_Q8(y);
    rec = EntityParams(index);
    type = rec->p.platform.type;

    switch (kind) {
    case PLATFORM_KIND_EXIT_PAD:
        type = PLATFORM_TYPE_WARP_EXIT;
        break;
    case PLATFORM_KIND_BONUS:
        type = PLATFORM_TYPE_WARP_BONUS;
        break;
    case PLATFORM_KIND_ROCK:
        type = PLATFORM_TYPE_ROCK;
        break;
    case PLATFORM_KIND_GEM_YELLOW:
    case PLATFORM_KIND_GEM_BLUE:
    case PLATFORM_KIND_GEM_GREEN:
    case PLATFORM_KIND_GEM_RED:
    case PLATFORM_KIND_GEM_PATH_DONE:
        type = PLATFORM_TYPE_WARP_GEM_PATH;
        break;
    case PLATFORM_KIND_FLIP:
        type = PLATFORM_TYPE_FLIP;
        break;
    }

    switch (type) {
    case PLATFORM_TYPE_STILL:
        obj->type = PLATFORM_TYPE_STILL;
        break;
    case PLATFORM_TYPE_MOVING:
        obj->type = PLATFORM_TYPE_MOVING;
        m = (struct platform_mover *)mem_alloc(sizeof(struct platform_mover));
        PlatformMover_Init(m, rec->p.platform.distX, rec->p.platform.distY,
                           rec->p.platform.dirX != 0, rec->p.platform.dirY != 0,
                           PLATFORM_TYPE_MOVING);
        obj->base.mover = &m->base;
        Ctrl_Attach(&m->base, &obj->base);
        if (rec->p.platform.flag)
            Entity_SetAlwaysActive(&obj->base.base.base);
        break;
    case PLATFORM_TYPE_WARP_EXIT:
        obj->type = PLATFORM_TYPE_WARP_EXIT;
        break;
    case PLATFORM_TYPE_WARP_BONUS:
        obj->type = PLATFORM_TYPE_WARP_BONUS;
        Platform_SetExitMirror(obj, rec->flags & 1);
        break;
    case PLATFORM_TYPE_WARP_GEM_PATH:
        obj->type = PLATFORM_TYPE_WARP_GEM_PATH;
        break;
    case PLATFORM_TYPE_FALLING:
        obj->type = PLATFORM_TYPE_FALLING;
        m = (struct platform_mover *)mem_alloc(sizeof(struct platform_mover));
        PlatformMover_Init(m, 0, 0, 0, 0, PLATFORM_TYPE_FALLING);
        obj->base.mover = &m->base;
        Ctrl_Attach(&m->base, &obj->base);
        break;
    case PLATFORM_TYPE_FLIP:
        obj->type = PLATFORM_TYPE_FLIP;
        if (LevelState_GetBossIndex(gLevelState) != 3) {
            m = (struct platform_mover *)mem_alloc(sizeof(struct platform_mover));
            PlatformMover_Init(m, 0, 0, 0, 0, PLATFORM_TYPE_FLIP);
        } else {
            m = CortexBossPlatformMover_New();
        }
        obj->base.mover = &m->base;
        Ctrl_Attach(&m->base, &obj->base);
        break;
    case PLATFORM_TYPE_ROCK:
        obj->type = PLATFORM_TYPE_ROCK;
        m = (struct platform_mover *)mem_alloc(sizeof(struct platform_mover));
        PlatformMover_Init(m, 0, 0, 0, 0, PLATFORM_TYPE_ROCK);
        obj->base.mover = &m->base;
        Ctrl_Attach(&m->base, &obj->base);
        break;
    }

    PartList_Add(TouchableList(), &obj->base.base.base);
    obj->base.base.bank = SpriteBankSet_Bank(gSpriteBankSet, 39);
    obj->base.base.tag = (u8)kind;
    Sprite_ResetFrameTimer(&obj->base.base);
    Sprite_ResetFrameIndex(&obj->base.base);
    Sprite_SetAnimDone(&obj->base.base, 0);
    obj->base.base.mirror &= ~0x30;

    r = obj->base.base.bank->anims + obj->base.base.tag;
    slot = PaletteCache_GetSlot(gPaletteCache, r->paletteId);
    obj->base.base.palette = (u8)slot;
    return obj;
}
