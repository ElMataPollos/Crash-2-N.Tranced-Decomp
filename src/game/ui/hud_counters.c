#include "core.h"
#include "game/ui/hud.h"
#include "game/level/level_state.h"

/* Widgets de Contadores Numéricos del HUD (`UpdateBoss`, `UpdateClock`, `UpdateLives`, `UpdateCrates`, `UpdateWumpa`)
 * Actualiza los frames de dígitos en base 10 únicamente cuando el valor cambia respecto a `shown*`
 * y dibuja los sprites correspondientes con el desplazamiento vertical `gHudSlideOffset`.
 */

extern s16 gHudSlideOffset;
extern struct level_state *gLevelState;
extern const struct vec2 gHudPartPositions[35];
extern void HudPart_Draw(struct sprite_obj *self, s32 dx, s32 dy);

static void ClampPartFrame(struct sprite_obj *part, s32 frame)
{
    s32 count = part->bank->anims[part->tag].frameCount;
    if (frame >= count)
        frame = count - 1;
    part->frame = (s8)frame;
}

void Hud_UpdateBoss(struct hud *self)
{
    gHudSlideOffset = 0;
    self->parts[22].base.x = INT_TO_Q8(gHudPartPositions[22].x);
    self->parts[22].base.y = INT_TO_Q8(gHudPartPositions[22].y);
    ClampPartFrame(&self->parts[22], 0);
    HudPart_Draw(&self->parts[22], 0, 0);
}

void Hud_UpdateClock(struct hud *self)
{
    s32 ticks = gLevelState->timeTrialTicks;
    s32 totalSec = ticks / 60;
    s32 minutes = totalSec / 60;
    s32 seconds = totalSec % 60;
    s32 tenths = (ticks % 60) / 6;

    gHudSlideOffset = 0;
    if (self->shownMinutes != minutes) {
        self->shownMinutes = minutes;
        ClampPartFrame(&self->parts[14], minutes / 10);
        ClampPartFrame(&self->parts[15], minutes % 10);
    }
    if (self->shownSeconds != seconds) {
        self->shownSeconds = seconds;
        ClampPartFrame(&self->parts[17], seconds / 10);
        ClampPartFrame(&self->parts[18], seconds % 10);
    }
    if (self->shownTenths != tenths) {
        self->shownTenths = tenths;
        ClampPartFrame(&self->parts[20], tenths);
        ClampPartFrame(&self->parts[21], 0);
    }

    HudPart_Draw(&self->parts[14], 0, 0);
    HudPart_Draw(&self->parts[15], 0, 0);
    HudPart_Draw(&self->parts[17], 0, 0);
    HudPart_Draw(&self->parts[18], 0, 0);
    HudPart_Draw(&self->parts[20], 0, 0);
    HudPart_Draw(&self->parts[21], 0, 0);
    HudPart_Draw(&self->parts[16], 0, 0);
    HudPart_Draw(&self->parts[19], 0, 0);
}

void Hud_UpdateLives(struct hud *self)
{
    s32 v;

    if (self->livesSlide == HUD_SLIDE_STATE_HIDDEN)
        return;

    self->lives = (gLevelState->lives > 0) ? gLevelState->lives : 0;
    if (self->livesSlide == HUD_SLIDE_STATE_IN || self->livesSlide == HUD_SLIDE_STATE_OUT)
        gHudSlideOffset = (s16)(self->livesSlideTimer * 2 - 40);
    else
        gHudSlideOffset = 0;

    v = self->lives;
    if (v != self->shownLives) {
        if (v > 9) {
            ClampPartFrame(&self->parts[0], v / 10);
            ClampPartFrame(&self->parts[1], v % 10);
        } else {
            ClampPartFrame(&self->parts[0], v);
            ClampPartFrame(&self->parts[1], -1);
        }
    }

    HudPart_Draw(&self->parts[2], 0, 0);
    HudPart_Draw(&self->parts[0], 0, 0);
    HudPart_Draw(&self->parts[1], 0, 0);
    self->shownLives = v;
}

void Hud_UpdateCrates(struct hud *self)
{
    s32 v, digits, off;

    if (self->crateSlide == HUD_SLIDE_STATE_HIDDEN)
        return;

    self->crateCount = LevelState_GetCratesBroken(gLevelState);
    if (self->crateSlide == HUD_SLIDE_STATE_IN || self->crateSlide == HUD_SLIDE_STATE_OUT)
        gHudSlideOffset = (s16)(self->crateSlideTimer * 2 - 40);
    else
        gHudSlideOffset = 0;

    v = self->crateCount;
    if (v != self->shownCrateCount) {
        if (v > 99) {
            ClampPartFrame(&self->parts[3], v / 100);
            ClampPartFrame(&self->parts[4], (v / 10) % 10);
            ClampPartFrame(&self->parts[5], v % 10);
        } else if (v > 9) {
            ClampPartFrame(&self->parts[3], v / 10);
            ClampPartFrame(&self->parts[4], v % 10);
            ClampPartFrame(&self->parts[5], -1);
        } else {
            ClampPartFrame(&self->parts[3], v);
            ClampPartFrame(&self->parts[4], -1);
            ClampPartFrame(&self->parts[5], -1);
        }
    }

    HudPart_Draw(&self->parts[3], 0, 0);
    HudPart_Draw(&self->parts[4], 0, 0);
    HudPart_Draw(&self->parts[5], 0, 0);

    digits = (v > 99) ? 2 : ((v > 9) ? 1 : 0);
    off = digits * 15;

    v = self->crateTotal;
    if (v != self->shownCrateTotal) {
        if (v > 99) {
            ClampPartFrame(&self->parts[6], v / 100);
            ClampPartFrame(&self->parts[7], (v / 10) % 10);
            ClampPartFrame(&self->parts[8], v % 10);
        } else if (v > 9) {
            ClampPartFrame(&self->parts[6], v / 10);
            ClampPartFrame(&self->parts[7], v % 10);
            ClampPartFrame(&self->parts[8], -1);
        } else {
            ClampPartFrame(&self->parts[6], v);
            ClampPartFrame(&self->parts[7], -1);
            ClampPartFrame(&self->parts[8], -1);
        }
    }

    HudPart_Draw(&self->parts[6], off, 0);
    HudPart_Draw(&self->parts[7], off, 0);
    HudPart_Draw(&self->parts[8], off, 0);
    self->parts[10].base.x = INT_TO_Q8(gHudPartPositions[10].x + off);
    self->parts[10].base.y = INT_TO_Q8(gHudPartPositions[10].y);
    ClampPartFrame(&self->parts[10], 0);
    HudPart_Draw(&self->parts[10], 0, 0);
    HudPart_Draw(&self->parts[9], 0, 0);

    self->shownCrateTotal = self->crateTotal;
    self->shownCrateCount = self->crateCount;
}

void Hud_UpdateWumpa(struct hud *self)
{
    s32 v;

    if (self->wumpaSlide == HUD_SLIDE_STATE_HIDDEN)
        return;

    if (self->wumpaSlide == HUD_SLIDE_STATE_IN || self->wumpaSlide == HUD_SLIDE_STATE_OUT)
        gHudSlideOffset = (s16)(self->wumpaSlideTimer * 2 - 40);
    else
        gHudSlideOffset = 0;

    self->wumpa = gLevelState->wumpaCount;
    Sprite_AdvanceAnim(&self->parts[13]);
    HudPart_Draw(&self->parts[13], 0, 0);

    v = self->wumpa;
    if (v != self->shownWumpa) {
        if (v > 9) {
            ClampPartFrame(&self->parts[11], v / 10);
            ClampPartFrame(&self->parts[12], v % 10);
        } else {
            ClampPartFrame(&self->parts[11], v);
            ClampPartFrame(&self->parts[12], -1);
        }
    }

    HudPart_Draw(&self->parts[11], 0, 0);
    HudPart_Draw(&self->parts[12], 0, 0);
    self->shownWumpa = v;
}

void Hud_UpdatePercentCounters(struct hud *self)
{
    s32 v = self->playerHpPercent;

    gHudSlideOffset = 0;
    HudPart_Draw(&self->parts[24], 0, 0);

    if (v != self->shownPlayerHpPercent) {
        if (v == 100) {
            ClampPartFrame(&self->parts[25], 1);
            ClampPartFrame(&self->parts[26], 0);
            ClampPartFrame(&self->parts[27], 0);
            ClampPartFrame(&self->parts[28], 10);
        } else if (v > 9) {
            ClampPartFrame(&self->parts[25], v / 10);
            ClampPartFrame(&self->parts[26], v % 10);
            ClampPartFrame(&self->parts[27], 10);
            ClampPartFrame(&self->parts[28], -1);
        } else {
            ClampPartFrame(&self->parts[25], v);
            ClampPartFrame(&self->parts[26], 10);
            ClampPartFrame(&self->parts[27], -1);
            ClampPartFrame(&self->parts[28], -1);
        }
    }
    HudPart_Draw(&self->parts[25], 0, 0);
    HudPart_Draw(&self->parts[26], 0, 0);
    HudPart_Draw(&self->parts[27], 0, 0);
    HudPart_Draw(&self->parts[28], 0, 0);
    self->shownPlayerHpPercent = v;
}
