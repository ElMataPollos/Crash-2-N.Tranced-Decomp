#include "core.h"
#include "engine/sys/memory.h"
#include "game/ui/hud.h"
#include "game/level/level_state.h"

/* Animación Deslizante de Contadores del HUD (`hud_slide.c`)
 * Controla la entrada desde el borde superior, retención (120 frames) y salida de los contadores
 * de Vidas, Wumpa y Cajas.
 */

extern struct level_state *gLevelState;

void Hud_StepSlide(struct hud *self, s32 *state, s32 *timer, s32 threshold)
{
    (void)self;
    switch (*state) {
    case HUD_SLIDE_STATE_IN:
        *timer += 1;
        if (*timer > 0x13) {
            *state = HUD_SLIDE_STATE_HELD;
            *timer = threshold;
        }
        break;
    case HUD_SLIDE_STATE_HIDDEN:
        break;
    case HUD_SLIDE_STATE_OUT:
        *timer -= 1;
        if (*timer == 0) {
            *state = 0;
        }
        break;
    case HUD_SLIDE_STATE_HELD:
        *timer -= 1;
        if (*timer == 0) {
            *state = HUD_SLIDE_STATE_OUT;
            *timer = 0x14;
        }
        break;
    }
}

void Hud_UpdateSlides(struct hud *self)
{
    if (gLevelState->timeTrialState != TIME_TRIAL_NONE) {
        if (self->livesSlide == HUD_SLIDE_STATE_IN || self->livesSlide == HUD_SLIDE_STATE_HELD) {
            if (self->livesSlide == HUD_SLIDE_STATE_HELD)
                self->livesSlideTimer = 0x14;
            self->livesSlide = HUD_SLIDE_STATE_OUT;
        }
        if (self->wumpaSlide == HUD_SLIDE_STATE_IN || self->wumpaSlide == HUD_SLIDE_STATE_HELD) {
            if (self->wumpaSlide == HUD_SLIDE_STATE_HELD)
                self->wumpaSlideTimer = 0x14;
            self->wumpaSlide = HUD_SLIDE_STATE_OUT;
        }
    }

    Hud_StepSlide(self, &self->crateSlide, &self->crateSlideTimer, 0x78);
    Hud_StepSlide(self, &self->livesSlide, &self->livesSlideTimer, 0x78);
    Hud_StepSlide(self, &self->wumpaSlide, &self->wumpaSlideTimer, 0x78);
}

void Hud_ShowCrates(struct hud *self)
{
    if (gLevelState->timeTrialState == TIME_TRIAL_NONE) {
        if (self->crateSlide == HUD_SLIDE_STATE_HIDDEN || self->crateSlide == HUD_SLIDE_STATE_OUT)
            self->crateSlide = HUD_SLIDE_STATE_IN;
        else if (self->crateSlide == HUD_SLIDE_STATE_HELD)
            self->crateSlideTimer = 0x78;
    }
}

void Hud_ShowLives(struct hud *self)
{
    if (gLevelState->timeTrialState == TIME_TRIAL_NONE) {
        if (self->livesSlide == HUD_SLIDE_STATE_HIDDEN || self->livesSlide == HUD_SLIDE_STATE_OUT)
            self->livesSlide = HUD_SLIDE_STATE_IN;
        else if (self->livesSlide == HUD_SLIDE_STATE_HELD)
            self->livesSlideTimer = 0x78;
    }
}

void Hud_ShowWumpa(struct hud *self)
{
    if (gLevelState->timeTrialState == TIME_TRIAL_NONE) {
        if (self->wumpaSlide == HUD_SLIDE_STATE_HIDDEN || self->wumpaSlide == HUD_SLIDE_STATE_OUT)
            self->wumpaSlide = HUD_SLIDE_STATE_IN;
        else if (self->wumpaSlide == HUD_SLIDE_STATE_HELD)
            self->wumpaSlideTimer = 0x78;
    }
}

void Hud_ShowCounters(struct hud *self)
{
    Hud_ShowCrates(self);
    Hud_ShowLives(self);
    Hud_ShowWumpa(self);
}

void Hud_SetCrateTotal(struct hud *self, s32 val)
{
    self->crateTotal = val;
}

void Hud_IncCrateTotal(struct hud *self)
{
    self->crateTotal += 1;
}

void Hud_Destroy(struct hud *self)
{
    if (self->parts != NULL) {
        mem_free(self->parts);
        self->parts = NULL;
    }
}
