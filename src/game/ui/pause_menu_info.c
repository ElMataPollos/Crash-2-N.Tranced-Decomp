#include "core.h"
#include "constants/levels.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/level/game_progress.h"
#include "game/level/level_state.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Inicialización de información del Menú de Pausa (PauseMenu)
 * Referencia: ref/crashxs/src/game/ui/pause_menu_info.cpp
 */

extern u32 Audio_GetMusicVolume(void);
extern u32 Audio_GetSfxVolume(void);

struct level_info {
    u32 nameText;
    u16 times[3];
    u16 theme;
    u8 pad[8];
};

extern const struct level_info gLevelTable[];

void PauseMenu_InitInfo(struct pause_menu *self)
{
    s32 levelIdx = gLevelState->levelId;
    u32 labelId = *(u32 *)((u8 *)gLevelTable + levelIdx * sizeof(struct level_info));

    self->levelName = GetUiText(labelId);

    if (levelIdx <= LEVEL_LAST_NUMBERED) {
        self->levelLabel = GetUiText(0);
        self->levelNumber[0] = ' ';
        FormatDecimal(levelIdx + 1, &self->levelNumber[1]);
    } else {
        self->levelLabel = NULL;
    }

    s32 count = FormatDecimal(GetCompletionPercent(self->progress), self->percentText);
    self->percentText[count] = '%';
    self->percentText[count + 1] = '\0';

    self->musicVolume = (Audio_GetMusicVolume() + 0x0C) * 20 / 256;
    self->soundVolume = (Audio_GetSfxVolume() + 0x0C) * 20 / 256;

    PauseMenu_FormatVolume(self->musicVolume, self->musicVolumeText);
    PauseMenu_FormatVolume(self->soundVolume, self->soundVolumeText);

    PauseMenu_InitCrystalsPage(self);
    PauseMenu_InitPowersPage(self);
    PauseMenu_InitGemsPage(self);
    PauseMenu_InitRelicsPage(self);
    PauseMenu_InitTimeTrialPage(self);
}
