#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "engine/sys/system.h"
#include "engine/util/aabb.h"
#include "game/entities/entity.h"
#include "game/ui/cutscene.h"
#include "globals.h"

/* Renderizado del Diálogo de Recompensa de Poder (PowerDialog)
 * Dibuja el icono centrado en pantalla, el título de la habilidad en fuente grande,
 * la descripción ajustada en caja con la fuente pequeña, y el mensaje de confirmación START.
 */

void PowerDialog_LoadGraphics(struct power_dialog *self)
{
    BgSetup_Load(&self->bg, &gMenuSkyBg);
}

void PowerDialog_DrawIcon(struct power_dialog *self)
{
    Sprite_DrawWithOffset(self->icon, 0, 0);
}

void PowerDialog_DrawText(struct power_dialog *self)
{
    struct aabb box;
    screen_w_t w;
    const u8 *n;
    screen_ux_t x;

    w = Font_MeasureText(gLargeFont, self->titleText);
    x = (u32)(DISPLAY_WIDTH - w) >> 1;
    Font_SetPos(gLargeFont, (u16)x, DISPLAY_ART_Y + 0x2D);
    Font_DrawText(gLargeFont, self->titleText);

    SetAabbPos(&box, DISPLAY_ART_X + 0x10, DISPLAY_ART_Y + 0x6A);
    SetAabbSize(&box, 0xD0, 0x35);
    DrawWrappedTextInBox(self->descText, gSmallFont, &box, WRAPPED_TEXT_MODE_BUFFERED);

    n = GetUiText(0x2E);
    w = Font_MeasureText(gSmallFont, n);
    x = (u32)(DISPLAY_WIDTH - w) >> 1;
    Font_SetPos(gSmallFont, (u16)x, DISPLAY_ART_Y + 0x90);
    Font_DrawText(gSmallFont, n);
}

void PowerDialog_Draw(struct power_dialog *self)
{
    OamBuffer_Reset(gOamBuffer);
    ObjVramCursor_Rewind(gObjVramCursor);
    PowerDialog_DrawIcon(self);
    PowerDialog_DrawText(self);
    OamBuffer_HideUnused(gOamBuffer);
}

void ShowTurboRunDialog(void)
{
    ShowPowerDialog(0x3F, 0x43, 1);
}

void ShowTornadoSpinDialog(void)
{
    ShowPowerDialog(0x3E, 0x42, 0);
}

void ShowDoubleJumpDialog(void)
{
    ShowPowerDialog(0x3D, 0x41, 2);
}

void ShowSuperBodySlamDialog(void)
{
    ShowPowerDialog(0x3C, 0x40, 3);
}
