#ifndef GUARD_GAME_UI_HUD_H
#define GUARD_GAME_UI_HUD_H

#include "core.h"
#include "game/entities/entity.h"

#define HUD_SLIDE_STATE_HIDDEN 0
#define HUD_SLIDE_STATE_IN     1
#define HUD_SLIDE_STATE_HELD   2
#define HUD_SLIDE_STATE_OUT    3

struct hud {
    s32 livesSlide;
    s32 livesSlideTimer;
    s32 wumpaSlide;
    s32 wumpaSlideTimer;
    s32 crateSlide;
    s32 crateSlideTimer;
    u8 iconFlag;
    u8 pad_19[3];
    s32 lives;
    s32 wumpa;
    s32 crateCount;
    s32 crateTotal;
    s32 shownMinutes;
    s32 shownSeconds;
    s32 shownTenths;
    s32 playerHpPercent;
    s32 airshipHpPercent;
    s32 shownLives;
    s32 shownWumpa;
    s32 shownCrateCount;
    s32 shownCrateTotal;
    s32 unknown_50[3];
    s32 shownPlayerHpPercent;
    s32 shownAirshipHpPercent;
    struct sprite_obj *parts;
};

void Hud_Init(struct hud *self);
void Hud_Destroy(struct hud *self);
void Hud_ConfigureParts(struct hud *self, u8 iconFlag);
void Hud_Update(struct hud *self);
void Hud_UpdateBoss(struct hud *self);
void Hud_UpdateClock(struct hud *self);
void Hud_UpdateLives(struct hud *self);
void Hud_UpdateCrates(struct hud *self);
void Hud_UpdateWumpa(struct hud *self);
void Hud_UpdatePercentCounters(struct hud *self);
void Hud_UpdateSlides(struct hud *self);
void Hud_ShowCrates(struct hud *self);
void Hud_ShowLives(struct hud *self);
void Hud_ShowWumpa(struct hud *self);
void Hud_ShowCounters(struct hud *self);
void Hud_StepSlide(struct hud *self, s32 *state, s32 *timer, s32 threshold);
void Hud_SetCrateTotal(struct hud *self, s32 val);
void Hud_IncCrateTotal(struct hud *self);

#endif /* GUARD_GAME_UI_HUD_H */
