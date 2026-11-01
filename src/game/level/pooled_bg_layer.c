#include "core.h"
#include "engine/sys/memory.h"
#include "game/level/bg_layer.h"

/* Capa Principal de Nivel BG0 con Streaming de Tiles por Pool (PooledBgLayer)
 * Extiende `BgLayer` adquiriendo y liberando dinámicamente slots en `TileSlotPool` a medida
 * que las filas y columnas entran o salen de la ventana visible de la cámara.
 */

extern void BgLayer_Init(struct bg_layer *self, s32 bgIndex);
extern void BgLayer_Reset(struct bg_layer *self, const s32 *pos);
extern void BgLayer_SetColors256(struct bg_layer *self, u32 colors256);
extern void BgLayer_SetCharBase(struct bg_layer *self, u32 charBase);
extern u32 BgLayer_GetCharBase(struct bg_layer *self);
extern s32 BgLayer_GetScreenIndex(s32 col, s32 row);
extern u16 *BgStreamer_GetColumn(struct bg_streamer *self, s32 x, s32 y, s32 *rowOut);
extern u16 *BgStreamer_GetRow(struct bg_streamer *self, s32 x, s32 y, s32 *colOut);
extern void TileSlotPool_Reset(struct tile_slot_pool *self);
extern u16 TileSlotPool_Acquire(struct tile_slot_pool *self, u16 tile);
extern void TileSlotPool_Release(struct tile_slot_pool *self, u32 tile);
extern void TileSlotPool_SetSource(struct tile_slot_pool *self, s32 charBase, u32 src);

void PooledBgLayer_DrawColumn(struct bg_layer *self, s32 col)
{
    s32 srcRow;
    u16 *src = BgStreamer_GetColumn(self->base.streamer, col, self->rowLo, &srcRow);
    s32 idx = BgLayer_GetScreenIndex(col, self->rowLo);
    s32 r;

    for (r = self->rowLo; r <= self->rowHi; r++) {
        self->screen[idx] = TileSlotPool_Acquire(self->pool, src[srcRow * 64]);
        srcRow = (srcRow + 1) & 0x1F;
        idx = (idx + 32) % 0x400;
    }
}

s32 PooledBgLayer_ClampScrollStep(struct bg_layer *self, s32 step)
{
    (void)self;
    if (step < -8) step = -8;
    if (step > 8) step = 8;
    return step;
}

void PooledBgLayer_ReleaseColumn(struct bg_layer *self, s32 col)
{
    s32 srcRow;
    u16 *src = BgStreamer_GetColumn(self->base.streamer, col, self->rowLo, &srcRow);
    s32 r;

    for (r = self->rowLo; r <= self->rowHi; r++) {
        TileSlotPool_Release(self->pool, src[srcRow * 64]);
        srcRow = (srcRow + 1) & 0x1F;
    }
}

void PooledBgLayer_ReleaseRow(struct bg_layer *self, s32 row)
{
    s32 srcCol;
    u16 *src = BgStreamer_GetRow(self->base.streamer, self->colLo, row, &srcCol);
    s32 c;

    for (c = self->colLo; c <= self->colHi; c++) {
        TileSlotPool_Release(self->pool, src[srcCol++]);
        srcCol &= 0x3F;
    }
}

void PooledBgLayer_ClipColumns(struct bg_layer *self, s32 lo, s32 hi)
{
    while (self->colLo < lo) {
        PooledBgLayer_ReleaseColumn(self, self->colLo);
        self->colLo++;
    }
    while (self->colHi > hi) {
        PooledBgLayer_ReleaseColumn(self, self->colHi);
        self->colHi--;
    }
}

void PooledBgLayer_ClipRows(struct bg_layer *self, s32 lo, s32 hi)
{
    while (self->rowLo < lo) {
        PooledBgLayer_ReleaseRow(self, self->rowLo);
        self->rowLo++;
    }
    while (self->rowHi > hi) {
        PooledBgLayer_ReleaseRow(self, self->rowHi);
        self->rowHi--;
    }
}

void PooledBgLayer_DrawRow(struct bg_layer *self, s32 row)
{
    u16 *dst = &self->screen[(row % 32) * 32];
    s32 srcCol;
    u16 *src = BgStreamer_GetRow(self->base.streamer, self->colLo, row, &srcCol);
    s32 c;

    for (c = self->colLo; c <= self->colHi; c++) {
        dst[c % 32] = TileSlotPool_Acquire(self->pool, src[srcCol++]);
        srcCol &= 0x3F;
    }
}

void PooledBgLayer_Reset(struct bg_layer *self, const s32 *pos)
{
    TileSlotPool_Reset(self->pool);
    BgLayer_Reset(self, pos);
}

void PooledBgLayer_LoadTiles(struct bg_layer *self)
{
    u32 tiles = (u32)self->tileData;
    TileSlotPool_SetSource(self->pool, BgLayer_GetCharBase(self), tiles + 4);
}

void PooledBgLayer_Destroy(struct bg_layer *self)
{
    if (self->pool != NULL)
        mem_free(self->pool);
}

void PooledBgLayer_Init(struct bg_layer *self, s32 bgIndex)
{
    BgLayer_Init(self, bgIndex);
    BgLayer_SetColors256(self, 1);
    BgLayer_SetCharBase(self, 0);
    self->pool = (struct tile_slot_pool *)mem_alloc(sizeof(struct tile_slot_pool), MEM_HEAP_EWRAM);
}

u32 PooledBgLayer_GetPriority(struct bg_layer *self)
{
    return self->cnt.bits.priority;
}
