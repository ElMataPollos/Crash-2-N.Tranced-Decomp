#include "core.h"
#include "engine/sys/memory.h"
#include "engine/sys/display.h"
#include "game/level/bg_layer.h"

/* Gestor Maestro de Capas del Nivel y Sondeo de Terreno (LevelLayers)
 * Coordina la capa principal BG0 (`PooledBgLayer`), las tres capas secundarias BG1..3 (`BgLayer`),
 * la caché de colisión (`TileCache`) y todos los sondeos horizontales/verticales de geometría.
 */

extern struct level_layers *gLevelLayersSingleton;
extern void PooledBgLayer_Init(struct bg_layer *self, s32 bgIndex);
extern void PooledBgLayer_Destroy(struct bg_layer *self);
extern void BgLayer_Init(struct bg_layer *self, s32 bgIndex);
extern void BgLayerBase_Destroy(struct bg_layer_base *self);
extern void BgLayer_Scroll(struct bg_layer *self, const s32 *delta);
extern void BgLayer_Reset(struct bg_layer *self, const s32 *pos);
extern void BgLayer_CommitScroll(struct bg_layer *self);
extern void TileCache_Init(struct tile_cache *self);
extern u16 TileCache_GetTerrainType(struct tile_cache *self, s32 x, s32 y, u8 *flagsOut, s32 *hiOut);
extern void *TileCache_GetTerrainHeights(struct tile_cache *self, s32 x, s32 y);
extern void *TileCache_GetSolidTerrainHeights(struct tile_cache *self, s32 x, s32 y, s32 mode, u8 *flagsOut);
extern s8 TileCache_GetSolidTerrainModeValue(struct tile_cache *self, s32 x, s32 y, s32 mode, u8 *flagsOut);

void LevelLayers_Init(struct level_layers *self)
{
    s32 i;
    self->layer0 = (struct bg_layer *)mem_alloc(sizeof(struct bg_layer), MEM_HEAP_EWRAM);
    PooledBgLayer_Init(self->layer0, 0);
    self->tiles = (struct tile_cache *)mem_alloc(sizeof(struct tile_cache), MEM_HEAP_EWRAM);
    TileCache_Init(self->tiles);
    for (i = 0; i < 3; i++) {
        self->layers[i] = (struct bg_layer *)mem_alloc(sizeof(struct bg_layer), MEM_HEAP_EWRAM);
        BgLayer_Init(self->layers[i], i + 1);
    }
    self->kind = 0;
    self->asset = NULL;
    self->assetOwned = 0;
    self->raiseObjPriority = 0;
    self->probeFlag = 0;
}

void LevelLayers_Destroy(struct level_layers *self)
{
    s32 i;
    if (self->assetOwned != 0 || self->asset != NULL)
        mem_free(self->asset);
    if (self->layer0 != NULL) {
        PooledBgLayer_Destroy(self->layer0);
        BgLayerBase_Destroy(&self->layer0->base);
        mem_free(self->layer0);
    }
    if (self->tiles != NULL)
        mem_free(self->tiles);
    for (i = 0; i < 3; i++) {
        if (self->layers[i] != NULL) {
            BgLayerBase_Destroy(&self->layers[i]->base);
            mem_free(self->layers[i]);
        }
    }
    gLevelLayersSingleton = NULL;
}

struct level_layers *LevelLayers_Get(void)
{
    if (gLevelLayersSingleton == NULL) {
        gLevelLayersSingleton = (struct level_layers *)mem_alloc(sizeof(struct level_layers), MEM_HEAP_EWRAM);
        LevelLayers_Init(gLevelLayersSingleton);
    }
    return gLevelLayersSingleton;
}

void LevelLayers_SetScroll(struct level_layers *self, s32 x, s32 y)
{
    s32 sx, sy;

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    x = Q8_TO_INT(x);
    y = Q8_TO_INT(y);

    sx = self->maxScrollX;
    if (sx > x) sx = x;
    self->scrollX = sx;

    sy = self->maxScrollY;
    if (sy > y) sy = y;
    self->scrollY = sy;
}

void LevelLayers_CommitScroll(struct level_layers *self)
{
    s32 i;
    BgLayer_CommitScroll(self->layer0);
    for (i = 0; i < 3; i++) {
        if (self->layers[i]->base.enabled)
            BgLayer_CommitScroll(self->layers[i]);
    }
}

void LevelLayers_Scroll(struct level_layers *self)
{
    s32 pos[2];
    s32 i;

    BgLayer_Scroll(self->layer0, &self->scrollX);
    pos[0] = self->layer0->base.x;
    pos[1] = self->layer0->base.y;
    for (i = 0; i < 3; i++) {
        if (self->layers[i]->base.enabled)
            BgLayer_Scroll(self->layers[i], pos);
    }
}

void LevelLayers_Reset(struct level_layers *self)
{
    s32 pos[2];
    s32 i;

    BgLayer_Reset(self->layer0, &self->scrollX);
    pos[0] = self->layer0->base.x;
    pos[1] = self->layer0->base.y;
    for (i = 0; i < 3; i++) {
        if (self->layers[i]->base.enabled)
            BgLayer_Reset(self->layers[i], pos);
    }
}

s32 LevelLayers_GetTerrainFlags(struct level_layers *self, s32 x, s32 y)
{
    u8 flagsOut = 0;
    s32 hiOut = 0;
    s32 tileX = x >> 3;
    s32 tileY = y >> 3;

    if (tileX < 0) tileX = 0;
    if (tileY < 0) tileY = 0;
    TileCache_GetTerrainType(self->tiles, tileX, tileY, &flagsOut, &hiOut);
    return flagsOut;
}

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

u8 LevelLayers_ProbeY(struct level_layers *self, struct vec2 *pos, s32 span, s32 *outValue, s32 submode)
{
    s32 hit = 0;
    u8 flag = 0;
    s32 y = pos->y >> 3;
    s32 x = pos->x >> 3;
    s32 end = (pos->x + span - 1) >> 3;

    if (x == -1) x = 0;
    if (end == self->tiles->widthTiles) end--;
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

    if (y == -1) y = 0;
    if (end == self->tiles->heightTiles) end--;
    for (; y <= end && !hit; y++) {
        if (TileCache_GetSolidTerrainHeights(self->tiles, x, y, submode, &flag))
            hit = 1;
    }
    if (hit) {
        switch (submode) {
        case TERRAIN_MODE_LEFT:
            *outValue = (*outValue + 1) + INT_TO_Q8(8 - (pos->x & 7));
            break;
        case TERRAIN_MODE_RIGHT:
            *outValue = (*outValue - 1) - INT_TO_Q8(pos->x & 7);
            break;
        }
    }
    if (self->probeFlag && flag)
        self->kind = flag;
    return (u8)hit;
}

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
        if (pos->x > self->layer0->base.widthPx) {
            *outValue = INT_TO_Q8(self->layer0->base.widthPx);
            hit = 1;
        } else if (LevelLayers_ProbeX(self, pos, span, outValue, TERRAIN_MODE_RIGHT)) {
            hit = 1;
        }
        break;
    case PART_DIR_UP:
        if (LevelLayers_ProbeY(self, pos, span, outValue, TERRAIN_MODE_UP)) {
            hit = 1;
        }
        break;
    case PART_DIR_DOWN:
        if (pos->y > self->layer0->base.heightPx) {
            *outValue = INT_TO_Q8(self->layer0->base.heightPx);
            hit = 1;
        } else if (LevelLayers_ProbeY(self, pos, span, outValue, TERRAIN_MODE_DOWN)) {
            hit = 1;
        }
        break;
    default:
        break;
    }
    return (u8)hit;
}
