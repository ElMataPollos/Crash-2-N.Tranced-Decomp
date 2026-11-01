#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/entities/entity.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Funciones de renderizado y animación del Menú de Pausa (PauseMenu)
 * Referencia: ref/crashxs/src/game/ui/pause_menu_draw.cpp
 */

extern void UiSprite_DrawWithOffset(struct sprite_obj *self, s32 x, s32 y);

void PauseMenu_Animate(struct pause_menu *self)
{
    struct sprite_obj *icon;
    s32 i;

    switch (self->page) {
    case 0:
        Sprite_AdvanceAnim(self->crystalIcon);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            Sprite_AdvanceAnim(self->powerIcons[i]);
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            Sprite_AdvanceAnim(self->gemIcons[i]);
        }
        break;
    case 3:
        for (i = 0; i < 3; i++) {
            Sprite_AdvanceAnim(self->relicIcons[i]);
        }
        break;
    case 4:
        Sprite_AdvanceAnim(self->trialIcon);
        break;
    }

    self->pageTimer--;
    if (self->pageTimer == 0) {
        self->page++;
        if (self->page >= 5)
            self->page = 0;
        self->pageTimer = 0xB4;
    }

    if (self->blinkTimer != 0) {
        self->blinkTimer--;
    } else {
        icon = self->blinkEyes;
        if (icon->animDone != 0) {
            icon->tag = 0;
            Sprite_ResetFrameTimer(icon);
            Sprite_ResetFrameIndex(icon);
            Sprite_SetAnimDone(icon, 0);
            self->blinkTimer = RandRange(0x78) + 0x78;
        } else {
            Sprite_AdvanceAnim(icon);
        }
    }
}

void PauseMenu_Draw(struct pause_menu *self)
{
    const u8 *label;
    u32 width;
    screen_ux_t x;
    u32 t;

    OamBuffer_Reset(gOamBuffer);
    ObjVramCursor_Rewind(gObjVramCursor);

    t = DISPLAY_WIDTH - Font_MeasureText(gLargeFont, self->levelName);
    x = t >> 1;
    Font_SetPos(gLargeFont, x, DISPLAY_ART_Y + 0x0E);
    Font_DrawText(gLargeFont, self->levelName);

    label = self->levelLabel;
    if (label != NULL) {
        Font_SetPos(gLargeFont, DISPLAY_ART_X + 0x20, DISPLAY_ART_Y + 0x26);
        Font_DrawText(gLargeFont, label);
        Font_DrawText(gLargeFont, self->levelNumber);
    }

    width = Font_MeasureText(gLargeFont, self->percentText);
    t = DISPLAY_ART_X + 0x8C;
    x = t - width;
    Font_SetPos(gLargeFont, x, DISPLAY_ART_Y + 0x88);
    Font_DrawText(gLargeFont, self->percentText);

    PauseMenu_DrawRows(self);
    PauseMenu_DrawPageTitle(self);

    switch (self->page) {
    case 0:
        PauseMenu_DrawCrystalsPage(self);
        break;
    case 1:
        PauseMenu_DrawPowersPage(self);
        break;
    case 2:
        PauseMenu_DrawGemsPage(self);
        break;
    case 3:
        PauseMenu_DrawRelicsPage(self);
        break;
    case 4:
        PauseMenu_DrawTimeTrialPage(self);
        break;
    }

    if (self->blinkTimer == 0)
        UiSprite_DrawWithOffset(self->blinkEyes, 0, 0);

    OamBuffer_HideUnused(gOamBuffer);
}

void PauseMenu_DrawRows(struct pause_menu *self)
{
    s32 y = DISPLAY_ART_Y + 0x4A;
    s32 i;

    for (i = 0; i < self->rowCount; i++) {
        const u8 *label;
        s32 x;

        if (i == self->cursor)
            Font_SetPalette(gSmallFont, 0xF);
        else
            Font_ResetPalette(gSmallFont);

        label = GetUiText(self->rows[i].labelId);
        x = DISPLAY_ART_X + 0x32 - ((u32)Font_MeasureText(gSmallFont, label) >> 1);

        switch (self->rows[i].type) {
        case PAUSE_ROW_TYPE_MUSIC:
            x -= (u32)Font_MeasureText(gSmallFont, self->musicVolumeText) >> 1;
            Font_SetPos(gSmallFont, x, y);
            Font_DrawText(gSmallFont, label);
            Font_DrawText(gSmallFont, self->musicVolumeText);
            break;
        case PAUSE_ROW_TYPE_SOUND:
            x -= (u32)Font_MeasureText(gSmallFont, self->soundVolumeText) >> 1;
            Font_SetPos(gSmallFont, x, y);
            Font_DrawText(gSmallFont, label);
            Font_DrawText(gSmallFont, self->soundVolumeText);
            break;
        default:
            Font_SetPos(gSmallFont, x, y);
            Font_DrawText(gSmallFont, label);
            break;
        }

        y += self->rowSpacing;
    }

    Font_ResetPalette(gSmallFont);
}
