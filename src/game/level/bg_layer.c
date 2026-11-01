#include "core.h"
#include "engine/sys/system.h"
#include "game/level/bg_layer.h"

/* Capa Hardware de Fondo con Ventana Residente 32x32 en VRAM (BgLayer)
 * Gestiona la actualización incremental de filas y columnas en los screenblocks de BG1..BG3
 * y publica los registros `REG_BGnCNT` y `REG_BGnHOFS`/`VOFS`.
 */

extern void LoadTaggedAsset(const void *asset, void *dest);
extern void BgLayerBase_Init(struct bg_layer_base *self, s32 unused);
extern void BgLayerBase_Scroll(struct bg_layer_base *self, const s32 *delta);
extern void BgLayerBase_Reset(struct bg_layer_base *self, const s32 *pos);
extern void BgLayerBase_SetSource(struct bg_layer_base *self, const struct level_layer_desc *source);
extern void BgStreamer_Scroll(struct bg_streamer *self, const s32 *worldpos);
extern u16 *BgStreamer_GetColumn(struct bg_streamer *self, s32 x, s32 y, s32 *rowOut);
extern u16 *BgStreamer_GetRow(struct bg_streamer *self, s32 x, s32 y, s32 *colOut);

void BgLayer_WriteCntReg(struct bg_layer *self) { *self->cntReg = self->cnt.raw; }
void BgLayer_WriteOffsetRegs(struct bg_layer *self) { *self->ofsReg = *(u32 *)&self->hofs; }
void BgLayer_SetCharBase(struct bg_layer *self, u32 charBase) { self->cnt.bits.charBase = charBase; }
u32 BgLayer_GetCharBase(struct bg_layer *self) { return self->cnt.bits.charBase; }
void BgLayer_SetColors256(struct bg_layer *self, u32 colors256) { self->cnt.bits.colorMode = colors256; }
void BgLayer_SetPriority(struct bg_layer *self, u32 priority) { self->cnt.bits.priority = priority; }
void BgLayer_SetScreenBase(struct bg_layer *self, u32 screenBase) { self->cnt.bits.screenBase = screenBase; }
s32 BgLayer_GetScreenIndex(s32 col, s32 row) { return (row % 32) * 32 + (col % 32); }

void BgLayer_Init(struct bg_layer *self, s32 bgIndex)
{
    s32 block = bgIndex + 0x1C;
    BgLayerBase_Init(&self->base, bgIndex);
    self->screen = (u16 *)(VRAM + (block << 11));
    self->cntReg = (vu16 *)(bgIndex * 2 + REG_ADDR_BG0CNT);
    self->ofsReg = (vu32 *)(bgIndex * 4 + REG_ADDR_BG0HOFS);
    self->cnt.raw = 0;
    BgLayer_SetColors256(self, 0);
    BgLayer_SetScreenBase(self, block);
    BgLayer_SetCharBase(self, 2);
}

void BgLayer_DrawColumn(struct bg_layer *self, s32 col)
{
    s32 srcRow;
    u16 *src = BgStreamer_GetColumn(self->base.streamer, col, self->rowLo, &srcRow);
    s32 i = BgLayer_GetScreenIndex(col, self->rowLo);
    s32 r;

    for (r = self->rowLo; r <= self->rowHi; r++) {
        self->screen[i] = src[srcRow * 64];
        srcRow = (srcRow + 1) & 0x1F;
        i = (i + 32) % 0x400;
    }
}

void BgLayer_DrawRow(struct bg_layer *self, s32 row)
{
    u16 *dst = &self->screen[(row % 32) * 32];
    s32 srcCol;
    u16 *src = BgStreamer_GetRow(self->base.streamer, self->colLo, row, &srcCol);
    s32 c;

    for (c = self->colLo; c <= self->colHi; c++) {
        dst[c % 32] = src[srcCol];
        srcCol = (srcCol + 1) & 0x3F;
    }
}

void BgLayer_GrowRows(struct bg_layer *self, s32 lo, s32 hi)
{
    while (self->rowLo > lo) {
        self->rowLo--;
        BgLayer_DrawRow(self, self->rowLo);
    }
    while (self->rowHi < hi) {
        self->rowHi++;
        BgLayer_DrawRow(self, self->rowHi);
    }
}

void BgLayer_GrowColumns(struct bg_layer *self, s32 lo, s32 hi)
{
    while (self->colLo > lo) {
        self->colLo--;
        BgLayer_DrawColumn(self, self->colLo);
    }
    while (self->colHi < hi) {
        self->colHi++;
        BgLayer_DrawColumn(self, self->colHi);
    }
}

void BgLayer_ClipColumns(struct bg_layer *self, s32 lo, s32 hi)
{
    if (self->colLo < lo) self->colLo = lo;
    if (self->colHi > hi) self->colHi = hi;
}

void BgLayer_ClipRows(struct bg_layer *self, s32 lo, s32 hi)
{
    if (self->rowLo < lo) self->rowLo = lo;
    if (self->rowHi > hi) self->rowHi = hi;
}

void BgLayer_Scroll(struct bg_layer *self, const s32 *delta)
{
    s32 cLo, cHi, rLo, rHi;

    BgLayerBase_Scroll(&self->base, delta);
    cLo = self->base.x / 8;
    cHi = (self->base.x + (DISPLAY_WIDTH - 1)) / 8;
    rLo = self->base.y / 8;
    rHi = (self->base.y + (DISPLAY_HEIGHT - 1)) / 8;
    BgLayer_ClipRows(self, rLo, rHi);
    BgLayer_ClipColumns(self, cLo, cHi);
    BgStreamer_Scroll(self->base.streamer, &self->base.x);
    BgLayer_GrowColumns(self, cLo, cHi);
    BgLayer_GrowRows(self, rLo, rHi);
}

void BgLayer_CommitScroll(struct bg_layer *self)
{
    self->hofs = (u16)self->base.x;
    self->vofs = (u16)self->base.y;
    BgLayer_WriteOffsetRegs(self);
}

void BgLayer_Redraw(struct bg_layer *self)
{
    s32 r;
    self->colLo = self->base.x / 8;
    self->colHi = (self->base.x + (DISPLAY_WIDTH - 1)) / 8;
    self->rowLo = self->base.y / 8;
    self->rowHi = (self->base.y + (DISPLAY_HEIGHT - 1)) / 8;
    for (r = self->rowLo; r <= self->rowHi; r++)
        BgLayer_DrawRow(self, r);
}

void BgLayer_LoadTiles(struct bg_layer *self)
{
    LoadTaggedAsset(self->tileData, (void *)(VRAM + (BgLayer_GetCharBase(self) << 14)));
}

void BgLayer_Reset(struct bg_layer *self, const s32 *pos)
{
    BgLayerBase_Reset(&self->base, pos);
    BgLayer_LoadTiles(self);
    BgLayer_Redraw(self);
    BgLayer_WriteCntReg(self);
}

void BgLayer_Load(struct bg_layer *self, const struct level_layer_desc *desc)
{
    BgLayerBase_SetSource(&self->base, desc);
    if (self->base.enabled) {
        self->tileData = desc->tileData;
        BgLayer_SetPriority(self, desc->cnt);
    }
}
