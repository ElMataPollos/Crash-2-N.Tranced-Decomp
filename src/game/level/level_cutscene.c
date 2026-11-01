#include "core.h"
#include "gba/io_reg.h"
#include "gba/dma_macros.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "engine/sys/system.h"
#include "engine/sys/display.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/fade.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/ui/cutscene.h"
#include "globals.h"

/* Reproducción de Cinemáticas de Nivel (PlayCutscene / PlayCutsceneByIndex)
 * Configura el hardware en Modo 4 bitmap, inicializa el fondo afín BG2, limpia la paleta,
 * reserva los bloques de la fuente y ejecuta CutscenePlayer con las diapositivas
 * y páginas correspondientes al idioma actual (gLanguage).
 */

extern void WaitForVBlank(void);

void PlayCutscene(s32 idx)
{
    struct cutscene_player player;
    struct aabb box;
    u16 fill;
    s32 zero = 0;
    u16 mode = 0x40;
    u16 *dispcnt = &gDispcnt.raw;

    box.x = DISPLAY_ART_X + 7;
    box.y = DISPLAY_ART_Y + 0x7E;
    box.w = 0xE4;
    box.h = 0x1E;

    *dispcnt = mode;
    Display_SetMode(DISPCNT_MODE_4);
    Display_ShowBg2();
    Display_ShowObj();

    fill = zero;
    DmaFill16From(3, &fill, PLTT, BG_PLTT_SIZE);

    REG_BG2PA = 0x100;
    REG_BG2PB = zero;
    REG_BG2PC = zero;
    REG_BG2PD = 0x100;

    REG_BG2X = zero - INT_TO_Q8(DISPLAY_ART_X);
    REG_BG2Y = zero - INT_TO_Q8(DISPLAY_ART_Y);

    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    Font_SetTileBase(gSmallFont, 0x200);
    Font_ResetPalette(gSmallFont);
    PaletteCache_Upload(gPaletteCache);

    CutscenePlayer_Init(&player);
    player.font = gSmallFont;
    player.box = box;

    SetSlideshowDispcnt(*(u32 *)dispcnt);
    player.base.slides = gCutscenes[idx].slides;
    player.base.count = gCutscenes[idx].count;
    player.pages = gCutsceneTexts[gLanguage][idx];

    CutscenePlayer_Run(&player);

    *dispcnt = mode;
    Display_CommitDispcnt();
    CutscenePlayer_Destroy(&player);
}

void PlayCutsceneByIndex(s32 idx)
{
    PlayCutscene(idx);
}
