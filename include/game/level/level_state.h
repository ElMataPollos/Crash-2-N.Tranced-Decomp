#ifndef GUARD_GAME_LEVEL_LEVEL_STATE_H
#define GUARD_GAME_LEVEL_LEVEL_STATE_H

#include "core.h"

#define BITMAP_WORD_COUNT 32

struct entity_bitmap {
    s32 words[BITMAP_WORD_COUNT];
};

struct level_entity_flags {
    struct entity_bitmap bits0;
    struct entity_bitmap bits0Copy;
    struct entity_bitmap bits1;
    struct entity_bitmap bits1Copy;
    s32 state;
    u8 dirty;
    u8 pad_405[3];
};

enum {
    TIME_TRIAL_NONE         = 0,
    TIME_TRIAL_WAIT_START   = 1,
    TIME_TRIAL_ACTIVE       = 2,
    TIME_TRIAL_POST_GOAL    = 3,
    TIME_TRIAL_RELIC_EARNED = 4,
    TIME_TRIAL_FINISHED     = 5
};

enum {
    RELIC_NONE     = 0,
    RELIC_SAPPHIRE = 1,
    RELIC_GOLD     = 2,
    RELIC_PLATINUM = 3
};

struct level_progress {
    u8 levelId;
    u8 roomIndex;
    u8 spawnIndex;
    u8 pad_03;
    u32 crystalsMask;
    u32 clearGemsMask;
    u32 coloredGemsMask;
    u32 sapphireRelicsMask;
    u32 goldRelicsMask;
    u32 platinumRelicsMask;
    u32 bestTimes[25];
};

struct level_state {
    u8 state;
    u8 prevState;
    u8 pauseMenuOption;
    u8 pauseAction;
    u8 levelId;
    u8 roomIndex;
    u8 spawnIndex;
    u8 checkpointRoom;
    u8 checkpointSpawn;
    u8 checkpointSaved;
    u8 pad_0A[2];
    s32 checkpointPos[2];
    u16 wumpaCount;
    u16 checkpointWumpaCount;
    s8 lives;
    u8 maskHits;
    u8 checkpointMaskHits;
    u8 pad_1B;
    u16 cratesBroken;
    u16 checkpointCratesBroken;
    u16 bonusCratesBroken;
    u16 totalCrates;
    u16 bonusTotalCrates;
    u8 crystalCollected;
    u8 checkpointCrystalCollected;
    u8 clearGemCollected;
    u8 coloredGemCollected;
    u8 checkpointColoredGemCollected;
    u8 bonusCompleted;
    u8 bonusDeath;
    u8 timeTrialState;
    u8 relicEarned;
    u8 isNewBestTime;
    u8 pad_32[2];
    s32 timeTrialTicks;
    s32 timeFreezeTicks;
    s32 postGoalTimer;
    struct level_entity_flags *entityFlags;
    void *hud;
    void *pauseMenu;
    struct level_progress progress;
    void *boss;
    s32 crateGemX;
    s32 crateGemY;
};

void LevelState_SetLevelBoss(struct level_state *self, void *boss);
void LevelState_SetCrateGemPos(struct level_state *self, const s32 *pos);


/* entity_bitmap.c & entity_flags.c */
void Bitmap_ClearAll(struct entity_bitmap *self);
void Bitmap_CopyFrom(struct entity_bitmap *self, const struct entity_bitmap *other);
s32 Bitmap_Test(const struct entity_bitmap *self, s32 bit);
void Bitmap_Set(struct entity_bitmap *self, s32 bit);

void LevelEntityFlags_SetFlag1(struct level_entity_flags *self, s32 bit);
s32 LevelEntityFlags_TestFlag1(const struct level_entity_flags *self, s32 bit);
void LevelEntityFlags_SetFlag0(struct level_entity_flags *self, s32 bit);
s32 LevelEntityFlags_TestFlag0(const struct level_entity_flags *self, s32 bit);
void LevelEntityFlags_Restore(struct level_entity_flags *self);
void LevelEntityFlags_Save(struct level_entity_flags *self);
void LevelEntityFlags_Reset(struct level_entity_flags *self);
void LevelEntityFlags_Destroy(struct level_entity_flags *self);
void LevelEntityFlags_Init(struct level_entity_flags *self);

/* level_query.c */
s32 CountLevelCrates(u8 levelId);
s32 LevelHasEntityType(u8 levelId, u8 type);
s32 IsInGemPathRoom(void);
s32 IsInBonusRoom(void);
s32 LevelHasClearGem(u8 levelId);
s32 LevelHasColoredGem(u8 levelId);
s32 LevelHasGemPath(u8 levelId);
s32 GetLevelRequiredColoredGem(u8 levelId);
s32 GetLevelColoredGemIndex(u8 levelId);
s32 CountRoomCrates(u8 levelId, u8 roomIndex);

/* room_select.c, room.c, play_room.c, bonus_round.c, game_frame.c */
void PlayRoomMusic(u8 levelId, u8 roomIndex);
void NextRoom(u8 roomIndex, u8 spawnIndex);
void EnterGemPathRoom(u8 roomIndex, u8 spawnIndex);
void EnterBonusRoom(u8 roomIndex, u8 spawnIndex);
void SelectRoom(u8 levelId, u8 roomIndex, u8 spawnIndex);

void ClearRoomExit(void);
void RequestRoomExit(void);
u8 IsRoomExitRequested(void);
void ResumeRoomAfterPause(void);
void ResetObjBuffers(void);

void PlayRoom(void);
void RunRoom(void);
void UpdateRoomFrame(void);
void SetupRoomBlend(u8 roomIndex);

void EndBonusRound(u8 completed);
void SetCheckpointAtPlayer(u16 entityIndex);
void UpdateGameFrame(void);

#endif /* GUARD_GAME_LEVEL_LEVEL_STATE_H */
