#include "core.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"

/* Consultas Estáticas de Metadatos de Nivel (`level_query.c`)
 * Contabiliza el total de cajas rompibles de un nivel o sala (incluyendo el valor de las cajas
 * multi-golpe de 5 Wumpas y excluyendo Hierro, Interruptores y Cajas Reloj) y consulta rutas de gema/bonus.
 */

struct room_entity_def {
    u8 type;
    u8 subtype;
    s16 x;
    s16 y;
    u16 flags;
};

struct room_header_def {
    u8 roomType;
    u8 musicId;
    u16 crateCount;
    const struct room_entity_def *crates;
    u16 entityCount;
    const struct room_entity_def *entities;
};

struct level_header_def {
    u8 roomCount;
    u8 hasClearGem;
    u8 coloredGemId;
    u8 requiredColoredGemId;
    const struct room_header_def *rooms;
};

extern const struct level_header_def gLevelHeaders[];
extern struct level_state *gLevelState;

s32 CountRoomCrates(u8 levelId, u8 roomIndex)
{
    const struct room_header_def *room = &gLevelHeaders[levelId].rooms[roomIndex];
    s32 total = 0;
    s32 i;

    for (i = 0; i < room->crateCount; i++) {
        u8 kind = room->crates[i].subtype;
        if (Crate_IsKindBreakable(kind)) {
            total++;
        }
    }
    return total;
}

s32 CountLevelCrates(u8 levelId)
{
    const struct level_header_def *lvl = &gLevelHeaders[levelId];
    s32 total = 0;
    u8 r;

    for (r = 0; r < lvl->roomCount; r++) {
        total += CountRoomCrates(levelId, r);
    }
    return total;
}

s32 LevelHasEntityType(u8 levelId, u8 type)
{
    const struct level_header_def *lvl = &gLevelHeaders[levelId];
    u8 r;
    s32 i;

    for (r = 0; r < lvl->roomCount; r++) {
        const struct room_header_def *room = &lvl->rooms[r];
        for (i = 0; i < room->entityCount; i++) {
            if (room->entities[i].type == type)
                return 1;
        }
    }
    return 0;
}

s32 IsInGemPathRoom(void)
{
    u8 lvl = gLevelState->levelId;
    u8 room = gLevelState->roomIndex;
    return gLevelHeaders[lvl].rooms[room].roomType == 2;
}

s32 IsInBonusRoom(void)
{
    u8 lvl = gLevelState->levelId;
    u8 room = gLevelState->roomIndex;
    return gLevelHeaders[lvl].rooms[room].roomType == 1;
}

s32 LevelHasClearGem(u8 levelId)
{
    return gLevelHeaders[levelId].hasClearGem != 0;
}

s32 LevelHasColoredGem(u8 levelId)
{
    return gLevelHeaders[levelId].coloredGemId != 0xFF;
}

s32 LevelHasGemPath(u8 levelId)
{
    return gLevelHeaders[levelId].requiredColoredGemId != 0xFF;
}

s32 GetLevelRequiredColoredGem(u8 levelId)
{
    return gLevelHeaders[levelId].requiredColoredGemId;
}

s32 GetLevelColoredGemIndex(u8 levelId)
{
    return gLevelHeaders[levelId].coloredGemId;
}
