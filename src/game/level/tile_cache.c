#include "core.h"
#include "game/level/bg_layer.h"

/* Caché LRU de 16 Bloques de Colisión de Terreno y Decodificador de Geometría (TileCache)
 * Decodifica chunks de colisión comprimidos mediante tokens RLE/delta y resuelve las tablas de alturas
 * de pendientes (`gTerrainHeights0..3`) y modos sólidos (`gTerrainTypes`).
 */

struct terrain_type_record {
    s8 modeValue[4];
};

extern u8 gTerrainHeights0[];
extern u8 gTerrainHeights1[];
extern u8 gTerrainHeights2[];
extern u8 gTerrainHeights3[];
extern const struct terrain_type_record gTerrainTypes[];
extern struct level_layers *gLevelLayers;

void TileCache_DecodeChunk(struct tile_cache *self, s32 recordId, void *dest)
{
    u16 *out = (u16 *)dest;
    u16 *src = (u16 *)self->decodeBase;
    s32 budget = 0x7F;
    s32 written = 0;

    src = (u16 *)((u32 *)src + src[recordId]);

    do {
        u16 token = *src;
        u16 n = *(u8 *)src;

        src++;
        if (token & CHUNK_TOKEN_FILL) {
            u16 value = *src++;
            budget -= n;
            do {
                out[written++] = value;
                n--;
            } while (n != 0);
        } else if (token & CHUNK_TOKEN_DELTA) {
            s16 acc;
            budget -= n;
            acc = (s16)*src++;
            out[written++] = (u16)acc;
            n--;
            do {
                u16 pair = *src++;
                s32 lo = (s32)(pair << 24);
                s32 hi = (s32)(pair << 16);
                acc = (s16)(acc + (lo >> 24));
                out[written++] = (u16)acc;
                acc = (s16)(acc + (hi >> 24));
                out[written++] = (u16)acc;
                n -= 2;
            } while (n > 1);
            if (n != 0) {
                u16 last = *src++;
                s32 lo = (s32)(last << 24);
                out[written++] = (u16)(acc + (lo >> 24));
            }
        } else {
            budget -= n;
            do {
                out[written++] = *src++;
                n--;
            } while (n != 0);
        }
    } while (budget >= 0);
}

void *TileCache_GetChunk(struct tile_cache *self, s32 recordId)
{
    s32 i;
    s32 slot;
    u8 *dest;

    for (i = 0; i < 16; i++) {
        if (recordId == self->id[i])
            return self->buf[i];
    }

    slot = (self->nextSlot + 15) & 0xF;
    dest = self->buf[slot];
    TileCache_DecodeChunk(self, recordId, dest);
    self->id[slot] = recordId;
    self->nextSlot = (self->nextSlot + 1) & 0xF;
    return dest;
}

static inline u16 TileCache_CellAt(struct tile_cache *self, s32 x, s32 y)
{
    s32 tileX = x >> 4;
    s32 tileY = y >> 3;
    u16 *cell = (u16 *)TileCache_GetChunk(self, self->source->chunkGrid[tileY * self->width + tileX]);
    return cell[(y & 7) * 16 + (x & 0xF)];
}

void *TileCache_GetTerrainHeights(struct tile_cache *self, s32 x, s32 y)
{
    u16 cell;
    s32 type;

    if (x < 0 || y < 0)
        return NULL;
    cell = TileCache_CellAt(self, x, y);
    type = cell & 0xFF;
    if (type == TERRAIN_TYPE_NONE || type > TERRAIN_TYPE_LAST_HEIGHTS)
        return NULL;
    return gTerrainHeights0 + type * 36;
}

void *TileCache_GetSolidTerrainHeights(struct tile_cache *self, s32 x, s32 y, s32 mode, u8 *flagsOut)
{
    void *result = NULL;
    s32 hi = 0;
    s32 type;

    if (x < 0 || y < 0) {
        type = TERRAIN_TYPE_NONE;
    } else {
        u16 cell = TileCache_CellAt(self, x, y);
        u8 nibble = (cell >> 8) & 0xF;
        hi = cell >> 12;
        if (nibble)
            *flagsOut = nibble;
        type = cell & 0xFF;
    }
    if (type <= TERRAIN_TYPE_LAST_HEIGHTS)
        return NULL;

    switch (mode) {
    case TERRAIN_MODE_DOWN:
        if (!(hi & TERRAIN_FLAG_OPEN_DOWN))
            result = gTerrainHeights0 + type * 36;
        break;
    case TERRAIN_MODE_RIGHT:
        if (!(hi & TERRAIN_FLAG_OPEN_RIGHT))
            result = gTerrainHeights1 + type * 36;
        break;
    case TERRAIN_MODE_UP:
        if (!(hi & TERRAIN_FLAG_OPEN_UP))
            result = gTerrainHeights2 + type * 36;
        break;
    case TERRAIN_MODE_LEFT:
        if (!(hi & TERRAIN_FLAG_OPEN_LEFT))
            result = gTerrainHeights3 + type * 36;
        break;
    }
    return result;
}

s8 TileCache_GetSolidTerrainModeValue(struct tile_cache *self, s32 x, s32 y, s32 mode, u8 *flagsOut)
{
    s8 result = 0;
    s32 hi = 0;
    s32 type;

    if (x < 0 || y < 0) {
        type = TERRAIN_TYPE_NONE;
    } else {
        u16 cell = TileCache_CellAt(self, x, y);
        u8 nibble = (cell >> 8) & 0xF;
        hi = cell >> 12;
        if (nibble)
            *flagsOut = nibble;
        type = cell & 0xFF;
    }
    if (type <= TERRAIN_TYPE_LAST_HEIGHTS)
        return -1;

    switch (mode) {
    case TERRAIN_MODE_DOWN:
        if (!(hi & TERRAIN_FLAG_OPEN_DOWN))
            result = gTerrainTypes[type].modeValue[0];
        break;
    case TERRAIN_MODE_RIGHT:
        if (!(hi & TERRAIN_FLAG_OPEN_RIGHT))
            result = gTerrainTypes[type].modeValue[1];
        break;
    case TERRAIN_MODE_UP:
        if (!(hi & TERRAIN_FLAG_OPEN_UP))
            result = gTerrainTypes[type].modeValue[2];
        break;
    case TERRAIN_MODE_LEFT:
        if (!(hi & TERRAIN_FLAG_OPEN_LEFT))
            result = gTerrainTypes[type].modeValue[3];
        break;
    }
    return result;
}

u16 TileCache_GetTerrainType(struct tile_cache *self, s32 x, s32 y, u8 *flagsOut, s32 *hiOut)
{
    u16 cell;
    u8 nibble;

    if (x < 0 || y < 0)
        return 0;
    cell = TileCache_CellAt(self, x, y);
    *hiOut = cell >> 12;
    nibble = (cell >> 8) & 0xF;
    if (nibble)
        *flagsOut = nibble;
    return cell & 0xFF;
}

u16 TileCache_GetCell(struct tile_cache *self, s32 x, s32 y)
{
    return TileCache_CellAt(self, x, y);
}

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
    for (i = 0; i < 16; i++)
        self->id[i] = -1;
    self->nextSlot = 0;
}

void TileCache_Init(struct tile_cache *self) { (void)self; }
void TileCache_Destroy(struct tile_cache *self) { (void)self; }
