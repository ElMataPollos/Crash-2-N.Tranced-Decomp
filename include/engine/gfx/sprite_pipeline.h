#ifndef GUARD_SPRITE_PIPELINE_H
#define GUARD_SPRITE_PIPELINE_H

#include "core.h"
#include "engine/gfx/gfx.h"

/* Estructuras y gestores del pipeline de Sprites, OAM, VRAM Cursor y Caché de Paletas */

struct oam_buffer {
    s32 count;
    s32 base;
    s32 matrixCount;
    union oam_shadow_entry table[OAM_ENTRY_COUNT];
};

struct obj_vram_cursor {
    u32 mark;
    u32 offset;
    s32 baseTile;
};

struct palette_cache {
    u16 count;
    const u8 *palettes;
    u8 *slotOf;
    u8 isFree[16];
    u8 locked[16];
    u16 slots[16][16];
    u8 dirty;
};

struct bg_package {
    s32 width;
    s32 height;
    void *paletteAsset;
    void *tileAsset;
    void *mapAsset;
};

union bgcnt {
    u16 raw;
    struct {
        u16 priority:2;
        u16 charBase:2;
        u16:2;
        u16 mosaic:1;
        u16 colorMode:1;
        u16 screenBase:5;
        u16 wrap:1;
        u16 size:2;
    } bits;
};

struct bg_setup {
    u32 charBlock;
    u32 screenBlock;
    u32 paletteBank;
    union bgcnt ctrl;
};

struct scaled_sprite {
    screen_x_t x;
    screen_y_t y;
    screen_w_t width;
    screen_h_t height;
    struct oam_attrs oam;
    s32 sizeIndex;
    s32 color;
    s32 scaleX;
    s32 scaleY;
};

extern struct oam_buffer *gOamBuffer;
extern struct obj_vram_cursor *gObjVramCursor;
extern struct palette_cache *gPaletteCache;

/* OamBuffer */
void OamBuffer_SetAffineScales(struct oam_buffer *self, u16 *scales, s32 n);
void OamBuffer_Append(struct oam_buffer *self, void *entries, s32 n);
void OamBuffer_HideUnused(struct oam_buffer *self);
void OamBuffer_Rewind(struct oam_buffer *self);
void OamBuffer_MarkBase(struct oam_buffer *self);
void OamBuffer_Reset(struct oam_buffer *self);
void OamBuffer_Commit(struct oam_buffer *self);
void OamBuffer_Add(struct oam_buffer *self, const void *entry);
void OamBuffer_Destroy(struct oam_buffer *self);
void OamBuffer_Init(struct oam_buffer *self);

/* ObjVramCursor */
void ObjVramCursor_Rewind(struct obj_vram_cursor *self);
void ObjVramCursor_Mark(struct obj_vram_cursor *self);
s32 ObjVramCursor_GetFreeBytes(struct obj_vram_cursor *self);
s32 ObjVramCursor_GetTile(struct obj_vram_cursor *self);
void ObjVramCursor_Reset(struct obj_vram_cursor *self);
s32 ObjVramCursor_Reserve(struct obj_vram_cursor *self, s32 size);
s32 ObjVramCursor_Upload(struct obj_vram_cursor *self, const void *src, s32 size);
void ObjVramCursor_Destroy(struct obj_vram_cursor *self);
void ObjVramCursor_Init(struct obj_vram_cursor *self, s32 count);

/* PaletteCache */
void PaletteCache_LoadSlot(struct palette_cache *self, s32 slot, s32 id);
void PaletteCache_BindSlot(struct palette_cache *self, s32 slot, s32 id);
s32 PaletteCache_ClaimSlot(struct palette_cache *self, s32 slot);
void PaletteCache_Unlock(struct palette_cache *self, s32 id);
void PaletteCache_Lock(struct palette_cache *self, s32 id);
void PaletteCache_UploadSlot(struct palette_cache *self, s32 slot);
void PaletteCache_Upload(struct palette_cache *self);
u8 PaletteCache_GetSlot(struct palette_cache *self, s32 id);
s32 PaletteCache_FreeSlot(struct palette_cache *self, s32 slot);
void PaletteCache_FreeUnlockedSlots(struct palette_cache *self);
void PaletteCache_SetSource(struct palette_cache *self, u16 n, const u8 *records);
void PaletteCache_Clear(struct palette_cache *self);
void PaletteCache_Destroy(struct palette_cache *self);
void PaletteCache_Init(struct palette_cache *self);

/* BgSetup */
void BgSetup_Load(struct bg_setup *self, const struct bg_package *pkg);
u16 BgSetup_GetControl(struct bg_setup *self);
void BgSetup_Init(struct bg_setup *self, u32 charBlock, u32 screenBlock, u32 paletteBank, u32 priority);

/* ScaledSprite */
void ScaledSprite_Fit(struct scaled_sprite *self, s32 width, s32 height);
void ScaledSprite_Draw(struct scaled_sprite *self);
void ScaledSprite_SetColor(struct scaled_sprite *self, s32 color);
void ScaledSprite_SetPriority(struct scaled_sprite *self, u32 priority);
void ScaledSprite_SetPos(struct scaled_sprite *self, screen_ux_t x, screen_uy_t y);
void ScaledSprite_ResetAttrs(struct scaled_sprite *self);

#endif /* GUARD_SPRITE_PIPELINE_H */
