#include "core.h"
#include "engine/sys/memory.h"
#include "game/level/level_state.h"

/* Gestor Principal de Estado del Nivel, Progreso, Checkpoints y Modo Contrarreloj (`LevelState`)
 * Coordina contadores de Wumpa, vidas, cajas rotas, máscaras Aku Aku, cristales, gemas,
 * reliquias de tiempo, menú de pausa y restauración tras perder una vida.
 */

extern void *gPlayer;
extern const s32 gRelicTargetTimes[25][3];

extern void Hud_Init(void *hud);
extern void Hud_Destroy(void *hud);
extern void Hud_Update(void *hud);
extern void Hud_Draw(void *hud);
extern void Hud_FlyInSlide(void *hud, s32 index);
extern void Hud_ShowAll(void *hud);
extern void PlaySfx(u32 sfxId);

void LevelState_Init(struct level_state *self)
{
    s32 i;

    self->entityFlags = (struct level_entity_flags *)mem_alloc(sizeof(struct level_entity_flags), MEM_HEAP_EWRAM);
    LevelEntityFlags_Init(self->entityFlags);
    self->hud = mem_alloc(0x100, MEM_HEAP_EWRAM);
    Hud_Init(self->hud);
    self->pauseMenu = NULL;
    self->lives = 4;
    self->wumpaCount = 0;
    self->maskHits = 0;
    self->progress.crystalsMask = 0;
    self->progress.clearGemsMask = 0;
    self->progress.coloredGemsMask = 0;
    self->progress.sapphireRelicsMask = 0;
    self->progress.goldRelicsMask = 0;
    self->progress.platinumRelicsMask = 0;
    for (i = 0; i < 25; i++) {
        self->progress.bestTimes[i] = 0xFFFFFFFF;
    }
}

void LevelState_Destroy(struct level_state *self)
{
    if (self->hud != NULL) {
        Hud_Destroy(self->hud);
        mem_free(self->hud);
        self->hud = NULL;
    }
    if (self->entityFlags != NULL) {
        LevelEntityFlags_Destroy(self->entityFlags);
        mem_free(self->entityFlags);
        self->entityFlags = NULL;
    }
}

void LevelState_ResetForLevel(struct level_state *self, u8 levelId)
{
    self->levelId = levelId;
    self->roomIndex = 0;
    self->spawnIndex = 0;
    self->checkpointRoom = 0;
    self->checkpointSpawn = 0;
    self->checkpointSaved = 0;
    self->checkpointPos[0] = 0;
    self->checkpointPos[1] = 0;
    self->checkpointWumpaCount = self->wumpaCount;
    self->checkpointMaskHits = self->maskHits;
    self->cratesBroken = 0;
    self->checkpointCratesBroken = 0;
    self->bonusCratesBroken = 0;
    self->totalCrates = (u16)CountLevelCrates(levelId);
    self->bonusTotalCrates = 0;
    self->crystalCollected = 0;
    self->checkpointCrystalCollected = 0;
    self->clearGemCollected = 0;
    self->coloredGemCollected = 0;
    self->checkpointColoredGemCollected = 0;
    self->bonusCompleted = 0;
    self->bonusDeath = 0;
    self->timeTrialState = TIME_TRIAL_NONE;
    self->relicEarned = RELIC_NONE;
    self->isNewBestTime = 0;
    self->timeTrialTicks = 0;
    self->timeFreezeTicks = 0;
    self->postGoalTimer = 0;
    LevelEntityFlags_Reset(self->entityFlags);
}

void LevelState_SaveCheckpoint(struct level_state *self, s32 x, s32 y)
{
    self->checkpointSaved = 1;
    self->checkpointRoom = self->roomIndex;
    self->checkpointSpawn = self->spawnIndex;
    self->checkpointPos[0] = x;
    self->checkpointPos[1] = y;
    self->checkpointWumpaCount = self->wumpaCount;
    self->checkpointMaskHits = self->maskHits;
    self->checkpointCratesBroken = self->cratesBroken;
    self->checkpointCrystalCollected = self->crystalCollected;
    self->checkpointColoredGemCollected = self->coloredGemCollected;
    LevelEntityFlags_Save(self->entityFlags);
}

void LevelState_RestoreCheckpoint(struct level_state *self)
{
    if (self->checkpointSaved) {
        self->roomIndex = self->checkpointRoom;
        self->spawnIndex = self->checkpointSpawn;
        self->wumpaCount = self->checkpointWumpaCount;
        self->maskHits = self->checkpointMaskHits;
        self->cratesBroken = self->checkpointCratesBroken;
        self->crystalCollected = self->checkpointCrystalCollected;
        self->coloredGemCollected = self->checkpointColoredGemCollected;
        LevelEntityFlags_Restore(self->entityFlags);
    } else {
        self->roomIndex = 0;
        self->spawnIndex = 0;
        self->wumpaCount = self->checkpointWumpaCount;
        self->maskHits = 0;
        self->cratesBroken = 0;
        self->crystalCollected = 0;
        self->coloredGemCollected = 0;
        LevelEntityFlags_Reset(self->entityFlags);
    }
    self->bonusCratesBroken = 0;
    self->timeTrialState = (self->timeTrialState != TIME_TRIAL_NONE) ? TIME_TRIAL_WAIT_START : TIME_TRIAL_NONE;
    self->timeTrialTicks = 0;
    self->timeFreezeTicks = 0;
}

void LevelState_AddWumpa(struct level_state *self, s32 count)
{
    self->wumpaCount += (u16)count;
    if (self->wumpaCount >= 100) {
        self->wumpaCount -= 100;
        LevelState_AddLives(self, 1);
        PlaySfx(0x2B);
    }
    Hud_FlyInSlide(self->hud, 0);
}

void LevelState_AddLives(struct level_state *self, s32 count)
{
    s32 next = self->lives + count;
    if (next > 99)
        next = 99;
    self->lives = (s8)next;
    Hud_FlyInSlide(self->hud, 1);
}

s32 LevelState_LoseLife(struct level_state *self)
{
    if (IsInBonusRoom()) {
        self->bonusDeath = 1;
        return 1;
    }
    if (self->timeTrialState != TIME_TRIAL_NONE) {
        return 1;
    }
    if (self->lives > 0) {
        self->lives--;
        return 1;
    }
    return 0;
}

void LevelState_AddBrokenCrate(struct level_state *self)
{
    if (IsInBonusRoom()) {
        self->bonusCratesBroken++;
    } else {
        self->cratesBroken++;
    }
    Hud_FlyInSlide(self->hud, 2);
}

void LevelState_UpdateTimeTrial(struct level_state *self)
{
    if (self->timeTrialState != TIME_TRIAL_ACTIVE)
        return;

    if (self->timeFreezeTicks > 0) {
        self->timeFreezeTicks--;
    } else if (self->timeTrialTicks < 359999) {
        self->timeTrialTicks++;
    }
}

void LevelState_FreezeTimeTrial(struct level_state *self, s32 seconds)
{
    self->timeFreezeTicks += seconds * 60;
}

void LevelState_StartTimeTrial(struct level_state *self)
{
    self->timeTrialState = TIME_TRIAL_ACTIVE;
    self->timeTrialTicks = 0;
    self->timeFreezeTicks = 0;
}

void LevelState_FinishTimeTrial(struct level_state *self)
{
    u8 lvl = self->levelId;
    s32 centiseconds;

    if (self->timeTrialState != TIME_TRIAL_ACTIVE)
        return;

    self->timeTrialState = TIME_TRIAL_POST_GOAL;
    centiseconds = (self->timeTrialTicks * 100) / 60;

    if ((u32)centiseconds < self->progress.bestTimes[lvl]) {
        self->progress.bestTimes[lvl] = (u32)centiseconds;
        self->isNewBestTime = 1;
    }

    if (centiseconds <= gRelicTargetTimes[lvl][2]) {
        self->relicEarned = RELIC_PLATINUM;
        self->progress.platinumRelicsMask |= (1u << lvl);
        self->progress.goldRelicsMask |= (1u << lvl);
        self->progress.sapphireRelicsMask |= (1u << lvl);
    } else if (centiseconds <= gRelicTargetTimes[lvl][1]) {
        self->relicEarned = RELIC_GOLD;
        self->progress.goldRelicsMask |= (1u << lvl);
        self->progress.sapphireRelicsMask |= (1u << lvl);
    } else if (centiseconds <= gRelicTargetTimes[lvl][0]) {
        self->relicEarned = RELIC_SAPPHIRE;
        self->progress.sapphireRelicsMask |= (1u << lvl);
    } else {
        self->relicEarned = RELIC_NONE;
    }
}

void LevelState_CollectCrystal(struct level_state *self)
{
    self->crystalCollected = 1;
    self->progress.crystalsMask |= (1u << self->levelId);
}

void LevelState_CollectClearGem(struct level_state *self)
{
    self->clearGemCollected = 1;
    self->progress.clearGemsMask |= (1u << self->levelId);
}

void LevelState_CollectColoredGem(struct level_state *self, s32 gemIndex)
{
    self->coloredGemCollected = 1;
    self->progress.coloredGemsMask |= (1u << gemIndex);
}

s32 LevelState_HasCrystal(const struct level_state *self, u8 levelId)
{
    return (self->progress.crystalsMask & (1u << levelId)) != 0;
}

s32 LevelState_HasClearGem(const struct level_state *self, u8 levelId)
{
    return (self->progress.clearGemsMask & (1u << levelId)) != 0;
}

s32 LevelState_HasColoredGem(const struct level_state *self, s32 gemIndex)
{
    return (self->progress.coloredGemsMask & (1u << gemIndex)) != 0;
}

s32 LevelState_HasSapphireRelic(const struct level_state *self, u8 levelId)
{
    return (self->progress.sapphireRelicsMask & (1u << levelId)) != 0;
}

s32 LevelState_HasGoldRelic(const struct level_state *self, u8 levelId)
{
    return (self->progress.goldRelicsMask & (1u << levelId)) != 0;
}

s32 LevelState_HasPlatinumRelic(const struct level_state *self, u8 levelId)
{
    return (self->progress.platinumRelicsMask & (1u << levelId)) != 0;
}

u8 LevelState_GetState(const struct level_state *self) { return self->state; }
void LevelState_SetState(struct level_state *self, u8 state) { self->prevState = self->state; self->state = state; }
u8 LevelState_GetPrevState(const struct level_state *self) { return self->prevState; }
u8 LevelState_GetPauseMenuOption(const struct level_state *self) { return self->pauseMenuOption; }
void LevelState_SetPauseMenuOption(struct level_state *self, u8 opt) { self->pauseMenuOption = opt; }
u8 LevelState_GetPauseAction(const struct level_state *self) { return self->pauseAction; }
void LevelState_SetPauseAction(struct level_state *self, u8 act) { self->pauseAction = act; }
u8 LevelState_GetLevelId(const struct level_state *self) { return self->levelId; }
void LevelState_SetLevelId(struct level_state *self, u8 id) { self->levelId = id; }
u8 LevelState_GetRoomIndex(const struct level_state *self) { return self->roomIndex; }
void LevelState_SetRoomIndex(struct level_state *self, u8 idx) { self->roomIndex = idx; }
u8 LevelState_GetSpawnIndex(const struct level_state *self) { return self->spawnIndex; }
void LevelState_SetSpawnIndex(struct level_state *self, u8 idx) { self->spawnIndex = idx; }
u8 LevelState_IsCheckpointSaved(const struct level_state *self) { return self->checkpointSaved; }
s32 LevelState_GetCheckpointX(const struct level_state *self) { return self->checkpointPos[0]; }
s32 LevelState_GetCheckpointY(const struct level_state *self) { return self->checkpointPos[1]; }
u16 LevelState_GetWumpaCount(const struct level_state *self) { return self->wumpaCount; }
void LevelState_SetWumpaCount(struct level_state *self, u16 val) { self->wumpaCount = val; }
s8 LevelState_GetLives(const struct level_state *self) { return self->lives; }
void LevelState_SetLives(struct level_state *self, s8 val) { self->lives = val; }
u8 LevelState_GetMaskHits(const struct level_state *self) { return self->maskHits; }
void LevelState_SetMaskHits(struct level_state *self, u8 val) { self->maskHits = val; }
u16 LevelState_GetCratesBroken(const struct level_state *self) { return self->cratesBroken + self->bonusCratesBroken; }
u16 LevelState_GetRoomCratesBroken(const struct level_state *self) { return self->cratesBroken; }
u16 LevelState_GetBonusCratesBroken(const struct level_state *self) { return self->bonusCratesBroken; }
void LevelState_ResetBonusCratesBroken(struct level_state *self) { self->bonusCratesBroken = 0; }
u16 LevelState_GetTotalCrates(const struct level_state *self) { return self->totalCrates; }
void LevelState_SetTotalCrates(struct level_state *self, u16 val) { self->totalCrates = val; }
u16 LevelState_GetBonusTotalCrates(const struct level_state *self) { return self->bonusTotalCrates; }
void LevelState_SetBonusTotalCrates(struct level_state *self, u16 val) { self->bonusTotalCrates = val; }
u8 LevelState_IsCrystalCollected(const struct level_state *self) { return self->crystalCollected; }
u8 LevelState_IsClearGemCollected(const struct level_state *self) { return self->clearGemCollected; }
u8 LevelState_IsColoredGemCollected(const struct level_state *self) { return self->coloredGemCollected; }
u8 LevelState_IsBonusCompleted(const struct level_state *self) { return self->bonusCompleted; }
void LevelState_SetBonusCompleted(struct level_state *self, u8 val) { self->bonusCompleted = val; }
u8 LevelState_IsBonusDeath(const struct level_state *self) { return self->bonusDeath; }
void LevelState_SetBonusDeath(struct level_state *self, u8 val) { self->bonusDeath = val; }
u8 LevelState_GetTimeTrialState(const struct level_state *self) { return self->timeTrialState; }
void LevelState_SetTimeTrialState(struct level_state *self, u8 val) { self->timeTrialState = val; }
u8 LevelState_GetRelicEarned(const struct level_state *self) { return self->relicEarned; }
u8 LevelState_IsNewBestTime(const struct level_state *self) { return self->isNewBestTime; }
s32 LevelState_GetTimeTrialTicks(const struct level_state *self) { return self->timeTrialTicks; }
s32 LevelState_GetTimeFreezeTicks(const struct level_state *self) { return self->timeFreezeTicks; }
struct level_entity_flags *LevelState_GetEntityFlags(const struct level_state *self) { return self->entityFlags; }
void *LevelState_GetHud(const struct level_state *self) { return self->hud; }
struct level_progress *LevelState_GetProgress(struct level_state *self) { return &self->progress; }
u32 LevelState_GetBestTime(const struct level_state *self, u8 levelId) { return self->progress.bestTimes[levelId]; }
void LevelState_SetBestTime(struct level_state *self, u8 levelId, u32 val) { self->progress.bestTimes[levelId] = val; }
u32 LevelState_GetCrystalsMask(const struct level_state *self) { return self->progress.crystalsMask; }
u32 LevelState_GetClearGemsMask(const struct level_state *self) { return self->progress.clearGemsMask; }
u32 LevelState_GetColoredGemsMask(const struct level_state *self) { return self->progress.coloredGemsMask; }
u32 LevelState_GetSapphireRelicsMask(const struct level_state *self) { return self->progress.sapphireRelicsMask; }
u32 LevelState_GetGoldRelicsMask(const struct level_state *self) { return self->progress.goldRelicsMask; }
u32 LevelState_GetPlatinumRelicsMask(const struct level_state *self) { return self->progress.platinumRelicsMask; }
void LevelState_SetLevelBoss(struct level_state *self, void *boss) { self->boss = boss; }
void LevelState_SetCrateGemPos(struct level_state *self, const s32 *pos) { self->crateGemX = pos[0]; self->crateGemY = pos[1]; }

