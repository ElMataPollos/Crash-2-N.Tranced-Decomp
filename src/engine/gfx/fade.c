#include "core.h"
#include "engine/sys/system.h"
#include "engine/sys/irq.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/fade.h"

/* Subsistema de Fundido de Pantalla (Gfx Fade)
 * Implementa BrightnessFade_Step, BrightnessFade_Start y PaletteFade_Darken.
 */

extern struct brightness_fade gBrightnessFade;
extern s32 gBrightnessFadeStep;
extern s32 gBrightnessFadeTimer;
extern u16 gPaletteBackup[512];
extern u16 gPaletteFadeBuffer[512];

/* Da un paso en la animación del fundido por hardware (llamado periódicamente desde VBlank) */
void BrightnessFade_Step(void)
{
    if (++gBrightnessFadeTimer == gBrightnessFade.period) {
        gBrightnessFadeTimer = 0;
        if (gBrightnessFade.flags & FADE_FLAG_IN) {
            REG_BLDY = 16 - gBrightnessFadeStep;
        } else {
            REG_BLDY = gBrightnessFadeStep;
        }
        if (++gBrightnessFadeStep == 0x11) {
            gBrightnessFadeStep = 0;
            gBrightnessFadeTimer = 0;
            REG_IME = 0;
            gBrightnessFade.period = -1;
            Irq_RemoveVBlankCallback(gBrightnessFade.callbackId);
            REG_IME = 1;
        }
    }
}

/* Inicia un fundido por hardware de brillo:
 * - flags: FADE_FLAG_WHITE (hacia blanco) o 0 (hacia negro), FADE_FLAG_IN (aclarar) o 0 (oscurecer)
 * - frameDelay: número de frames entre cada uno de los 17 pasos
 * - sync: si es distinto de cero, registra el callback en VBlank de forma asíncrona; si es cero, es bloqueante
 */
void BrightnessFade_Start(u8 flags, s32 frameDelay, u8 sync)
{
    s32 notf = ~gBrightnessFade.period;
    s32 t = -notf;
    t |= notf;
    if (t < 0) {
        return;
    }

    if (frameDelay <= 0) {
        frameDelay = 1;
    }

    if (flags & FADE_FLAG_WHITE) {
        REG_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_LIGHTEN;
    } else {
        REG_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN;
    }

    if (sync != 0) {
        u8 dirBit = flags & FADE_FLAG_IN;
        if (dirBit != 0) {
            REG_BLDY = 0x10;
        } else {
            REG_BLDY = dirBit;
        }
        REG_IME = 0;
        gBrightnessFade.flags = flags;
        gBrightnessFade.period = frameDelay;
        gBrightnessFade.callbackId = Irq_AddVBlankCallback(BrightnessFade_Step);
        REG_IME = 1;
    } else {
        s32 i = 0;
        do {
            if ((flags & FADE_FLAG_IN) != 0) {
                REG_BLDY = 0x10 - i;
            } else {
                REG_BLDY = i;
            }
            if (frameDelay > 0) {
                s32 k = frameDelay;
                do {
                    FrameLimiter_WaitForVBlank();
                    k--;
                } while (k != 0);
            }
            i++;
        } while (i <= 0x10);
    }
}

/* Representación en campos de bits de un color BGR555 para oscurecer los canales RGB */
union darken_color {
    struct {
        u32 value:16;
    } raw;
    struct {
        u16 r:5;
        u16 g:5;
        u16 b:5;
    } rgb;
};

/* Oscurece los 512 colores BGR555 respaldados en gPaletteBackup según factor/16 hacia gPaletteFadeBuffer */
void PaletteFade_Darken(s32 factor)
{
    s32 i;

    for (i = 0; i <= 0x1FF; i++) {
        union darken_color color;

        color.raw.value = gPaletteBackup[i];
        color.rgb.r -= color.rgb.r * factor / 16;
        color.rgb.g -= color.rgb.g * factor / 16;
        color.rgb.b -= color.rgb.b * factor / 16;
        gPaletteFadeBuffer[i] = color.raw.value;
    }
}
