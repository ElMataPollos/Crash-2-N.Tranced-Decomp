#include "core.h"
#include "game/ui/hud.h"
#include "game/level/level_state.h"

/* Despachador por Fotograma del HUD (`Hud_Update`)
 * Coordina el dibujado de vidas, reloj de contrarreloj, frutas Wumpa, contador de cajas,
 * icono de ronda de Bonus, salud de jefes y porcentajes de niveles Jetpack.
 */

extern s16 gHudSlideOffset;
extern struct level_state *gLevelState;
extern void HudPart_Draw(struct sprite_obj *self, s32 dx, s32 dy);

void Hud_Update(struct hud *self)
{
    gHudSlideOffset = 0;

    if (self->iconFlag) {
        Hud_UpdatePercentCounters(self);
    }

    Hud_UpdateLives(self);

    if (IsInBonusRoom()) {
        gHudSlideOffset = 0;
        Sprite_AdvanceAnim(&self->parts[34]);
        HudPart_Draw(&self->parts[34], 0, 0);
    }

    if (gLevelState->timeTrialState != TIME_TRIAL_NONE &&
        self->livesSlide == HUD_SLIDE_STATE_HIDDEN &&
        self->wumpaSlide == HUD_SLIDE_STATE_HIDDEN) {
        Hud_UpdateClock(self);
    }

    Hud_UpdateCrates(self);
    Hud_UpdateWumpa(self);
}
