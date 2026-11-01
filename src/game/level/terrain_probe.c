#include "core.h"
#include "engine/util/math_util.h"
#include "game/entities/entity.h"
#include "game/level/bg_layer.h"
#include "game/level/terrain.h"

/*
 * Despachador de sondeo de terreno en 4 direcciones (LevelLayers::Probe).
 * Mapea las direcciones de entidad PART_DIR_* a los sondeos de ejes X e Y,
 * aplicando comprobaciones rápidas de límites de nivel en BG0.
 */
u8 LevelLayers_Probe(struct level_layers *self, s32 mode, struct vec2 *pos, s32 span, s32 *outValue)
{
    s32 hit = 0;

    switch (mode) {
    case PART_DIR_LEFT:
        if (pos->x < 0) {
            *outValue = 0;
            hit = 1;
        } else if (LevelLayers_ProbeX(self, pos, span, outValue, TERRAIN_MODE_LEFT)) {
            hit = 1;
        }
        break;

    case PART_DIR_RIGHT:
        {
            s32 bound = self->layer0->base.widthPx;
            if (pos->x > bound) {
                *outValue = INT_TO_Q8(bound);
                hit = 1;
            } else if (LevelLayers_ProbeX(self, pos, span, outValue, TERRAIN_MODE_RIGHT)) {
                hit = 1;
            }
            break;
        }

    case PART_DIR_UP:
        if (LevelLayers_ProbeY(self, pos, span, outValue, TERRAIN_MODE_UP)) {
            hit = 1;
        }
        break;

    case PART_DIR_DOWN:
        {
            s32 bound = self->layer0->base.heightPx;
            if (pos->y > bound) {
                *outValue = INT_TO_Q8(bound);
                hit = 1;
            } else if (LevelLayers_ProbeY(self, pos, span, outValue, TERRAIN_MODE_DOWN)) {
                hit = 1;
            }
            break;
        }

    default:
        break;
    }

    return (u8)hit;
}
