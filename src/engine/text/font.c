#include "core.h"
#include "engine/text/font.h"
#include "game/entities/entity.h"

/* Motor de Fuentes Bitmap Basadas en Objetos OAM (Font, SmallFont, LargeFont)
 * Mide cadenas de texto, transfiere hojas de glifos comprimidas a OBJ_VRAM0 y dibuja cada carácter
 * como una entrada OAM independiente.
 */

extern void LoadTaggedAsset(const void *asset, void *dest);
extern void CpuSet(const void *src, void *dst, u32 control);
extern u32 __udivsi3(u32 n, u32 d);
extern struct palette_cache *gPaletteCache;
extern struct sprite_bank_set *gSpriteBankSet;
extern struct oam_buffer *gOamBuffer;
extern const u8 gSmallFontChars[];
extern const u8 gLargeFontChars[];
extern const struct icon_glyph_metrics gSmallFontGlyphs[];
extern const struct icon_glyph_metrics gLargeFontGlyphs[];
extern const void *gSmallFontTiles;
extern const void *gLargeFontTiles;

u16 Font_MeasureText(struct bitmap_font *self, const u8 *text)
{
    u32 maxWidth = 0;
    u32 cur = 0;
    u8 c;

    for (; (c = *text) != 0; text++) {
        switch (c) {
        case ' ':
            cur += self->spaceWidth;
            break;
        case '\n':
            if (cur > maxWidth)
                maxWidth = cur;
            cur = 0;
            break;
        default:
            cur += self->glyphRecords[self->charLookup[c]].width;
            break;
        }
    }
    return (u16)(cur > maxWidth ? cur : maxWidth);
}

void Font_UploadTiles(struct bitmap_font *self)
{
    const void *asset = self->tiles;
    self->tileCount = *(const u32 *)asset >> 13;
    LoadTaggedAsset(asset, (void *)(OBJ_VRAM0 + (self->tileBase << 5)));
}

void Font_SetPalette(struct bitmap_font *self, u8 palette)
{
    self->oam_scratch.palette = palette;
}

void Font_ResetPalette(struct bitmap_font *self)
{
    u8 slot = PaletteCache_GetSlot(gPaletteCache, gSpriteBankSet->table->banks[35].anims->paletteId);
    self->oam_scratch.palette = slot;
}

void Font_SetTileBase(struct bitmap_font *self, u32 base)
{
    self->tileBase = base;
    Font_UploadTiles(self);
}

u16 Font_GetX(struct bitmap_font *self) { return self->posX; }
u16 Font_GetY(struct bitmap_font *self) { return self->posY; }
void Font_SetMargin(struct bitmap_font *self, u16 x) { self->marginX = x; }
u16 Font_GetMargin(struct bitmap_font *self) { return self->marginX; }

void Font_NewLineAt(struct bitmap_font *self, u16 y)
{
    self->posX = self->marginX;
    self->posY = y;
}

void Font_SetPos(struct bitmap_font *self, u16 x, u16 y)
{
    self->posX = x;
    self->posY = y;
}

u32 Font_GetTileCount(struct bitmap_font *self)
{
    return self->tileCount;
}

s32 Font_HeightToLines(struct bitmap_font *self, u16 height)
{
    return (s32)__udivsi3(height, self->lineHeight);
}

void Font_Init(struct bitmap_font *self)
{
    u32 zero = 0;
    self->posX = 0;
    self->posY = 0;
    self->marginX = 0;
    self->tileCount = 0;
    CpuSet(&zero, self, (1 << 26) | (1 << 24) | 2);
}

void Font_DrawGlyph(struct bitmap_font *self, u8 charByte)
{
    struct oam_attrs *oam = &self->oam_scratch;
    u8 glyph = self->charLookup[charByte];
    u8 *y = (u8 *)&self->posY;

    oam->x = self->posX;
    oam->y = (u8)(self->glyphRecords[glyph].yOffset + *y);
    oam->shape = self->glyphRecords[glyph].shape;
    oam->tile = (self->tileBase + glyph * self->glyphTileStride) & 0x3FF;
    OamBuffer_Add(gOamBuffer, self);
    self->posX += self->glyphRecords[glyph].width;
}

void Font_PutChar(struct bitmap_font *self, u32 charByte)
{
    u8 c = (u8)charByte;
    switch (c) {
    case ' ':
        self->posX += self->spaceWidth;
        break;
    case '\n':
        self->posX = self->marginX;
        self->posY += self->lineHeight;
        break;
    default:
        Font_DrawGlyph(self, c);
        break;
    }
}

void Font_DrawText(struct bitmap_font *self, const u8 *str)
{
    u8 c;
    for (c = *str; c != 0; c = *++str) {
        Font_PutChar(self, c);
    }
}

void SmallFont_Init(struct bitmap_font *self)
{
    u32 i, j;

    Font_Init(self);
    self->lineHeight = 9;
    self->spaceWidth = 4;
    self->tiles = gSmallFontTiles;
    self->glyphTileStride = 2;
    self->glyphRecords = gSmallFontGlyphs;
    for (i = 0; i <= 0xFF; i++) {
        self->charLookup[i] = 0;
        for (j = 0; j <= 0x4F; j++) {
            if (gSmallFontChars[j] == i) {
                self->charLookup[i] = (u8)j;
                break;
            }
        }
    }
}

void LargeFont_Init(struct bitmap_font *self)
{
    u32 i, j;

    Font_Init(self);
    self->lineHeight = 0x10;
    self->spaceWidth = 6;
    self->glyphTileStride = 4;
    self->glyphRecords = gLargeFontGlyphs;
    self->tiles = gLargeFontTiles;
    self->oam_scratch.size = 1;
    for (i = 0; i <= 0xFF; i++) {
        self->charLookup[i] = 0;
        for (j = 0; j <= 0x4B; j++) {
            if (gLargeFontChars[j] == i) {
                self->charLookup[i] = (u8)j;
                break;
            }
        }
    }
}
