#include "core.h"
#include "engine/sys/system.h"
#include "engine/sys/irq.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/fade.h"

/* Subsistema de Fundido a Negro y Comprobación de Estado (Gfx Fade)
 * Implementa PaletteFade_FadeToBlack y BrightnessFade_IsActive.
 */

extern struct brightness_fade gBrightnessFade;
extern u16 gPaletteBackup[512];
extern u16 gPaletteFadeBuffer[512];

/* Realiza un fundido progresivo de la paleta completa hacia negro por DMA,
 * esperando un VBlank entre pasos, y configurando finalmente los registros de hardware.
 */
void PaletteFade_FadeToBlack(void)
{
    s32 factor;

    DmaCopy16(3, (const void *)PLTT, gPaletteBackup, PLTT_SIZE);
    for (factor = 0; factor <= 0x10; factor += 2) {
        PaletteFade_Darken(factor);
        FrameLimiter_WaitForVBlank();
        DmaCopy16(3, gPaletteFadeBuffer, (void *)PLTT, PLTT_SIZE);
    }
    REG_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0x10;
    DmaCopy16(3, gPaletteBackup, (void *)PLTT, PLTT_SIZE);
}

/* Devuelve 1 si hay un fundido de brillo activo en curso, o 0 si está en reposo */
u8 BrightnessFade_IsActive(void)
{
    return gBrightnessFade.period != -1;
}
