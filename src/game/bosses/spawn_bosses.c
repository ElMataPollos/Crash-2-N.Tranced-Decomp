#include "core.h"
#include "game/entities/entity.h"
#include "game/objects/platform.h"
#include "game/bosses/boss_ctrl.h"
#include "game/bosses/evil_crunch.h"
#include "game/bosses/evil_coco.h"
#include "game/bosses/fake_crash.h"
#include "game/bosses/n_trance.h"
#include "game/bosses/n_tropy.h"
#include "game/crash/player.h"
#include "game/level/level_state.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/gfx/palette_cache.h"
#include "engine/gfx/sprite_bank_set.h"
#include "constants/themes.h"
#include "constants/events.h"
#include "constants/entity_params.h"
#include "globals.h"

/* Spawners de Jefes Auténticos de Crash Bandicoot 2: N-Tranced y Salida de Sala
 * Mapeo estricto 1 a 1 verificado en ROM baserom.gba y Ghidra (0x0804e000 - 0x08051000):
 *   - SpawnEvilCrunch: 0x0804ed18 (Descriptor ROM: 0x087fb21c)
 *   - SpawnEvilCoco:   0x0804efb0 (Descriptor ROM: 0x087fb23c)
 *   - SpawnFakeCrash:  0x0804fe88 (Descriptor ROM: 0x087fb25c)
 *   - SpawnNTrance:    0x080505c8 (Descriptor ROM: 0x087fb27c)
 *   - SpawnNTropy:     0x08050e88 (Descriptor ROM: 0x087fb2fc)
 * Y el marcador / pad de salida de sala (SpawnRoomExit).
 */

struct level_info {
    s32 nameText;
    u32 theme;
    u32 times[3];
    s32 maskAssistDeaths;
    s32 crateAssistDeaths;
    u8 isBoss;
    u8 unused[3];
};

struct level_entity_list {
    u16 count;
    u16 groupCount;
    const void *groups;
    const u16 *paramOffsets;
    const u8 *params;
    const u16 *typeCounts;
};

struct level_entity_flags_full {
    const struct level_entity_list *list;
    s32 pos;
    u32 bits0[64];
    u32 bits0Copy[64];
    u32 bits1[64];
    u32 bits1Copy[64];
};

struct entity_params {
    u8 flags;
    u8 pad[3];
};

extern const struct level_info gLevelTable[29];
extern struct sprite_bank_set *gSpriteBankSet;
extern struct palette_cache *gPaletteCache;
extern struct part_list *gCollidableList;
extern struct part_list *gForegroundList;
extern struct part_list *gUpdateOnlyPartList;
extern struct level_entity_flags_full *gEntityFlags;
extern struct player *gPlayer;
extern struct moving_sprite *MovingSprite_Create(u16 id, u16 x, u16 y, u16 param);
extern void CollidableList_Add(struct part_list *list, struct sprite_obj *item);
extern void ForegroundList_Add(struct part_list *list, struct sprite_obj *item);
extern void PartList_Add(struct part_list *list, struct sprite_obj *item);

static inline struct part_list *CollidableList(void)
{
    return gCollidableList;
}

static inline struct part_list *ForegroundList(void)
{
    return gForegroundList;
}

static inline void AddUpdateOnly(struct entity *e)
{
    PartList_Add(gUpdateOnlyPartList, (struct sprite_obj *)e);
}

static inline const struct entity_params *EntityParams(u16 index)
{
    const struct level_entity_list *lvl = gEntityFlags->list;
    return (const struct entity_params *)(lvl->params + lvl->paramOffsets[index]);
}

static inline void SetMirrorFromRecord(struct moving_sprite *part, u16 index)
{
    const struct entity_params *rec = EntityParams(index);

    part->mirrorFlags.mirrorX = ((rec->flags >> ENTITY_PARAMS_BIT_FLIP_X) ^ 1) & 1;
    part->mirrorFlags.mirrorY = (rec->flags >> ENTITY_PARAMS_BIT_FLIP_Y) & 1;
}

void SpawnRoomExit(u32 id, u16 x, u16 y, u16 param)
{
    if (!IsInGemPathRoom() && !IsInBonusRoom() &&
        !gLevelState->roomIndex &&
        THEME_FIRST_ROOM_EXIT_ZONE(gLevelTable[gLevelState->levelId].theme)) {
        struct entity *part = Entity_Create((u16)id, x, y, param);

        Entity_SetSize(part, 0x64, 0x64);
        part->kind = EVENT_ROOM_EXIT;
        AddUpdateOnly(part);
    } else if (gPlayer->ctrlMode == PLAYER_CTRL_MODE_ACTION) {
        struct platform *pad = Platform_Create((u16)id, x, y, param, PLATFORM_KIND_EXIT_PAD);
        struct vec2 point;

        point.x = Q8_TO_INT(pad->base.base.base.x) - 2;
        point.y = Q8_TO_INT(pad->base.base.base.y) - 0x1E;
        LevelState_SetCrateGemPos(gLevelState, &point.x);
    } else {
        struct entity *part = Entity_Create((u16)id, x, y, param);

        Entity_SetSize(part, 0x28, 0x28);
        part->kind = EVENT_ROOM_EXIT;
        AddUpdateOnly(part);
    }
}

void SpawnEvilCrunch(u32 id, u16 x, u16 y, u16 param)
{
    CreateEvilCrunch((u16)id, x, y, param);
}

void SpawnEvilCoco(u32 id, u16 x, u16 y, u16 param)
{
    CreateEvilCoco((u16)id, x, y, param);
}

void SpawnFakeCrash(u32 id, u16 x, u16 y, u16 param)
{
    CreateFakeCrash((u16)id, x, y, param);
}

void SpawnNTrance(u32 id, u16 x, u16 y, u16 param)
{
    CreateNTrance((u16)id, x, y, param);
}

void SpawnNTropy(u32 id, u16 x, u16 y, u16 param)
{
    CreateNTropy((u16)id, x, y, param);
}
