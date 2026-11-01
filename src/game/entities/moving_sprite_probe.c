#include "core.h"
#include "game/entities/entity.h"

/* Sondeo Escalonado de Bordes de Terreno para MovingSprite (ProbeEdgeTerrain)
 * Prueba el terreno a lo largo del borde del hitbox en dirección `mode` y reintenta hasta 3 veces
 * descendiendo 8 píxeles por intento para confirmar escalones y bordes de suelo.
 */

extern void *gLevelLayers;
extern u8 LevelLayers_Probe(void *layers, s32 mode, struct vec2 *pos, s32 span, s32 *outValue);
extern void OffsetToHitboxEdgeStart(struct sprite_obj *self, struct vec2 *pos, s32 mode, const struct hitbox_quad *quad);

struct level_layers_probe_stub {
    u8 pad[0x2A];
    u8 probeFlag;
};

u8 MovingSprite_ProbeEdgeTerrain(struct moving_sprite *self, s32 mode, const struct hitbox_quad *quad)
{
    struct vec2 pos;
    s32 origY = self->sprite.base.y;
    u8 span = quad->w;
    u8 *tries = &self->probeTries;
    struct level_layers_probe_stub *layers = (struct level_layers_probe_stub *)gLevelLayers;
    u8 saved;

    pos.x = self->sprite.base.x;
    pos.y = self->sprite.base.y;
    OffsetToHitboxEdgeStart(&self->sprite, &pos, mode, quad);
    pos.x = Q8_TO_INT(pos.x);
    pos.y = Q8_TO_INT(pos.y);

    *tries = 0;
    if (LevelLayers_Probe(gLevelLayers, mode, &pos, span, &origY)) {
        self->sprite.base.y = origY;
        return 1;
    }

    saved = layers->probeFlag;
    layers->probeFlag = 0;
    do {
        (*tries)++;
        pos.y += 8;
        if (LevelLayers_Probe(gLevelLayers, mode, &pos, span, &origY)) {
            layers->probeFlag = saved;
            return 0;
        }
    } while (*tries <= 2);

    layers->probeFlag = saved;
    return 0;
}
