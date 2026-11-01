#include "core.h"
#include "constants/progress_flags.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/entities/entity.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Páginas de Coleccionables del Menú de Pausa (Poderes, Gemas, Reliquias)
 * Referencia: ref/crashxs/src/game/ui/pause_menu_collectibles.cpp
 */

extern void UiSprite_DrawWithOffset(struct sprite_obj *self, s32 x, s32 y);

void PauseMenu_DrawPowersPage(struct pause_menu *self)
{
    s32 none = 1;

    if (self->progress->flags & PROGRESS_FLAG_SUPER_BODY_SLAM) {
        UiSprite_DrawWithOffset(self->powerIcons[0], 0, 0);
        none = 0;
    }
    if (self->progress->flags & PROGRESS_FLAG_DOUBLE_JUMP) {
        UiSprite_DrawWithOffset(self->powerIcons[1], 0, 0);
        none = 0;
    }
    if (self->progress->flags & PROGRESS_FLAG_TORNADO_SPIN) {
        UiSprite_DrawWithOffset(self->powerIcons[2], 0, 0);
        none = 0;
    }
    if (self->progress->flags & PROGRESS_FLAG_TURBO_RUN) {
        UiSprite_DrawWithOffset(self->powerIcons[3], 0, 0);
        none = 0;
    }

    if (none) {
        const u8 *label = GetUiText(0x3A);
        u32 width = Font_MeasureText(gSmallFont, label);

        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xC2 - (width >> 1), DISPLAY_ART_Y + 0x64);
        Font_DrawText(gSmallFont, label);
    }
}

void PauseMenu_DrawGemsPage(struct pause_menu *self)
{
    if (self->progress->flags & PROGRESS_FLAG_RED_GEM)
        UiSprite_DrawWithOffset(self->gemIcons[1], 0, 0);
    if (self->progress->flags & PROGRESS_FLAG_GREEN_GEM)
        UiSprite_DrawWithOffset(self->gemIcons[2], 0, 0);
    if (self->progress->flags & PROGRESS_FLAG_BLUE_GEM)
        UiSprite_DrawWithOffset(self->gemIcons[3], 0, 0);
    if (self->progress->flags & PROGRESS_FLAG_YELLOW_GEM)
        UiSprite_DrawWithOffset(self->gemIcons[4], 0, 0);

    UiSprite_DrawWithOffset(self->gemIcons[0], 0, 0);

    Font_SetPos(gSmallFont, gPauseGemIconPos[0].x - 0x14, gPauseGemIconPos[0].y - 4);
    Font_DrawText(gSmallFont, self->clearGemCount);
    Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xB4, DISPLAY_ART_Y + 0x80);
    PauseMenu_DrawFraction(self->gemCount, self->gemTotal);
}

void PauseMenu_DrawRelicsPage(struct pause_menu *self)
{
    s32 i;

    for (i = 0; i <= 2; i++)
        UiSprite_DrawWithOffset(self->relicIcons[i], 0, 0);

    Font_SetPos(gSmallFont, gPauseRelicIconPos[2].x - 4, gPauseRelicIconPos[2].y + 0x0E);
    Font_DrawText(gSmallFont, self->sapphireCount);

    Font_SetPos(gSmallFont, gPauseRelicIconPos[1].x - 4, gPauseRelicIconPos[1].y + 0x0E);
    Font_DrawText(gSmallFont, self->goldCount);

    Font_SetPos(gSmallFont, gPauseRelicIconPos[0].x - 4, gPauseRelicIconPos[0].y + 0x0E);
    Font_DrawText(gSmallFont, self->platinumCount);

    Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xB4, DISPLAY_ART_Y + 0x80);
    PauseMenu_DrawFraction(self->relicCount, self->relicTotal);
}
