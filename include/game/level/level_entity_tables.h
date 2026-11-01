#ifndef GUARD_GAME_LEVEL_LEVEL_ENTITY_TABLES_H
#define GUARD_GAME_LEVEL_LEVEL_ENTITY_TABLES_H

#include "core.h"

/* Descriptor individual de una entidad en el mapa */
struct level_entity_rec {
    u16 type;
    u16 x;
    u16 y;
    u16 param;
};

/* Grupo de entidades contiguas de una sala */
struct level_entity_group {
    u16 pad;
    u16 count;
    const struct level_entity_rec *entities;
};

/* Lista de grupos de entidades para la sala */
struct level_entity_list {
    u16 pad;
    u16 groupCount;
    const struct level_entity_group *groups;
};

/* Enlace vertical o de relacion entre cajas apiladas */
struct level_link {
    u16 from;
    u16 to;
};

/* Lista de enlaces para pilas de cajas de la sala */
struct level_link_list {
    u16 count;
    u16 pad;
    const struct level_link *links;
};

/* Descriptor de aparicion de entidad / disparador (20 bytes en ROM) */
struct level_spawn_entry {
    const struct level_entity_rec *entities;
    const struct level_link *links;
    u32 trigger;
    s16 minX;
    s16 minY;
    s16 width;
    s16 height;
};

/* Transicion de sala o portal de salida */
struct level_room_transition {
    u8 targetRoom;
    u8 targetSpawn;
    s16 triggerX;
    s16 triggerY;
    s16 triggerWidth;
    s16 triggerHeight;
};

/* Cabecera maestra de datos de nivel/sala */
struct level_room_data {
    u16 roomId;
    u16 entityCount;
    const struct level_spawn_entry *spawnEntries;
    const struct level_entity_group *entityGroups;
    const struct level_link_list *linkList;
    const struct level_room_transition *transitions;
    u16 transitionCount;
    u16 flags;
};

typedef const struct level_spawn_entry *(*SpawnEntryGetter)(void);

/* 52 Descriptores de aparicion de entidades y salas (0x0846a818 - 0x0847aa48) */
/* 0x0846a818 */ const struct level_spawn_entry *LevelData_GetSpawnEntry00(void);
/* 0x0846ad28 */ const struct level_spawn_entry *LevelData_GetSpawnEntry01(void);
/* 0x0846b238 */ const struct level_spawn_entry *LevelData_GetSpawnEntry02(void);
/* 0x0846b748 */ const struct level_spawn_entry *LevelData_GetSpawnEntry03(void);
/* 0x0846bc58 */ const struct level_spawn_entry *LevelData_GetSpawnEntry04(void);
/* 0x0846c168 */ const struct level_spawn_entry *LevelData_GetSpawnEntry05(void);
/* 0x0846c678 */ const struct level_spawn_entry *LevelData_GetSpawnEntry06(void);
/* 0x0846cb88 */ const struct level_spawn_entry *LevelData_GetSpawnEntry07(void);
/* 0x0846d098 */ const struct level_spawn_entry *LevelData_GetSpawnEntry08(void);
/* 0x0846d5a8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry09(void);
/* 0x0846dab8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry10(void);
/* 0x0846dfc8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry11(void);
/* 0x0846e4d8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry12(void);
/* 0x0846e9e8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry13(void);
/* 0x0846eef8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry14(void);
/* 0x0846f408 */ const struct level_spawn_entry *LevelData_GetSpawnEntry15(void);
/* 0x0846f918 */ const struct level_spawn_entry *LevelData_GetSpawnEntry16(void);
/* 0x0846fe28 */ const struct level_spawn_entry *LevelData_GetSpawnEntry17(void);
/* 0x08470338 */ const struct level_spawn_entry *LevelData_GetSpawnEntry18(void);
/* 0x08470848 */ const struct level_spawn_entry *LevelData_GetSpawnEntry19(void);
/* 0x08470d58 */ const struct level_spawn_entry *LevelData_GetSpawnEntry20(void);
/* 0x08471268 */ const struct level_spawn_entry *LevelData_GetSpawnEntry21(void);
/* 0x08471778 */ const struct level_spawn_entry *LevelData_GetSpawnEntry22(void);
/* 0x08471c88 */ const struct level_spawn_entry *LevelData_GetSpawnEntry23(void);
/* 0x08472198 */ const struct level_spawn_entry *LevelData_GetSpawnEntry24(void);
/* 0x084726a8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry25(void);
/* 0x08472bb8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry26(void);
/* 0x084730c8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry27(void);
/* 0x084735d8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry28(void);
/* 0x08473ae8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry29(void);
/* 0x08473ff8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry30(void);
/* 0x08474508 */ const struct level_spawn_entry *LevelData_GetSpawnEntry31(void);
/* 0x08474a18 */ const struct level_spawn_entry *LevelData_GetSpawnEntry32(void);
/* 0x08474f28 */ const struct level_spawn_entry *LevelData_GetSpawnEntry33(void);
/* 0x08475438 */ const struct level_spawn_entry *LevelData_GetSpawnEntry34(void);
/* 0x08475948 */ const struct level_spawn_entry *LevelData_GetSpawnEntry35(void);
/* 0x08475e58 */ const struct level_spawn_entry *LevelData_GetSpawnEntry36(void);
/* 0x08476368 */ const struct level_spawn_entry *LevelData_GetSpawnEntry37(void);
/* 0x08476878 */ const struct level_spawn_entry *LevelData_GetSpawnEntry38(void);
/* 0x08476d88 */ const struct level_spawn_entry *LevelData_GetSpawnEntry39(void);
/* 0x08477298 */ const struct level_spawn_entry *LevelData_GetSpawnEntry40(void);
/* 0x084777a8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry41(void);
/* 0x08477cb8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry42(void);
/* 0x084781c8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry43(void);
/* 0x084786d8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry44(void);
/* 0x08478be8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry45(void);
/* 0x084790f8 */ const struct level_spawn_entry *LevelData_GetSpawnEntry46(void);
/* 0x08479608 */ const struct level_spawn_entry *LevelData_GetSpawnEntry47(void);
/* 0x08479b18 */ const struct level_spawn_entry *LevelData_GetSpawnEntry48(void);
/* 0x0847a028 */ const struct level_spawn_entry *LevelData_GetSpawnEntry49(void);
/* 0x0847a538 */ const struct level_spawn_entry *LevelData_GetSpawnEntry50(void);
/* 0x0847aa48 */ const struct level_spawn_entry *LevelData_GetSpawnEntry51(void);

/* Despachador maestro por indice de sala (0 - 51) */
const struct level_spawn_entry *LevelData_GetSpawnEntry(u32 roomIndex);

#endif /* GUARD_GAME_LEVEL_LEVEL_ENTITY_TABLES_H */
