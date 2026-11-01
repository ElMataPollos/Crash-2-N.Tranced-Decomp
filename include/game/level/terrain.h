#ifndef GUARD_GAME_LEVEL_TERRAIN_H
#define GUARD_GAME_LEVEL_TERRAIN_H

#include "core.h"
#include "game/level/bg_layer.h"

/* Estructura de tipo de terreno de colisión */
struct terrain_type {
    u8 modeValue[4];
    u8 heights[4][8];
};

/* Prototipos de funciones de Sondeo de Terreno (terrain.c, terrain_probe.c, terrain_probe_axes.c) */
s32 LevelLayers_GetTerrainFlags(struct level_layers *self, s32 x, s32 y);
s32 LevelLayers_ProbeFloor(struct level_layers *self, struct vec2 *pos, s32 *outValue);
s32 LevelLayers_ProbeSolidFloor(struct level_layers *self, struct vec2 *pos, s32 *outValue);
s32 LevelLayers_sub_8026C80(struct level_layers *self, s32 cond, volatile s32 *ptr);
s32 sub_8026C8C(void);

u8 LevelLayers_Probe(struct level_layers *self, s32 mode, struct vec2 *pos, s32 span, s32 *outValue);
u8 LevelLayers_ProbeY(struct level_layers *self, struct vec2 *pos, s32 span, s32 *outValue, s32 submode);
u8 LevelLayers_ProbeX(struct level_layers *self, struct vec2 *pos, s32 span, s32 *outValue, s32 submode);

/* Caché de Chunks y Celdas de Colisión (tile_cache.c, tile_cache_cell.c) */
u16 TileCache_GetCell(struct tile_cache *self, s32 x, s32 y);
void TileCache_SetSource(struct tile_cache *self, const struct level_layer_desc *source);
void *TileCache_GetChunk(struct tile_cache *self, s32 recordId);
void *TileCache_GetTerrainHeights(struct tile_cache *self, s32 x, s32 y);
void *TileCache_GetSolidTerrainHeights(struct tile_cache *self, s32 x, s32 y, s32 mode, u8 *flagsOut);
s8 TileCache_GetSolidTerrainModeValue(struct tile_cache *self, s32 x, s32 y, s32 mode, u8 *flagsOut);
u16 TileCache_GetTerrainType(struct tile_cache *self, s32 x, s32 y, u8 *flagsOut, s32 *hiOut);

/* Marcadores de inicio y bucle principal */
void SpawnStartMarker(u32 id, u16 x, u16 y, u16 param);
s32 MainLoop(void);
const u8 *GetUiText(s32 index);

#endif /* GUARD_GAME_LEVEL_TERRAIN_H */
