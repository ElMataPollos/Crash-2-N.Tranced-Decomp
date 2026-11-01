#include "core.h"
#include "constants/levels.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/memory.h"
#include "engine/util/util.h"
#include "game/entities/entity.h"
#include "game/level/game_progress.h"
#include "game/level/level_state.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Inicialización de las 5 páginas de información del Menú de Pausa
 * Referencia: ref/crashxs/src/game/ui/pause_menu_pages_init.cpp
 */

extern void UiSprite_Init(struct sprite_obj *self);
extern u8 UiSprite_GetAnimPaletteSlot(struct sprite_obj *self);

struct level_info {
    u32 nameText;
    u16 times[3];
    u16 theme;
    u8 pad[8];
};

extern const struct level_info gLevelTable[];

static inline void SetIconBank(struct sprite_obj *p, s32 index)
{
    p->bank = &gSpriteBankSet->table->banks[index];
}

void PauseMenu_InitCrystalsPage(struct pause_menu *self)
{
    self->crystalIcon = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    UiSprite_Init(self->crystalIcon);
    SetIconBank(self->crystalIcon, 37);
    SetEntityPixelPos(self->crystalIcon, gPauseCrystalIconPos.x, gPauseCrystalIconPos.y);
    self->crystalIcon->palette = UiSprite_GetAnimPaletteSlot(self->crystalIcon);
    FormatDecimal(CountCrystals(self->progress), self->crystalCount);
    FormatDecimal(CRYSTAL_TOTAL, self->crystalTotal);
}

void PauseMenu_InitPowersPage(struct pause_menu *self)
{
    s32 i;

    for (i = 0; i <= 3; i++) {
        struct sprite_obj *icon;

        self->powerIcons[i] = icon = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
        UiSprite_Init(icon);
        SetIconBank(icon, 38);
        Sprite_StartAnim(icon, gPausePowerIconFrames[i]);
        SetEntityPixelPos(icon, gPausePowerIconPos[i].x, gPausePowerIconPos[i].y);
        icon->palette = UiSprite_GetAnimPaletteSlot(icon);
    }
}

void PauseMenu_InitGemsPage(struct pause_menu *self)
{
    s32 i;
    s32 a, b;

    for (i = 0; i <= 4; i++) {
        struct sprite_obj *icon;

        self->gemIcons[i] = icon = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
        UiSprite_Init(icon);
        SetIconBank(icon, 32);
        Sprite_StartAnim(icon, gPauseGemIconFrames[i]);
        SetEntityPixelPos(icon, gPauseGemIconPos[i].x, gPauseGemIconPos[i].y);
        icon->palette = UiSprite_GetAnimPaletteSlot(icon);
        icon->affine = Q8(0.5);
    }

    a = CountClearGems(self->progress);
    b = CountGems(self->progress);
    FormatDecimal(a, self->clearGemCount);
    FormatDecimal(b, self->gemCount);
    FormatDecimal(GEM_TOTAL, self->gemTotal);
}

void PauseMenu_InitRelicsPage(struct pause_menu *self)
{
    s32 i;

    for (i = 0; i <= 2; i++) {
        struct sprite_obj *icon;

        self->relicIcons[i] = icon = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
        UiSprite_Init(icon);
        SetIconBank(icon, 33);
        Sprite_StartAnim(icon, gPauseRelicIconFrames[i]);
        SetEntityPixelPos(icon, gPauseRelicIconPos[i].x, gPauseRelicIconPos[i].y);
        icon->palette = UiSprite_GetAnimPaletteSlot(icon);
        icon->affine = Q8(0.5);
    }

    FormatDecimal(CountSapphireRelics(self->progress), self->sapphireCount);
    FormatDecimal(CountGoldRelics(self->progress), self->goldCount);
    FormatDecimal(CountPlatinumRelics(self->progress), self->platinumCount);
    FormatDecimal(CountRelics(self->progress), self->relicCount);
    FormatDecimal(RELIC_TOTAL, self->relicTotal);
}

void PauseMenu_InitTimeTrialPage(struct pause_menu *self)
{
    s32 levelIdx;
    u32 time;
    const struct level_info *entry;
    u8 earned;

    levelIdx = gLevelState->levelId;

    s32 off = levelIdx * 4 + offsetof(struct game_progress, levels);

    time = (u16)*(u32 *)((u8 *)self->progress + off) >> 3;
    FormatCentiseconds(time, self->timeText);
    entry = &gLevelTable[levelIdx];
    earned = 0;
    if (time != 0 && time <= entry->times[0])
        earned = 1;
    self->trialEarned = earned;

    self->trialIcon = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    UiSprite_Init(self->trialIcon);
    SetIconBank(self->trialIcon, 33);
    SetEntityPixelPos(self->trialIcon, gPauseTimeTrialIconPos.x, gPauseTimeTrialIconPos.y);

    if (time != 0) {
        if (time <= entry->times[0])
            Sprite_StartAnim(self->trialIcon, gPauseRelicIconFrames[2]);
        if (time <= entry->times[1])
            Sprite_StartAnim(self->trialIcon, gPauseRelicIconFrames[1]);
        if (time <= entry->times[2])
            Sprite_StartAnim(self->trialIcon, gPauseRelicIconFrames[0]);
        self->trialIcon->palette = UiSprite_GetAnimPaletteSlot(self->trialIcon);
    }
}
