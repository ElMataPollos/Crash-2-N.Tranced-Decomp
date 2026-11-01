#include "core.h"
#include "game/level/bg_layer.h"
#include "game/level/terrain.h"

/*
 * Consulta de celda individual y asignación de capa fuente en TileCache
 * (TileCache::GetCell, TileCache::SetSource).
 */

extern struct level_layers *gLevelLayers;

/*
 * Retorna la halfword de celda decodificada sin filtrar en las coordenadas (x, y).
 */
u16 TileCache_GetCell(struct tile_cache *self, s32 x, s32 y)
{
    s32 tileX = x >> 4;
    s32 tileY = y >> 3;
    u16 *cache = (u16 *)TileCache_GetChunk(self, self->source->chunkGrid[tileY * self->width + tileX]);
    s32 my = y & 7;
    s32 mx = x & 0xF;

    my <<= 4;
    return cache[my + mx];
}

/*
 * Configura la capa fuente de colisión en la caché de bloques, inicializando
 * dimensiones y reseteando las 16 ranuras de caché LRU.
 */
void TileCache_SetSource(struct tile_cache *self, const struct level_layer_desc *source)
{
    s32 i;

    if (source == NULL)
        return;

    self->source = source;
    self->decodeBase = (u8 *)gLevelLayers->asset + (s32)source->assetOffset;
    self->widthTiles = source->widthTiles;
    self->heightTiles = source->heightTiles;
    self->widthPx = self->widthTiles << 3;
    self->heightPx = self->heightTiles << 3;
    self->width = source->gridWidth;
    self->height = source->gridHeight;

    for (i = 0; i < 16; i++) {
        self->id[i] = -1;
    }
    self->nextSlot = 0;
}
