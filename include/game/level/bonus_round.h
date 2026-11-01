#ifndef GUARD_GAME_LEVEL_BONUS_ROUND_H
#define GUARD_GAME_LEVEL_BONUS_ROUND_H

#include "core.h"

/* Estructuras de metadatos de salas y niveles para Bonus y Transiciones */

struct level_room_header {
    u32 roomCount;
    u32 roomStartIndex;
};

struct room_meta_header {
    s32 entryIndex;
    u8 pad[0x10];
    u8 flags;
    u8 pad2[0x13];
};

/* Funciones de Bonus Round (0x0804400c - 0x0804403c y mecánicas asociadas) */
uintptr_t BonusRound_GetRoomHeader(s32 levelId);
u8 BonusRound_GetRoomFlags(s32 roomId);
u32 BonusRound_GetRoomEntry(s32 roomId);
u32 BonusRound_CheckRoomType(s32 roomId);

void EndBonusRound(u8 completed);
void SetCheckpointAtPlayer(u16 entityIndex);
void BonusRound_Init(void);
void BonusRound_Update(void);
void BonusRound_Draw(void);
void BonusRound_Run(void);
void BonusRound_Exit(u8 completed);

/* Funciones de Transición de Nivel y Audio (0x080444a0 - 0x08047000) */
void LevelTransition_PauseAudio(void);
void LevelTransition_ResumeAudio(void);
u32 LevelTransition_FadeMusic(u32 param_1, u32 param_2);
u32 LevelTransition_GetMasterVolume(void);
void LevelTransition_StopTrack(void *track);
u64 LevelTransition_ParseSongHeader(void *track, u32 param_2);
u64 LevelTransition_ProcessTrackPattern(void *track);
void LevelTransition_SetTrackLoop(void *track);
u32 LevelTransition_StartSong(u32 param_1, u32 param_2);
u32 LevelTransition_StepSequence(void *seq);
u64 LevelTransition_DecodePattern(char *pattern, u32 *out);
u32 LevelTransition_ProcessNote(void *track, s32 *state, char note);
u32 LevelTransition_ProcessEffect(void *track);
u64 LevelTransition_ReadVarLen(void *track, u8 *buf, u16 *out);
u32 LevelTransition_ReadCommand(void *track);

u64 LevelTransition_SetupTrack(u32 p1, u32 p2, u32 p3, u32 p4);
u32 LevelTransition_CalcVolume(u32 p1, u32 p2);
u64 LevelTransition_ClearBuffer(s32 p1, s32 p2);
u32 LevelTransition_InitChannels(u8 *p1);
u32 LevelTransition_StopAll(void);
u32 LevelTransition_PlaySfxInternal(u8 *p1);
u32 LevelTransition_Reset(void);
u32 LevelTransition_Tick(void);
void LevelTransition_InitDriver(s32 *config);
void LevelTransition_DispatchCommand(void);
u32 LevelTransition_VBlankHandler(void);
u64 LevelTransition_SetMasterVolume(u8 p1, u32 p2, s32 p3, u32 p4);
u32 LevelTransition_CopySamples(s32 p1, s32 p2, u8 *p3);
u32 LevelTransition_ProcessEvents(u16 p1, u32 p2, u32 p3, u16 *p4);
void LevelTransition_HandleInterrupt(u32 p1, u32 p2);
u32 LevelTransition_MuteChannel(u8 *p1, u32 p2);

#endif /* GUARD_GAME_LEVEL_BONUS_ROUND_H */
