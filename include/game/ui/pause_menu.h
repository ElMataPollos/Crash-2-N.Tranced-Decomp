#ifndef GUARD_GAME_UI_PAUSE_MENU_H
#define GUARD_GAME_UI_PAUSE_MENU_H

#include "core.h"
#include "constants/levels.h"
#include "constants/themes.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "game/entities/entity.h"
#include "game/level/game_progress.h"

struct pause_row {
    s32 labelId;
    s32 type;
};

#define PAUSE_ROW_TYPE_RESUME  0
#define PAUSE_ROW_TYPE_RESTART 1
#define PAUSE_ROW_TYPE_QUIT    2
#define PAUSE_ROW_TYPE_UNK3    3
#define PAUSE_ROW_TYPE_MUSIC   4
#define PAUSE_ROW_TYPE_SOUND   5

struct pause_menu {
    struct bg_setup bg;                      // 0x00 - BG0 (0x10 bytes)
    struct game_progress *progress;          // 0x10
    const struct pause_row *rows;            // 0x14 - gPauseMenuRows
    s32 cursor;                              // 0x18 - selected row
    s32 rowCount;                            // 0x1C - 4, or 5 in a time trial
    s32 rowSpacing;                          // 0x20 - 16
    s32 page;                                // 0x24 - info page shown (0-4)
    s32 pageTimer;                           // 0x28 - frames to next page
    u8 crystalCount[3];                      // 0x2C
    u8 clearGemCount[3];                     // 0x2F
    u8 gemCount[3];                          // 0x32
    u8 relicCount[3];                        // 0x35
    u8 sapphireCount[3];                     // 0x38
    u8 goldCount[3];                         // 0x3B
    u8 platinumCount[3];                     // 0x3E
    u8 percentText[5];                       // 0x41
    u8 crystalTotal[3];                      // 0x46
    u8 gemTotal[3];                          // 0x49
    u8 relicTotal[3];                        // 0x4C
    u8 soundVolumeText[8];                   // 0x4F
    u8 musicVolumeText[9];                   // 0x57
    s32 musicVolume;                         // 0x60
    s32 soundVolume;                         // 0x64
    s32 flashTimer;                          // 0x68
    u8 trialEarned;                          // 0x6C
    u8 pad_6D[3];                            // 0x6D
    const u8 *levelName;                     // 0x70
    const u8 *levelLabel;                    // 0x74
    u8 levelNumber[4];                       // 0x78
    u8 timeText[0xC];                        // 0x7C
    struct sprite_obj *crystalIcon;          // 0x88
    struct sprite_obj *powerIcons[4];        // 0x8C
    struct sprite_obj *gemIcons[5];          // 0x9C
    struct sprite_obj *relicIcons[3];        // 0xB0
    struct sprite_obj *trialIcon;            // 0xBC
    struct sprite_obj *blinkEyes;            // 0xC0
    s32 blinkTimer;                          // 0xC4
    union blend blend;                       // 0xC8 - REG_BLDCNT
    struct bldy bldy;                        // 0xCC - REG_BLDY
    union dispcnt dispcnt;                   // 0xD0 - REG_DISPCNT
};

COMPILE_TIME_ASSERT(pause_menu_h, sizeof(struct pause_menu) == 0xD4);

extern const s32 gPauseMenuPageTitles[5];
extern const struct vec2 gPauseCrystalIconPos;
extern const struct vec2 gPausePowerIconPos[4];
extern const s32 gPausePowerIconFrames[4];
extern const struct vec2 gPauseGemIconPos[5];
extern const s32 gPauseGemIconFrames[5];
extern const struct vec2 gPauseRelicIconPos[3];
extern const s32 gPauseRelicIconFrames[3];
extern const struct vec2 gPauseTimeTrialIconPos;
extern const struct pause_row gPauseMenuRows[5];
extern const u16 gPauseMenuPalette[16];
extern const struct bg_package gPauseMenuBg;

/* Prototipos */
void PauseMenu_Init(struct pause_menu *self);
void PauseMenu_Destroy(struct pause_menu *self);
s32 PauseMenu_Run(void);
s32 RunPauseMenu(void);
void PauseMenu_InitInfo(struct pause_menu *self);
s32 PauseMenu_Loop(struct pause_menu *self);
void PauseMenu_InitCrystalsPage(struct pause_menu *self);
void PauseMenu_InitPowersPage(struct pause_menu *self);
void PauseMenu_InitGemsPage(struct pause_menu *self);
void PauseMenu_InitRelicsPage(struct pause_menu *self);
void PauseMenu_InitTimeTrialPage(struct pause_menu *self);
void PauseMenu_DrawPowersPage(struct pause_menu *self);
void PauseMenu_DrawGemsPage(struct pause_menu *self);
void PauseMenu_DrawRelicsPage(struct pause_menu *self);
void PauseMenu_DrawFraction(const u8 *count, const u8 *total);
void PauseMenu_VolumeDown(struct pause_menu *self);
void PauseMenu_VolumeUp(struct pause_menu *self);
void PauseMenu_CursorDown(struct pause_menu *self);
s32 PauseMenu_CursorUp(struct pause_menu *self);
void PauseMenu_FormatVolume(s32 volume, u8 *out);
void PauseMenu_DrawTimeTrialPage(struct pause_menu *self);
void PauseMenu_DrawCrystalsPage(struct pause_menu *self);
void PauseMenu_DrawPageTitle(struct pause_menu *self);
void PauseMenu_CommitFrame(struct pause_menu *self);
void PauseMenu_Animate(struct pause_menu *self);
void PauseMenu_Draw(struct pause_menu *self);
void PauseMenu_DrawRows(struct pause_menu *self);

s32 FormatDecimal(s32 value, u8 *dest);

#endif /* GUARD_GAME_UI_PAUSE_MENU_H */
