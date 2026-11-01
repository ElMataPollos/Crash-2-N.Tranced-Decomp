#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/util/util.h"
#include "engine/gfx/sprite_pipeline.h"

/* Primitivas de Escalado Afín de Cajas Sprite (ScaledSprite)
 */

void ScaledSprite_Fit(struct scaled_sprite *self, s32 width, s32 height)
{
    const s32 *widths;
    const s32 *heights;
    s32 best;
    s32 i;
    s32 idx;

    self->width = width;
    self->height = height;
    best = 0x1000;
    for (i = 0, widths = gObjSizeWidths, heights = gObjSizeHeights; i < 12; i++) {
        if (width <= widths[i] * 2 && height <= heights[i] * 2 && widths[i] * heights[i] < best) {
            best = widths[i] * heights[i];
            self->sizeIndex = i;
        }
    }
    idx = self->sizeIndex;
    self->oam.size = idx;
    self->oam.shape = idx >> 2;
    self->oam.tileNum = 0x400 - best / 32;
    self->scaleX = FixedDiv(widths[idx] << 8, width << 8);
    self->scaleY = FixedDiv(heights[idx] << 8, height << 8);
    if (self->scaleX < 0x100 || self->scaleY < 0x100)
        self->oam.affineMode = OAM_AFFINE_MODE_DOUBLE;
    else if (self->scaleX > 0x100 || self->scaleY > 0x100)
        self->oam.affineMode = OAM_AFFINE_MODE_AFFINE;
    else
        self->oam.affineMode = OAM_AFFINE_MODE_NORMAL;
}

void ScaledSprite_Draw(struct scaled_sprite *self)
{
    struct oam_buffer *buf;
    s32 n;

    switch (self->oam.affineMode) {
    case OAM_AFFINE_MODE_NORMAL:
        self->oam.x = self->x;
        self->oam.y = self->y;
        break;
    case OAM_AFFINE_MODE_AFFINE:
        self->oam.x = self->x - (gObjSizeWidths[self->sizeIndex] - self->width) / 2;
        self->oam.y = self->y - (gObjSizeHeights[self->sizeIndex] - self->height) / 2;
        break;
    case OAM_AFFINE_MODE_DOUBLE:
        self->oam.x = self->x + self->width / 2 - gObjSizeWidths[self->sizeIndex];
        self->oam.y = self->y + self->height / 2 - gObjSizeHeights[self->sizeIndex];
        break;
    }
    if (self->oam.affineMode == OAM_AFFINE_MODE_NORMAL) {
        self->oam.matrixBit3 = 0;
        self->oam.matrixBit4 = 0;
    } else {
        buf = gOamBuffer;
        n = buf->matrixCount++;
        self->oam.matrixLo = n;
        self->oam.matrixBit3 = n >> 3;
        self->oam.matrixBit4 = n >> 4;

        u16 param = self->scaleX;
        s32 i = n * 4;
        buf->table[i].attr[3] = param;
        buf->table[i + 1].attr[3] = 0;
        buf->table[i + 2].attr[3] = 0;
        param = self->scaleY;
        buf->table[i + 3].attr[3] = param;
    }
    OamBuffer_Add(gOamBuffer, &self->oam);
}

void ScaledSprite_SetColor(struct scaled_sprite *self, s32 color)
{
    u32 nibble;
    u32 dest;

    self->color = color;
    self->oam.palette = color / 16;
    nibble = color & 0xf;
    nibble |= nibble << 4 | nibble << 8 | nibble << 12;
    dest = (u32)(OBJ_VRAM0 + 0x3C0 * TILE_SIZE_4BPP);
    DmaFill16(3, nibble, dest, 0x800);
}

void ScaledSprite_SetPriority(struct scaled_sprite *self, u32 priority)
{
    self->oam.priority = priority;
}

void ScaledSprite_SetPos(struct scaled_sprite *self, screen_ux_t x, screen_uy_t y)
{
    self->x = x;
    self->y = y;
}

void ScaledSprite_ResetAttrs(struct scaled_sprite *self)
{
    self->oam.objMode = OAM_OBJ_MODE_NORMAL;
    self->oam.mosaic = 0;
    self->oam.bpp = 0;
    self->oam.shape = 0;
    self->oam.priority = 0;
}
