/*
 * src/game/ui/game_over.c
 *
 * Pantalla de Fin de Juego y Continuar (Game Over / Continue Prompt)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Reconstrucción estricta 1-a-1 de baserom.gba.
 */

#include "game/ui/game_over.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/sys/vram_dma_queue.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "globals.h"

#define SFX_MENU_MOVE   0x46
#define SFX_MENU_SELECT 0x49

extern void WaitForVBlank(void);
extern s32 KeyInput_Update(void);
extern void Audio_PlaySfx(u32 sfxId, s32 volume);
extern void Audio_FadeOutMusic(u32 frames);
extern const u8 *GetUiText(s32 index);

extern const struct bg_package gContinuePromptSmokeBg;
extern const struct bg_package gContinuePromptUkaUkaBg;
extern const struct bg_package gContinuePromptGlowBg;
extern const u16 gContinuePromptPalette0[16];
extern const u16 gContinuePromptPalette1[16];
extern const u16 gContinuePromptPalette2[16];
extern const u16 gContinuePromptPalette3[16];
extern const u8 gContinuePromptCursorText[];

void GameOver_InitGraphics(struct game_over *self)
{
    struct palette_cache *cache;
    s32 i;
    u16 *destA;
    u16 *destB;

    gObjVramCursor->baseTile = 0;
    ObjVramCursor_Reset(gObjVramCursor);
    ObjVramCursor_Reset(gObjVramCursor);

    self->font = gSmallFont;
    Font_SetTileBase(self->font, 0);
    Font_SetMargin(self->font, 0);
    ObjVramCursor_Reserve(gObjVramCursor, self->font->tileCount << 5);
    ObjVramCursor_Mark(gObjVramCursor);

    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    PaletteCache_ClaimSlot(gPaletteCache, 0);
    PaletteCache_ClaimSlot(gPaletteCache, 1);
    PaletteCache_ClaimSlot(gPaletteCache, 2);
    PaletteCache_ClaimSlot(gPaletteCache, 3);

    cache = gPaletteCache;
    destA = cache->slots[0];
    destB = cache->slots[2];

    for (i = 0; i < 16; i++) {
        destA[i] = gContinuePromptPalette0[i];
        destA[i + 0x10] = gContinuePromptPalette1[i];
        destB[i] = gContinuePromptPalette2[i];
        destB[i + 0x10] = gContinuePromptPalette3[i];
    }
    PaletteCache_Upload(gPaletteCache);

    self->dispcnt.bits.obj = 1;

    OamBuffer_Reset(gOamBuffer);
    OamBuffer_HideUnused(gOamBuffer);
    WaitForVBlank();
    OamBuffer_Commit(gOamBuffer);
}

void GameOver_Init(struct game_over *self)
{
    self->bg0Buf = BgSetup_Create(0, 0x1f, 0, 3);
    self->bg1Buf = BgSetup_Create(3, 0x1e, 0, 1);
    self->bg2Buf = BgSetup_Create(2, 0x1d, 1, 2);

    BgSetup_Load(self->bg1Buf, &gContinuePromptUkaUkaBg);
    BgSetup_Load(self->bg0Buf, &gContinuePromptSmokeBg);
    BgSetup_Load(self->bg2Buf, &gContinuePromptGlowBg);

    BACKDROP_COLOR = 0;
    self->dispcnt.raw = 0;
    self->dispcnt.bits.objMap1D = 1;
    self->dispcnt.bits.mode = DISPCNT_MODE_0;
    self->dispcnt.bits.bg0 = 1;
    self->dispcnt.bits.bg1 = 1;
    self->dispcnt.bits.bg2 = 1;

    GameOver_InitGraphics(self);

    self->blend.raw = 0;
    self->blend.bits.bg2First = 1;
    self->blend.bits.bg0Second = 1;
    self->blend.bits.eva = 8;
    self->blend.bits.evb = 16;
    self->blend.bits.effect = 1;

    REG_BG0CNT = BgSetup_GetControl(self->bg0Buf);
    *(vu32 *)REG_ADDR_BG0HOFS = 0;
    REG_BG1CNT = BgSetup_GetControl(self->bg1Buf);
    *(vu32 *)REG_ADDR_BG1HOFS = 0;
    REG_BG2CNT = BgSetup_GetControl(self->bg2Buf);
    *(vu32 *)REG_ADDR_BG2HOFS = 0;

    *(vu16 *)REG_ADDR_DISPCNT = self->dispcnt.raw;
    *(vu32 *)REG_ADDR_BLDCNT = self->blend.raw;

    self->blinkCounter = 0;
    self->selection = 0;
    Audio_FadeOutMusic(0);
}

s32 GameOver_Blink(struct game_over *self, s32 option)
{
    if (option == self->selection) {
        return (self->blinkCounter++ >> 1) & 2;
    }
    return 1;
}

void GameOver_CommitFrame(struct game_over *self)
{
    WaitForVBlank();
    OamBuffer_Commit(gOamBuffer);
    VramDmaQueue_Flush(gVramDmaQueue);
    *(vu16 *)REG_ADDR_DISPCNT = self->dispcnt.raw;
}

void GameOver_Draw(struct game_over *self)
{
    s32 w;

    OamBuffer_Reset(gOamBuffer);
    ObjVramCursor_Rewind(gObjVramCursor);

    w = Font_MeasureText(self->font, GetUiText(0x28));
    Font_SetPalette(self->font, 0);
    Font_SetPos(self->font, DISPLAY_ART_X + 0x88 - w, DISPLAY_ART_Y + 0x87);
    Font_DrawText(self->font, GetUiText(0x28));

    Font_SetPalette(self->font, GameOver_Blink(self, 0));
    if (self->selection == 0) {
        Font_SetPos(self->font, DISPLAY_ART_X + 0x90, DISPLAY_ART_Y + 0x87);
        Font_DrawText(self->font, gContinuePromptCursorText);
    }
    Font_SetPos(self->font, DISPLAY_ART_X + 0x98, DISPLAY_ART_Y + 0x87);
    Font_DrawText(self->font, GetUiText(0x29));

    Font_SetPalette(self->font, GameOver_Blink(self, 1));
    if (self->selection == 1) {
        Font_SetPos(self->font, DISPLAY_ART_X + 0x90, DISPLAY_ART_Y + 0x91);
        Font_DrawText(self->font, gContinuePromptCursorText);
    }
    Font_SetPos(self->font, DISPLAY_ART_X + 0x98, DISPLAY_ART_Y + 0x91);
    Font_DrawText(self->font, GetUiText(0x2a));

    OamBuffer_HideUnused(gOamBuffer);
}

s32 GameOver_Loop(struct game_over *self)
{
    s32 dir = 1;
    s32 i = 0;
    s32 level = self->blend.bits.eva;
    struct held_pressed_pair *input = &gKeys.half;

    while (dir >= 0) {
        KeyInput_Update();

        struct held_pressed_pair k = *input;

        if (k.pressed & KEY_A) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            goto done;
        }
        if (k.pressed & KEY_START) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            goto done;
        }
        if ((k.pressed & KEY_UP) && self->selection == 1) {
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
            self->selection = 0;
        }
        if ((input->pressed & KEY_DOWN) && self->selection == 0) {
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
            self->selection = 1;
        }

        GameOver_Draw(self);
        GameOver_CommitFrame(self);

        if (++i > 1) {
            i = 0;
            if (dir != 0) {
                if (--level <= 0) {
                    dir = 0;
                }
            } else {
                if (++level > 15) {
                    dir = 1;
                }
            }
            self->blend.bits.eva = level;
            *(vu32 *)REG_ADDR_BLDCNT = self->blend.raw;
        }
    }

done:
    return self->selection == 0;
}

void GameOver_Destroy(struct game_over *self)
{
    BgSetup_Destroy(self->bg0Buf);
    BgSetup_Destroy(self->bg1Buf);
    BgSetup_Destroy(self->bg2Buf);
}

u8 RunGameOver(void)
{
    struct game_over *self;
    u8 result;

    mem_free_bytes(0xc0000000);
    self = (struct game_over *)mem_alloc(sizeof(struct game_over), 0);
    GameOver_Init(self);
    result = (u8)GameOver_Loop(self);
    GameOver_Destroy(self);
    mem_free(self);
    mem_free_bytes(0xc0000000);

    return result;
}

/* Alias compatible con el nombre de llamada en el bucle de juego */
u8 RunContinuePrompt(void)
{
    return RunGameOver();
}
