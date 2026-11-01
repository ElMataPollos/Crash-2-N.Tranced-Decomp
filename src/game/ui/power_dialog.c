#include "core.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/sys/vram_dma_queue.h"
#include "engine/text/font.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/entities/entity.h"
#include "game/ui/cutscene.h"
#include "globals.h"

/* Diálogo de Recompensa de Poder / Jefe (PowerDialog)
 * Gestiona el ciclo de vida, animación de fundido (fade-in / fade-out) con BLDY,
 * renderizado continuo y espera a confirmación con START.
 */

extern void PlaySong(u32 id);
extern void WaitForVBlank(void);
extern s32 KeyInput_Update(void);
extern void UiSprite_Init(struct sprite_obj *self);
extern void UiSprite_Destroy(struct sprite_obj *self);

static inline void IconReserve(struct bitmap_font **m)
{
    ObjVramCursor_Reserve(gObjVramCursor, (*m)->tileCount << 5);
}

void PowerDialog_Init(struct power_dialog *self, const u8 *titleText, const u8 *descText, s32 type)
{
    struct sprite_obj *s;

    BgSetup_Init(&self->bg, 0, 0x1F, 0, 3);
    self->blend.raw = 0;
    self->blend.bits.effect = 3;
    self->blend.bits.bdFirst = 1;
    self->blend.bits.bg0First = 1;
    self->blend.bits.bg1First = 1;
    self->blend.bits.bg2First = 1;
    self->blend.bits.bg3First = 1;
    self->blend.bits.objFirst = 1;
    self->bldy.evy = 16;
    *(vu32 *)REG_ADDR_BLDCNT = self->blend.raw;
    *(vu16 *)REG_ADDR_BLDY = self->bldy.evy;
    self->dispcnt.raw = 0;
    self->dispcnt.bits.objMap1D = 1;
    self->dispcnt.bits.mode = DISPCNT_MODE_0;
    self->dispcnt.bits.bg0 = 1;
    self->dispcnt.bits.obj = 1;
    self->titleText = titleText;
    self->descText = descText;
    PowerDialog_LoadGraphics(self);
    self->frame = 0;

    s = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    UiSprite_Init(s);
    self->icon = s;
    s->bank = &gSpriteBankSet->table->banks[38];
    s->tag = (u8)type;
    Sprite_ResetFrameTimer(s);
    Sprite_ResetFrameIndex(s);
    Sprite_SetAnimDone(s, 0);
    self->icon->base.x = INT_TO_Q8(DISPLAY_CENTER_X);
    self->icon->base.y = INT_TO_Q8(DISPLAY_CENTER_Y);
    self->icon->palette = (u8)Sprite_GetAnimPaletteSlot(self->icon);
    REG_BG0CNT = BgSetup_GetControl(&self->bg);
    *(vu32 *)REG_ADDR_BG0HOFS = 0;
    PlaySong(SONG_INTRO);
}

void PowerDialog_Destroy(struct power_dialog *self)
{
    if (self->icon != NULL) {
        UiSprite_Destroy(self->icon);
        mem_free(self->icon);
        self->icon = NULL;
    }
}

void PowerDialog_Reset(struct power_dialog *self)
{
    self->frame = 0;
    self->bldy.evy = 16;
}

void PowerDialog_Step(struct power_dialog *self)
{
    self->frame++;
    Sprite_AdvanceAnim(self->icon);
}

void PowerDialog_Animate(struct power_dialog *self)
{
    PowerDialog_Step(self);
}

void PowerDialog_CommitFrame(struct power_dialog *self)
{
    WaitForVBlank();
    PaletteCache_Upload(gPaletteCache);
    OamBuffer_Commit(gOamBuffer);
    VramDmaQueue_Flush();
    *(vu16 *)REG_ADDR_BG0HOFS = self->frame >> 3;
    BACKDROP_COLOR = 0;
    *(vu32 *)REG_ADDR_BLDCNT = self->blend.raw;
    *(vu16 *)REG_ADDR_BLDY = self->bldy.evy;
    *(vu16 *)REG_ADDR_DISPCNT = self->dispcnt.raw;
}

void PowerDialog_Loop(struct power_dialog *self)
{
    while (self->bldy.evy != 0) {
        self->bldy.evy--;
        PowerDialog_Draw(self);
        PowerDialog_CommitFrame(self);
        PowerDialog_Step(self);
    }
    do {
        PowerDialog_Draw(self);
        PowerDialog_CommitFrame(self);
        PowerDialog_Step(self);
        KeyInput_Update();
    } while (!(gKeys.half.pressed & START_BUTTON));
    while (self->bldy.evy != 0x10) {
        self->bldy.evy++;
        PowerDialog_Draw(self);
        PowerDialog_CommitFrame(self);
        PowerDialog_Step(self);
    }
    self->dispcnt.raw = 0;
    self->dispcnt.bits.objMap1D = 1;
    PowerDialog_CommitFrame(self);
}

void PowerDialog_Update(struct power_dialog *self)
{
    PowerDialog_Loop(self);
}

void ShowPowerDialog(s32 title, s32 desc, s32 type)
{
    struct power_dialog *dialog;
    u32 v;

    mem_free_bytes(0xC0000000);
    WaitForVBlank();
    BACKDROP_COLOR = 0;
    *(vu16 *)REG_ADDR_DISPCNT = 0;
    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    Font_ResetPalette(gSmallFont);
    Font_ResetPalette(gLargeFont);
    gObjVramCursor->baseTile = 0;
    ObjVramCursor_Reset(gObjVramCursor);
    ObjVramCursor_Reset(gObjVramCursor);
    Font_SetTileBase(gSmallFont, 0);
    IconReserve(&gSmallFont);

    v = gSmallFont->tileCount;

    Font_SetTileBase(gLargeFont, v);
    IconReserve(&gLargeFont);
    ObjVramCursor_Mark(gObjVramCursor);

    dialog = (struct power_dialog *)mem_alloc(sizeof(struct power_dialog), MEM_HEAP_EWRAM);
    PowerDialog_Init(dialog, GetUiText(title), GetUiText(desc), type);
    PowerDialog_Loop(dialog);
    PowerDialog_Destroy(dialog);
    mem_free(dialog);

    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    mem_free_bytes(0xC0000000);
}
