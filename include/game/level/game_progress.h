#ifndef GUARD_GAME_LEVEL_GAME_PROGRESS_H
#define GUARD_GAME_LEVEL_GAME_PROGRESS_H

#include "core.h"
#include "constants/levels.h"
#include "constants/level_flags.h"
#include "constants/progress_flags.h"
#include "constants/mask_level.h"

struct level_save {
    u32 cleared:1; // LEVEL_FLAG_CRYSTAL
    u32 flag1:1;   // LEVEL_FLAG_CRATE_GEM
    u32 flag2:1;   // LEVEL_FLAG_GEM_PATH_GEM
    u32 time:13;   // best time, tenths of a second (0 = none)
};

struct level_save_h {
    u16 cleared:1;
    u16 flag1:1;
    u16 flag2:1;
    u16 time:13;
};

struct level_save_b {
    u8 cleared:1;
    u8 flag1:1;
    u8 flag2:1;
};

union level_record {
    struct level_save w;
    struct level_save_h h;
    struct level_save_b b;
    u16 low;
    u8 flags;
};

COMPILE_TIME_ASSERT(game_progress_h, sizeof(union level_record) == 4);

struct game_progress {
    u16 lives:7;     // 0x00: 0-99
    u16 maskLevel:2; // MASK_LEVEL_*
    u16 wumpa:7;     // 0-99
    u8 flags;        // 0x02: PROGRESS_FLAG_*
    u8 pad_03;       // 0x03
    union level_record levels[LEVEL_COUNT]; // 0x04: 25 * 4 bytes
#if PROGRESS_EXTRA_FLAG_BYTES > 0
    u8 extraFlags[PROGRESS_EXTRA_FLAG_BYTES];
#endif
};

COMPILE_TIME_ASSERT(game_progress_h, offsetof(struct game_progress, flags) == 0x02);
COMPILE_TIME_ASSERT(game_progress_h, offsetof(struct game_progress, levels) == 0x04);
COMPILE_TIME_ASSERT(game_progress_h, sizeof(struct game_progress) == 4 + 4 * LEVEL_COUNT + PROGRESS_EXTRA_FLAG_BYTES);

s32 GetProgressLives(const struct game_progress *self);
s32 CountPlatinumRelics(const struct game_progress *self);
s32 CountGoldRelics(const struct game_progress *self);
s32 CountSapphireRelics(const struct game_progress *self);
s32 CountRelics(const struct game_progress *self);
s32 CountGems(const struct game_progress *self);
s32 CountClearGems(const struct game_progress *self);
s32 CountCrystals(const struct game_progress *self);
s32 GetCompletionPercent(const struct game_progress *self);

struct level_state;
struct game_progress *PackSaveData(struct level_state *state);
struct game_progress *LevelState_PackSaveData(void);

#endif /* GUARD_GAME_LEVEL_GAME_PROGRESS_H */
