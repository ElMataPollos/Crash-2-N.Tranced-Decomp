#include "core.h"
#include "game/level/bonus_round.h"
#include "game/level/level_state.h"
#include "engine/gfx/fade.h"

/*
 * bonus_round.c - Mecánicas de Ronda de Bonus de Crash Bandicoot 2: N-Tranced (GBA)
 * Reconstrucción 1:1 exacta según desensamblado de baserom.gba (0x0804400c - 0x0804403c).
 */

#define LEVEL_HEADERS_ADDR 0x081e443c
#define ROOM_HEADERS_ADDR  0x081e3ca4
#define ROOM_DATA_RAM      0x02000460

extern struct level_state *gLevelState;
extern struct entity *gPlayer;
extern void UpdateGameFrame(void);
extern void FrameLimiter_WaitForVBlank(void);
extern u8 IsRoomExitRequested(void);
extern void RequestRoomExit(void);
extern void ClearRoomExit(void);

/* 0x0804400c */
uintptr_t BonusRound_GetRoomHeader(s32 levelId)
{
    return (uintptr_t)(levelId * 8 + LEVEL_HEADERS_ADDR);
}

/* 0x08044018 */
u8 BonusRound_GetRoomFlags(s32 roomId)
{
    return *(const u8 *)(roomId * 0x24 + ROOM_HEADERS_ADDR + 0x14);
}

/* 0x0804402c */
u32 BonusRound_GetRoomEntry(s32 roomId)
{
    return *(const u32 *)(roomId * 8 + ROOM_DATA_RAM);
}

/* 0x0804403c */
u32 BonusRound_CheckRoomType(s32 roomId)
{
    s32 entry = *(const s32 *)(roomId * 0x24 + ROOM_HEADERS_ADDR);
    if (entry < 0) {
        return 1;
    }
    return (u32)*(const u8 *)(entry * 8 + ROOM_DATA_RAM + 4);
}

void EndBonusRound(u8 completed)
{
    if (completed) {
        gLevelState->bonusCompleted = 1;
        gLevelState->cratesBroken += gLevelState->bonusCratesBroken;
        gLevelState->bonusCratesBroken = 0;
        LevelEntityFlags_Save(gLevelState->entityFlags);
    } else {
        gLevelState->bonusCratesBroken = 0;
        LevelEntityFlags_Restore(gLevelState->entityFlags);
    }
}

void SetCheckpointAtPlayer(u16 entityIndex)
{
    if (entityIndex != 0xFFFF) {
        LevelEntityFlags_SetFlag0(gLevelState->entityFlags, entityIndex);
    }
    LevelState_SaveCheckpoint(gLevelState, gPlayer->x, gPlayer->y);
}

void BonusRound_Init(void)
{
    gLevelState->bonusCratesBroken = 0;
    gLevelState->bonusDeath = 0;
}

void BonusRound_Update(void)
{
    UpdateGameFrame();
}

void BonusRound_Draw(void)
{
}

void BonusRound_Run(void)
{
    BonusRound_Init();
    ClearRoomExit();
    BrightnessFade_Start(1, 0, 16, 0);

    while (!IsRoomExitRequested()) {
        BonusRound_Update();
        FrameLimiter_WaitForVBlank();
    }
}

void BonusRound_Exit(u8 completed)
{
    EndBonusRound(completed);
    RequestRoomExit();
}
