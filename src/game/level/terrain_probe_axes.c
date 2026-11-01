#include "core.h"
#include "engine/util/math_util.h"
#include "game/level/bg_layer.h"
#include "game/level/terrain.h"

/*
 * Resolutores de colisión por eje (LevelLayers::ProbeY, LevelLayers::ProbeX).
 *
 * ProbeY: Explora los bloques horizontalmente a lo largo de un intervalo [x, x + span)
 *         a una fila fija `pos->y >> 3`. Al colisionar, ajusta *outValue al borde
 *         del bloque (hacia abajo para submode 2 / UP, hacia arriba para submode 0 / DOWN).
 *
 * ProbeX: Explora los bloques verticalmente a lo largo de un intervalo [y, y + span)
 *         a una columna fija `pos->x >> 3`. Al colisionar, ajusta *outValue al borde
 *         del bloque (hacia la derecha para submode 3 / LEFT, hacia la izquierda para submode 1 / RIGHT).
 */

u8 LevelLayers_ProbeY(struct level_layers *self, struct vec2 *pos, s32 span, s32 *outValue, s32 submode)
{
    s32 hit = 0;
    u8 flag = 0;
    s32 y = pos->y >> 3;
    s32 x = pos->x >> 3;
    s32 end = (pos->x + span - 1) >> 3;

    if (x == -1)
        x = 0;
    if (end == self->tiles->widthTiles)
        end--;

    for (; x <= end && !hit; x++) {
        if (TileCache_GetSolidTerrainHeights(self->tiles, x, y, submode, &flag))
            hit = 1;
    }

    if (hit) {
        switch (submode) {
        case TERRAIN_MODE_UP:
            *outValue += INT_TO_Q8(8 - (pos->y & 7));
            break;
        case TERRAIN_MODE_DOWN:
            *outValue -= INT_TO_Q8(pos->y & 7);
            break;
        }
    }

    if (self->probeFlag && flag)
        self->kind = flag;

    return (u8)hit;
}

u8 LevelLayers_ProbeX(struct level_layers *self, struct vec2 *pos, s32 span, s32 *outValue, s32 submode)
{
    s32 hit = 0;
    u8 flag = 0;
    s32 x = pos->x >> 3;
    s32 y = pos->y >> 3;
    s32 end = (pos->y + span - 1) >> 3;

    if (y == -1)
        y = 0;
    if (end == self->tiles->heightTiles)
        end--;

    for (; y <= end && !hit; y++) {
        if (TileCache_GetSolidTerrainHeights(self->tiles, x, y, submode, &flag))
            hit = 1;
    }

    if (hit) {
        switch (submode) {
        case TERRAIN_MODE_LEFT:
            {
                s32 v = *outValue + 1;
                *outValue = v + INT_TO_Q8(8 - (pos->x & 7));
            }
            break;
        case TERRAIN_MODE_RIGHT:
            {
                s32 v = *outValue - 1;
                *outValue = v - INT_TO_Q8(pos->x & 7);
            }
            break;
        }
    }

    if (self->probeFlag && flag)
        self->kind = flag;

    return (u8)hit;
}
