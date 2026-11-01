#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/entities/entity.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Renderizado de páginas individuales del Menú de Pausa y CommitFrame
 * Referencia: ref/crashxs/src/game/ui/pause_menu_pages_draw.cpp
 */

extern void WaitForVBlank(void);
extern void FlushVramDmaQueue(void);
extern void UiSprite_DrawWithOffset(struct sprite_obj *self, s32 x, s32 y);

void PauseMenu_DrawTimeTrialPage(struct pause_menu *self)
{
    u32 w;

    if (self->trialEarned)
        UiSprite_DrawWithOffset(self->trialIcon, 0, 0);

    w = Font_MeasureText(gSmallFont, self->timeText);
    Font_SetPos(gSmallFont, gPauseTimeTrialIconPos.x - (w >> 1) - 2, gPauseTimeTrialIconPos.y - 0x23);
    Font_DrawText(gSmallFont, self->timeText);
}

void PauseMenu_DrawCrystalsPage(struct pause_menu *self)
{
    UiSprite_DrawWithOffset(self->crystalIcon, 0, 0);
    Font_SetPos(gSmallFont, gPauseCrystalIconPos.x - 0x2C, gPauseCrystalIconPos.y - 8);
    PauseMenu_DrawFraction(self->crystalCount, self->crystalTotal);
}

void PauseMenu_DrawPageTitle(struct pause_menu *self)
{
    const u8 *label = GetUiText(gPauseMenuPageTitles[self->page]);
    u32 w = Font_MeasureText(gSmallFont, label);

    Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xC2 - (w >> 1), DISPLAY_ART_Y + 0x2C);
    Font_DrawText(gSmallFont, label);
}

void PauseMenu_CommitFrame(struct pause_menu *self)
{
    WaitForVBlank();
    PaletteCache_Upload(gPaletteCache);
    OamBuffer_Commit(gOamBuffer);
    FlushVramDmaQueue();
    BACKDROP_COLOR = 0;
    *(vu32 *)REG_ADDR_BLDCNT = self->blend.raw;
    *(vu16 *)REG_ADDR_BLDY = self->bldy.evy;
    *(vu16 *)REG_ADDR_DISPCNT = self->dispcnt.raw;
}
