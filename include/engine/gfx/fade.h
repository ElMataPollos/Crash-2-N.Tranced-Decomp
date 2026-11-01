#ifndef __ENGINE_GFX_FADE_H__
#define __ENGINE_GFX_FADE_H__

#include "core.h"
#include "engine/gfx/gfx.h"

/* Subsistema de Fundidos y Transiciones de Pantalla (BrightnessFade & PaletteFade)
 * Modos de fundido de brillo por hardware (REG_BLDY) y fundido de paleta por software/DMA.
 */

extern struct brightness_fade gBrightnessFade;
extern s32 gBrightnessFadeStep;
extern s32 gBrightnessFadeTimer;

extern u16 gPaletteBackup[512];
extern u16 gPaletteFadeBuffer[512];

/* Fundido por Hardware (REG_BLDY / REG_BLDCNT) */
void BrightnessFade_Step(void);
void BrightnessFade_Start(u8 flags, s32 frameDelay, u8 sync);
u8 BrightnessFade_IsActive(void);

/* Fundido por Software / DMA (Paleta hacia negro) */
void PaletteFade_Darken(s32 factor);
void PaletteFade_FadeToBlack(void);

#endif /* __ENGINE_GFX_FADE_H__ */
