#ifndef GUARD_GAME_VEHICLES_MAGMA_SPHERE_H
#define GUARD_GAME_VEHICLES_MAGMA_SPHERE_H

/*
 * include/game/vehicles/magma_sphere.h
 *
 * Definiciones, estructuras y funciones de Magma Sphere y Arenas de Minijuegos
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 * Rango ROM: 0x08020000 - 0x08024000 (83 funciones).
 */

#include "core.h"
#include "game/level/game_progress.h"
#include "game/level/level_state.h"

/* =========================================================================
 * Estructuras de Contexto de Magma Sphere y Arenas
 * ========================================================================= */

struct LevelDefCollectibles {
    s32 count;
    const void **entries;
    s32 altEntry1;
    s32 altEntry2;
};

struct LevelDefinition {
    u32 unk_00;
    const void *unk_04;
    u8 pad_08[0x18];
    const struct LevelDefCollectibles *collectibles; // 0x20
};

/* Contexto principal de juego y física de Magma Sphere / Atlasphere Minijuegos */
struct MagmaSphereContext {
    u8 flags[3];                               /* 0x000: Flags de control y modo */
    u8 modeFlags;                              /* 0x003: Submodos (bits 1..2: physics, bits 4: control) */
    union level_record levels[25];             /* 0x004: Registros de 25 niveles (25 * 4 = 100 bytes) */
    s32 wumpaCount;                            /* 0x068: Frutas Wumpa recolectadas (0..99) */
    s32 frameCount;                            /* 0x06c: Contador de fotogramas del nivel actual */
    s32 lives;                                 /* 0x070: Vidas restantes del jugador (0..99) */
    s32 gameMode;                              /* 0x074: Modo de juego actual (0..3) */
    s32 spinTimer;                             /* 0x078: Temporizador de giro / spin */
    u8 pad_7c[4];                              /* 0x07c */
    s32 accel;                                 /* 0x080: Aceleración de la esfera */
    s32 maxSpeed;                              /* 0x084: Velocidad máxima */
    u8 disableDeathFlag;                       /* 0x088: Bandera de invulnerabilidad / bloqueo de muerte */
    u8 pad_89[3];                              /* 0x089 */
    s32 slopeX;                                /* 0x08c: Inclinación en eje X */
    s32 slopeY;                                /* 0x090: Inclinación en eje Y */
    s32 slopeZ;                                /* 0x094: Inclinación en eje Z */
    u8 pad_98[4];                              /* 0x098 */
    u32 statusFlags;                           /* 0x09c: Flags de estado del vehículo */
    u8 flagA0;                                 /* 0x0a0: Bandera A0 */
    u8 flagA1;                                 /* 0x0a1: Bandera A1 */
    u8 flagA2;                                 /* 0x0a2: Bandera A2 */
    u8 pad_a3;                                 /* 0x0a3 */
    u8 flagA4;                                 /* 0x0a4: Bandera A4 */
    u8 flagA5;                                 /* 0x0a5: Bandera A5 (spin activo) */
    u8 flagA6;                                 /* 0x0a6: Bandera A6 */
    u8 pad_a7[17];                             /* 0x0a7 */
    s32 targetFrameCount;                      /* 0x0b8: Fotograma objetivo para eventos de arena */
    u8 pad_bc[4];                              /* 0x0bc */
    s32 fadeTimer;                             /* 0x0c0: Temporizador de transición / fade */
    u8 pad_c4[4];                              /* 0x0c4 */
    s32 levelId;                               /* 0x0c8 (200): ID del nivel / arena actual */
    s32 targetTime;                            /* 0x0cc: Tiempo objetivo */
    s32 checkpointFrameCount;                  /* 0x0d0: Fotograma guardado en checkpoint */
    u8 checkpointFlagA6;                       /* 0x0d4: Estado guardado de flagA6 */
    u8 pad_d5[11];                             /* 0x0d5 */
    const void *modeTable;                     /* 0x0e0: Puntero a tabla de modos de nivel */
    u8 pad_e4[4];                              /* 0x0e4 */
    u8 checkpointBuffer[100];                  /* 0x0e8: Buffer de estado de checkpoint */
    struct game_progress packedSave;           /* 0x14c: Bloque de guardado empaquetado */
    u8 pad_1b0[4];                             /* 0x1b0 */
    s32 sphereRadius;                          /* 0x1b4: Radio de la esfera */
    u8 pad_1b8[4];                             /* 0x1b8 */
    s16 targetX;                               /* 0x1bc: Coordenada objetivo X */
    s16 targetY;                               /* 0x1c0: Coordenada objetivo Y */
    void *arenaCtx;                            /* 0x1c4: Contexto de arena de minijuegos */
    void *cameraTarget;                        /* 0x1c8: Puntero de seguimiento de cámara */
    u8 subState;                               /* 0x1cc: Sub-estado de juego */
    u8 pad_1cd[3];                             /* 0x1cd */
};

COMPILE_TIME_ASSERT(magma_sphere_h_wumpas, offsetof(struct MagmaSphereContext, wumpaCount) == 0x68);
COMPILE_TIME_ASSERT(magma_sphere_h_frames, offsetof(struct MagmaSphereContext, frameCount) == 0x6c);
COMPILE_TIME_ASSERT(magma_sphere_h_lives, offsetof(struct MagmaSphereContext, lives) == 0x70);
COMPILE_TIME_ASSERT(magma_sphere_h_gamemode, offsetof(struct MagmaSphereContext, gameMode) == 0x74);
COMPILE_TIME_ASSERT(magma_sphere_h_levelid, offsetof(struct MagmaSphereContext, levelId) == 0xc8);
COMPILE_TIME_ASSERT(magma_sphere_h_save, offsetof(struct MagmaSphereContext, packedSave) == 0x14c);
COMPILE_TIME_ASSERT(magma_sphere_h_cam, offsetof(struct MagmaSphereContext, cameraTarget) == 0x1c8);

/* =========================================================================
 * Prototipos: Arenas de Minijuegos (0x08020034 - 0x08021da8, 34 funciones)
 * ========================================================================= */

void *MinigameArena_SpawnObstacleA(s16 x, s16 y, s16 z, u32 spawnIdx);
void *MinigameArena_SpawnObstacleB(s16 x, s16 y, s16 z, u32 spawnIdx);
void *MinigameArena_SpawnCollectible(s16 x, s16 y, s16 z, u32 spawnIdx);
void *MinigameArena_SpawnHazard_24(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnMovingHazard(s16 x, s16 y, s16 z, u32 spawnIdx);
void MinigameArena_InitLaserManager(void *arg0, u32 x, u32 y, u32 spawnIdx);
void MinigameArena_SpawnImpactFx(const s32 *pos);
void *MinigameArena_SpawnCarpetEntity(s16 x, s16 y, s16 z, u32 spawnIdx);
void *MinigameArena_SpawnHazard_25(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_23(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_22(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_18(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_17(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_16(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_15(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_14(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_13(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_12(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_11(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_10(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_09(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_08(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_07(s16 x, s16 y, s16 z, s16 param4);
void MinigameArena_SpawnHazard_06(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_04(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_03(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_02(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_01(s16 x, s16 y, s16 z, s16 param4);
void *MinigameArena_SpawnHazard_00(s16 x, s16 y, s16 z, u32 spawnIdx);
void *MinigameArena_SpawnTargetEntity(s16 x, s16 y, s16 z, s16 param4);
void MinigameArena_SetTargetCoords(void *arg0, u32 x, u32 y);
void *MinigameArena_SpawnProjectile(u32 gfxId, u8 mode, u8 subType, s16 p4, s16 p5, s16 p6, s16 p7);
void MinigameArena_CheckTrigger(s16 p1, s16 p2, s16 p3, s16 p4);
void MinigameArena_UpdateStep(struct MagmaSphereContext *ctx);

/* =========================================================================
 * Prototipos: Magma Sphere & Atlasphere (0x0802290c - 0x08023f54, 49 funciones)
 * ========================================================================= */

void MagmaSphere_InitLevelFade(struct MagmaSphereContext *ctx, s32 offset);
s32 *MagmaSphere_GetLevelState(struct MagmaSphereContext *ctx);
void MagmaSphere_SetSubState(struct MagmaSphereContext *ctx, u8 subState);
void MagmaSphere_SetCameraTarget(struct MagmaSphereContext *ctx, void *target);
void *MagmaSphere_GetCameraTarget(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetMaxSpeed(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetAccel(const struct MagmaSphereContext *ctx);
u32 MagmaSphere_GetControlFlags(const struct MagmaSphereContext *ctx);
u32 MagmaSphere_GetPhysicsMode(const struct MagmaSphereContext *ctx);
void MagmaSphere_SetGameMode(struct MagmaSphereContext *ctx, s32 mode);
void MagmaSphere_DecrementLives(struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetWumpaCount(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetSlopeZ(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetSlopeY(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetSlopeX(const struct MagmaSphereContext *ctx);
u8 MagmaSphere_GetFlagA4(const struct MagmaSphereContext *ctx);
u8 MagmaSphere_GetFlagA2(const struct MagmaSphereContext *ctx);
u8 MagmaSphere_GetFlagA1(const struct MagmaSphereContext *ctx);
u8 MagmaSphere_GetFlagA0(const struct MagmaSphereContext *ctx);
u8 MagmaSphere_GetFlagA6(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetSpinTimer(const struct MagmaSphereContext *ctx);
void MagmaSphere_ClearSpinTimer(struct MagmaSphereContext *ctx);
u8 MagmaSphere_GetFlagA5(const struct MagmaSphereContext *ctx);
void MagmaSphere_SetFlagA5(struct MagmaSphereContext *ctx);
void MagmaSphere_SetArenaContext(struct MagmaSphereContext *ctx, void *arenaCtx);
s32 MagmaSphere_GetTargetTime(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetLevelId(const struct MagmaSphereContext *ctx);
void MagmaSphere_CheckRedGem(struct MagmaSphereContext *ctx, u32 param);
s32 MagmaSphere_GetArenaTimeLimit(const struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetArenaIndex(const struct MagmaSphereContext *ctx);
union level_record *MagmaSphere_GetLevelRecord(struct MagmaSphereContext *ctx, s32 levelId);
union level_record *MagmaSphere_GetCurrentLevelRecord(struct MagmaSphereContext *ctx);
s32 MagmaSphere_GetFrameCount(const struct MagmaSphereContext *ctx);
u8 MagmaSphere_IsLevelUnlocked(const struct MagmaSphereContext *ctx);
void MagmaSphere_DecrementWumpas(struct MagmaSphereContext *ctx);
void MagmaSphere_AddWumpas(struct MagmaSphereContext *ctx);
void MagmaSphere_SetSphereRadius(struct MagmaSphereContext *ctx, s32 radius);
void MagmaSphere_SetTargetCoords(struct MagmaSphereContext *ctx, const s32 *coords);
void MagmaSphere_SetFlagA2(struct MagmaSphereContext *ctx);
u32 MagmaSphere_CheckStatusFlags(const struct MagmaSphereContext *ctx);
void MagmaSphere_SaveCheckpointState(struct MagmaSphereContext *ctx);
void MagmaSphere_LoadGameState(struct MagmaSphereContext *ctx, const void *src);
void MagmaSphere_SaveGameState(struct MagmaSphereContext *ctx);
void MagmaSphere_RenderFrame(s32 *param);
void MagmaSphere_InitDisplay(struct MagmaSphereContext *ctx);
u64 MagmaSphere_CheckCollectibleRequirement(s32 levelId, s32 requirementId);
u64 MagmaSphere_CheckRelicRequirement(const s32 *param);
void CheckLevelGem_Red(u32 levelId);
void CheckLevelGemsAndRelics(s32 *levelStatePtr);

#endif /* GUARD_GAME_VEHICLES_MAGMA_SPHERE_H */
