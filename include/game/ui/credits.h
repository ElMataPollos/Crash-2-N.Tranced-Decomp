#ifndef GUARD_GAME_UI_CREDITS_H
#define GUARD_GAME_UI_CREDITS_H

#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/graphics_package.h"
#include "engine/text/font.h"

#define CREDITS_TILEMAP_UNMAPPED 0x1000
#define CREDITS_MAX_DMA_ENTRIES  0x200
#define CREDITS_MAX_VISIBLE_ROWS 32

struct credits_dma_entry {
    const void *src;
    void *dst;
    u32 count;
    u32 mode;
};

struct credits_tile_layer {
    void *vramBase;
    s32 baseTile;
    void *dmaQueue;
    u16 *tileMap;
    u16 *refCounts;
    u32 allocCount;
    u16 width;
    u16 height;
    u32 totalTiles;
    s32 maxTiles;
};

struct credits_text_line {
    const char *text;
    u32 fontId;
    s16 posX;
    s16 posY;
    u16 width;
    u16 height;
    u8 alignment;
    u8 flags;
};

struct credits {
    s32 scrollX;
    s32 scrollY;
    s32 scrollSpeedX;
    s32 scrollSpeedY;
    s32 fastSpeedX;
    s32 fastSpeedY;
    s32 minScrollX;
    s32 minScrollY;
    s32 maxScrollX;
    s32 maxScrollY;
    u32 speedFactor;
    u32 lineSpacing;
    u32 currentLine;
    u32 totalLines;
    u8 isFinished;
    u8 fastForwardActive;
    u8 flags;
    u8 pad[1];
    void *vramTileBase;
    u16 *tileMapping;
    u16 *tileRefCounts;
    u32 tileAllocCount;
    struct credits_dma_entry dmaQueue[CREDITS_MAX_DMA_ENTRIES];
    u32 dmaQueueCount;
    struct bitmap_font *font;
    struct credits_tile_layer layer;
};

/* Prototipos formales de las 38 funciones del subsistema de Créditos */
u16 Credits_MapTileLookup(struct credits *self, u32 tileEntry);
u32 Credits_GetTileWidth(const struct credits *self);
u32 Credits_GetLayerMode(const struct credits *self);
void Credits_LoadTextRowTiles(struct credits *self, u32 row, void *dest);
void Credits_UpdateTileMapping(struct credits *self, s32 logicalTile, s32 hwTile);
void Credits_FreeTileBuffers(struct credits *self, u32 flags);
void Credits_AllocTileBuffers(struct credits *self, const u16 *dims);
void Credits_InitTileMap(struct credits *self, s32 width, s32 height);
void Credits_SetupLayers(struct credits *self, const void *layerPkg, s32 maxTiles);
s32 Credits_GetScrollX(const struct credits *self);
s32 Credits_GetScrollY(const struct credits *self);
s32 Credits_ClampScrollY(s32 dummy, s32 scrollY);
void Credits_UpdateScrollPosition(struct credits *self, u32 *pos);
void Credits_ProcessScrollStep(struct credits *self, s32 *pos);
void Credits_ResetScroll(struct credits *self, u32 totalHeight);
void Credits_ClearTextBuffer(struct credits *self);
void Credits_InitTextBuffer(struct credits *self);
void Credits_CopyTileData(struct credits *self, const void *src, void *dst, u32 size, u32 mode);
void Credits_ResetState(struct credits *self);
bool8 Credits_IsScrollFinished(const struct credits *self);
void Credits_CheckBounds(struct credits *self);
void Credits_UpdateVisibleLines(struct credits *self);
void Credits_SetScrollSpeed(struct credits *self, s32 speedX, s32 speedY);
void Credits_GetScrollSpeed(const struct credits *self, s32 *speed);
void Credits_SetFastForward(struct credits *self, s32 fastX, s32 fastY);
void Credits_GetFastForward(const struct credits *self, s32 *fast);
void Credits_Update(struct credits *self);
void Credits_StepAnimation(struct credits *self);
void Credits_HandleInput(struct credits *self);
void Credits_AudioCallback(struct credits *self, s32 channel);
void Credits_SetSpeedFactor(struct credits *self, s32 factor);
void Credits_Destroy(struct credits *self, u32 flags);
void Credits_RenderLines(struct credits *self);
void Credits_SetupOamBuffer(struct credits *self);
s32 Credits_DrawGlyphs(struct credits *self, s32 *pos, s32 *bounds, s32 *scale, s16 baseTile);
void Credits_SetLineSpacing(struct credits *self, s32 spacing);
void Credits_FormatLine(struct credits *self, u32 lineIdx, u8 alignMode);
void Credits_Draw(struct credits *self, void *pos, void *bounds, void *scale);

#endif /* GUARD_GAME_UI_CREDITS_H */
