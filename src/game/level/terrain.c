#include "core.h"
#include "engine/util/math_util.h"
#include "game/level/bg_layer.h"
#include "game/level/terrain.h"

/*
 * Sondeo de terreno y cálculo de alturas de suelo (LevelLayers::GetTerrainFlags,
 * LevelLayers::ProbeFloor, LevelLayers::ProbeSolidFloor).
 *
 * Determina las colisiones y cotas del terreno a partir de la caché de bloques
 * `TileCache` de la capa de nivel.
 */

s32 LevelLayers_GetTerrainFlags(struct level_layers *self, s32 x, s32 y)
{
    u8 flagsOut = 0;
    s32 hiOut = 0;
    s32 tileX = x >> 3;
    s32 tileY = y >> 3;

    LIMIT_MIN(tileX, 0);
    LIMIT_MIN(tileY, 0);

    TileCache_GetTerrainType(self->tiles, tileX, tileY, &flagsOut, &hiOut);

    return flagsOut;
}

/*
 * Sondeo de altura de suelo para tipos de terreno con pendientes (1 a 0x23).
 * Suma a *outValue la distancia en punto fijo Q8 desde pos->y hasta la superficie
 * de la columna correspondiente del bloque.
 */
s32 LevelLayers_ProbeFloor(struct level_layers *self, struct vec2 *pos, s32 *outValue)
{
    s32 tileX = pos->x >> 3;
    s32 tileY = pos->y >> 3;
    s8 *row = (s8 *)TileCache_GetTerrainHeights(self->tiles, tileX, tileY);

    if (row != NULL) {
        s32 y = pos->y;
        s32 height = row[pos->x & 7];

        *outValue += INT_TO_Q8((tileY << 3) + height - y);
        return 1;
    }
    return 0;
}

/*
 * Sondeo de altura de suelo para tipos de terreno sólidos (0x24 y superiores).
 * La superficie se evalúa según el valor de modo TERRAIN_MODE_DOWN.
 */
s32 LevelLayers_ProbeSolidFloor(struct level_layers *self, struct vec2 *pos, s32 *outValue)
{
    u8 scratch = 0;
    s32 tileX = pos->x >> 3;
    s32 tileY = pos->y >> 3;
    s8 height = TileCache_GetSolidTerrainModeValue(self->tiles, tileX, tileY, TERRAIN_MODE_DOWN, &scratch);

    if (height >= 0) {
        s32 y = pos->y;

        *outValue += INT_TO_Q8((tileY << 3) + height - y);
        return 1;
    }
    return 0;
}

/*
 * Función sin uso de validación/acceso condicional procedente del código original.
 */
s32 LevelLayers_sub_8026C80(struct level_layers *self, s32 cond, volatile s32 *ptr)
{
    (void)self;
    if (cond != 0)
        (void)*ptr;
    return 0;
}

/*
 * Stub sin uso que retorna 0 de forma incondicional.
 */
s32 sub_8026C8C(void)
{
    return 0;
}
