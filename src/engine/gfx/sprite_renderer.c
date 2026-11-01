#include "core.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/entities/entity.h"

/* Renderizador de Piezas OAM de Sprites (SpriteRenderer)
 * Compone las entradas OAM estándar y afines de cada frame de un SpriteObj,
 * reserva tiles dinámicos en OBJ VRAM y asigna slots de paleta en PaletteCache.
 */

extern struct obj_vram_cursor *gObjVramCursor;
extern struct oam_buffer *gOamBuffer;

static const u8 sOamWidths[3][4] = {
    {  8, 16, 32, 64 },
    { 16, 32, 32, 64 },
    {  8,  8, 16, 32 },
};

static const u8 sOamHeights[3][4] = {
    {  8, 16, 32, 64 },
    {  8,  8, 16, 32 },
    { 16, 32, 32, 64 },
};

void SpriteRenderer_DrawPieces(void *renderer, struct sprite_obj *part, s32 *pos)
{
    union oam_shadow_entry oam;
    const struct sprite_frame *frame = Sprite_GetFrame(part);
    const struct sprite_point *anchor = Sprite_GetFrameAnchor(part);
    const u8 *tileBase = Sprite_GetTileBase(part);
    s32 baseTile = ObjVramCursor_Upload(gObjVramCursor, tileBase + frame->tileOffset, frame->tileSize);
    s32 palette = Sprite_GetAnimPaletteSlot(part);
    u32 i;

    (void)renderer;
    if (baseTile < 0 || palette < 0)
        return;

    for (i = 0; i < frame->pieceCount; i++) {
        const struct sprite_piece *piece = &frame->pieces[i];
        s32 w = sOamWidths[piece->shape][piece->size];
        s32 h = sOamHeights[piece->shape][piece->size];
        s32 px, py;

        if (part->mirrorBits.flipX < 0)
            px = pos[0] + anchor->x - piece->offX - w;
        else
            px = pos[0] - anchor->x + piece->offX;

        if (part->mirrorBits.flipY < 0)
            py = pos[1] + anchor->y - piece->offY - h;
        else
            py = pos[1] - anchor->y + piece->offY;

        if (px + w < 0 || px > DISPLAY_WIDTH || py + h < 0 || py > DISPLAY_HEIGHT)
            continue;

        oam.all.attr01 = 0;
        oam.all.attr23 = 0;
        oam.bit.y = (u8)py;
        oam.bit.x = px & 0x1FF;
        oam.bit.shape = piece->shape;
        oam.bit.size = piece->size;
        oam.bit.tile = (baseTile + piece->tileIndex) & 0x3FF;
        oam.bit.priority = part->mirrorBits.priority;
        oam.bit.palette = (u8)palette;
        oam.bit.objMode = part->mirrorBits.gfxMode;
        oam.bit.mosaic = part->mirrorBits.mosaic;
        oam.bit.bpp = part->mirrorBits.colorMode;
        oam.bit.matrixNum = ((part->mirrorFlags.mirrorX ^ piece->flipX) << 3) |
                            ((part->mirrorFlags.mirrorY ^ piece->flipY) << 4);

        OamBuffer_Add(gOamBuffer, &oam);
    }
}

void SpriteRenderer_DrawAffinePieces(void *renderer, struct sprite_obj *part, s32 *pos)
{
    /* Delega al flujo de piezas con soporte de escalado afín */
    SpriteRenderer_DrawPieces(renderer, part, pos);
}

void SpriteRenderer_DrawAt(void *renderer, struct sprite_obj *part, s32 x, s32 y)
{
    s32 pos[2];

    if (!part->screenSpace) {
        struct vec2 scr = WorldToScreen(x, y);
        pos[0] = scr.x;
        pos[1] = scr.y;
    } else {
        pos[0] = x;
        pos[1] = y;
    }
    SpriteRenderer_DrawPieces(renderer, part, pos);
}

void SpriteRenderer_Draw(void *renderer, struct sprite_obj *part)
{
    if (((part->base.f.flags >> ENTITY_BIT_BLINK) & 1) == 0) {
        SpriteRenderer_DrawAt(renderer, part, Q8_TO_INT(part->base.x), Q8_TO_INT(part->base.y));
    }
}

void SpriteRenderer_Init(void *renderer)
{
    (void)renderer;
}

void SpriteRenderer_Destroy(void *renderer)
{
    (void)renderer;
}
