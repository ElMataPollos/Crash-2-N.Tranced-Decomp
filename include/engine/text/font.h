#ifndef GUARD_ENGINE_TEXT_FONT_H
#define GUARD_ENGINE_TEXT_FONT_H

#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"

struct icon_glyph_metrics {
    u8 width;
    s8 yOffset;
    u8 shape;
    u8 pad;
};

struct bitmap_font {
    struct oam_attrs oam_scratch;
    u8 charLookup[0x100];
    u32 tileBase;
    const struct icon_glyph_metrics *glyphRecords;
    u16 posX;
    u16 posY;
    u16 marginX;
    u16 lineHeight;
    u16 spaceWidth;
    u16 pad_122;
    s32 glyphTileStride;
    const void *tiles;
    u32 tileCount;
    const void *vtable;
};

u16 Font_MeasureText(struct bitmap_font *self, const u8 *text);
void Font_UploadTiles(struct bitmap_font *self);
void Font_SetPalette(struct bitmap_font *self, u8 palette);
void Font_ResetPalette(struct bitmap_font *self);
void Font_SetTileBase(struct bitmap_font *self, u32 base);
u16 Font_GetX(struct bitmap_font *self);
u16 Font_GetY(struct bitmap_font *self);
void Font_SetMargin(struct bitmap_font *self, u16 x);
u16 Font_GetMargin(struct bitmap_font *self);
void Font_NewLineAt(struct bitmap_font *self, u16 y);
void Font_SetPos(struct bitmap_font *self, u16 x, u16 y);
u32 Font_GetTileCount(struct bitmap_font *self);
s32 Font_HeightToLines(struct bitmap_font *self, u16 height);
void Font_Init(struct bitmap_font *self);
void Font_DrawGlyph(struct bitmap_font *self, u8 charByte);
void Font_PutChar(struct bitmap_font *self, u32 charByte);
void Font_DrawText(struct bitmap_font *self, const u8 *str);
void SmallFont_Init(struct bitmap_font *self);
void LargeFont_Init(struct bitmap_font *self);

extern struct bitmap_font *gSmallFont;
extern struct bitmap_font *gLargeFont;

#endif /* GUARD_ENGINE_TEXT_FONT_H */
