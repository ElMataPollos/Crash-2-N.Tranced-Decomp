#include "core.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Widgets, control de volumen, formateo de números y cursor del Menú de Pausa
 * Referencia: ref/crashxs/src/game/ui/pause_menu_widgets.cpp
 */

extern void Audio_SetMusicVolume(u32 volume);
extern void Audio_SetSfxVolume(u32 volume);
extern void Audio_PlaySfx(u32 sfxId, s32 volume);

#ifndef SFX_HUD_COLLECT
#define SFX_HUD_COLLECT 0x4B
#endif

void PauseMenu_DrawFraction(const u8 *count, const u8 *total)
{
    screen_ux_t x;
    screen_uy_t y;

    Font_DrawText(gSmallFont, count);

    x = gSmallFont->posX;
    y = gSmallFont->posY;

    Font_SetPos(gLargeFont, x - 2, y);
    Font_DrawGlyph(gLargeFont, '/');

    Font_SetPos(gSmallFont, Font_GetX(gLargeFont) - 5, Font_GetY(gLargeFont) + 8);
    Font_DrawText(gSmallFont, total);
}

static inline void FormatPercent(u8 *buf, s32 value)
{
    s32 len;

    buf[0] = ' ';
    buf[1] = '<';
    len = FormatDecimal(value, &buf[2]);
    buf[len + 2] = '%';
    buf[len + 3] = '>';
    buf[len + 4] = '\0';
}

void PauseMenu_VolumeDown(struct pause_menu *self)
{
    s32 count;

    switch (self->rows[self->cursor].type) {
    case PAUSE_ROW_TYPE_MUSIC:
        count = self->musicVolume;
        if (count != 0) {
            count--;
            self->musicVolume = count;
            FormatPercent(self->musicVolumeText, count * 5);
            Audio_SetMusicVolume(((self->musicVolume << 8) + 1) / 20);
        }
        break;
    case PAUSE_ROW_TYPE_SOUND:
        count = self->soundVolume;
        if (count != 0) {
            count--;
            self->soundVolume = count;
            FormatPercent(self->soundVolumeText, count * 5);
            Audio_SetSfxVolume(((self->soundVolume << 8) + 1) / 20);
            Audio_PlaySfx(SFX_HUD_COLLECT, 0x100);
        }
        break;
    }
}

void PauseMenu_VolumeUp(struct pause_menu *self)
{
    s32 count;

    switch (self->rows[self->cursor].type) {
    case PAUSE_ROW_TYPE_MUSIC:
        count = self->musicVolume;
        if (count <= 0x13) {
            count++;
            self->musicVolume = count;
            FormatPercent(self->musicVolumeText, count * 5);
            Audio_SetMusicVolume(((self->musicVolume << 8) + 1) / 20);
        }
        break;
    case PAUSE_ROW_TYPE_SOUND:
        count = self->soundVolume;
        if (count <= 0x13) {
            count++;
            self->soundVolume = count;
            FormatPercent(self->soundVolumeText, count * 5);
            Audio_SetSfxVolume(((self->soundVolume << 8) + 1) / 20);
            Audio_PlaySfx(SFX_HUD_COLLECT, 0x100);
        }
        break;
    }
}

void PauseMenu_CursorDown(struct pause_menu *self)
{
    self->cursor = self->cursor + 1;
    if (self->cursor >= self->rowCount)
        self->cursor = 0;
}

s32 PauseMenu_CursorUp(struct pause_menu *self)
{
    s32 v = self->cursor;
    if (v == 0) {
        v = self->rowCount;
    }
    v -= 1;
    self->cursor = v;
    return v;
}

s32 FormatDecimal(s32 value, u8 *dest)
{
    s32 val = value;
    u8 buf[0xC];
    s32 count;
    s32 i;

    count = 0;
    do {
        buf[count] = (u8)(val % 10) + '0';
        val /= 10;
        count++;
    } while (val != 0);

    i = 0;
    do {
        count--;
        dest[count] = buf[i];
        i++;
    } while (count != 0);
    dest[i] = '\0';

    return i;
}

void PauseMenu_FormatVolume(s32 volume, u8 *out)
{
    s32 value = volume * 5;
    s32 count;

    out[0] = ' ';
    out[1] = '<';
    count = FormatDecimal(value, out + 2);
    out[count + 2] = '%';
    out[count + 3] = '>';
    out[count + 4] = '\0';
}
