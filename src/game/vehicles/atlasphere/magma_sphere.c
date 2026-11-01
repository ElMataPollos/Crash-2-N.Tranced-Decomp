/*
 * src/game/vehicles/atlasphere/magma_sphere.c
 *
 * Física, Lógica y Gestor de Escena de Magma Sphere y Minijuegos
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 * Rango ROM: 0x0802290c - 0x08023f54 (49 funciones).
 */

#include "game/vehicles/magma_sphere.h"
#include "engine/gfx/display.h"
#include "engine/sys/system.h"

/* =========================================================================
 * Declaraciones Externas de Funciones y Motores del Sistema
 * ========================================================================= */

extern void BrightnessFade_IsActive(void *soundCtx, u32 sfxId, u32 volume);
extern void Display_SetObjMapping2D(void *soundCtx, u32 param);
extern void Display_SetMode(u32 mode);
extern void Display_ShowBg0(void);
extern void Display_CommitDispcnt(void);
extern void Display_CommitBlendRegs(void);
extern void FrameLimiter_WaitForVBlank(void);
extern void MemCopy32(void *dest, const void *src, u32 byteCount);

extern void FUN_08028cf0(void);
extern void FUN_08028d20(void);
extern void FUN_08007b8c(void *ctx);
extern void FUN_080271a0(void *ctx);
extern void FUN_08027468(void *ctx);
extern void FUN_0802b478(void *ctx);
extern void FUN_08027c6c(u8 flag);
extern void FUN_08009ba4(void *ctx);
extern void FUN_08025d0c(void *ctx, void *entity);
extern void FUN_0800a2d0(void *ctx);
extern void FUN_08025ce0(void *ctx);
extern void FUN_08007440(void *ctx);
extern void FUN_080074a4(void *ctx);
extern void FUN_08007ae4(void *ctx);
extern void FUN_08026a44(void *ctx);
extern void FUN_08007514(void);
extern void FUN_08007670(void *ctx);
extern void FUN_08007488(void *ctx);
extern void FUN_08026f10(void *ctx);
extern void FUN_08001c1c(void *soundCtx, u32 soundId);
extern s32 _call_via_r1(void *fn, u32 arg);

/* Punteros y variables globales del sistema en EWRAM */
#define PTR_SOUND_CTX_E6C       (*(void **)0x02000e6c)
#define PTR_GLOBAL_TIMER_1CC    (*(const u32 *)0x020001cc)
#define FLAG_FRAME_TICK_1F4     (*(const u8 *)0x020001f4)
#define PTR_SYS_CTX_E68         (*(void **)0x02000e68)
#define PTR_RENDER_CTX_E84      (*(void **)0x02000e84)
#define PTR_DESC_CTX_EA4        (*(void **)0x02000ea4)
#define PTR_SYS_CTX_E78         (*(void **)0x02000e78)
#define PTR_SYS_CTX_EB0         (*(void **)0x02000eb0)
#define PTR_ACTOR_CTX_EC4       (*(void **)0x02000ec4)
#define PTR_ACTOR_CTX_E88       (*(void **)0x02000e88)
#define PTR_BOSS_CTX_EAC        (*(void **)0x02000eac)
#define PTR_SYS_CTX_EC0         (*(void **)0x02000ec0)
#define PTR_SYS_CTX_EBC         (*(void **)0x02000ebc)
#define PTR_SYS_CTX_ECC         (*(void **)0x02000ecc)
#define PTR_SYS_CTX_EB4         (*(void **)0x02000eb4)
#define PTR_SYS_CTX_EC8         (*(void **)0x02000ec8)
#define PTR_SYS_CTX_E9C         (*(void **)0x02000e9c)
#define PTR_SYS_CTX_E98         (*(void **)0x02000e98)
#define PTR_GLOBAL_CONTEXT_E70  (*(struct MagmaSphereContext **)0x02000e70)

/* Punteros de tablas en ROM */
#define LEVEL_DEFINITIONS_TABLE ((const struct LevelDefinition *)0x081d0430)
#define RELIC_DATA_OFFSET_TABLE ((const u8 *)0x081d0a14)

/* =========================================================================
 * 1. Métodos de Estado, Configuración y Parámetros (0x0802290c - 0x08022bf8)
 * ========================================================================= */

/* 0x0802290c: MagmaSphere_InitLevelFade */
void MagmaSphere_InitLevelFade(struct MagmaSphereContext *ctx, s32 offset)
{
    BrightnessFade_IsActive(PTR_SOUND_CTX_E6C, 0x1D, 0x100);
    ctx->fadeTimer = PTR_GLOBAL_TIMER_1CC + offset;
}

/* 0x08022954: MagmaSphere_GetLevelState */
s32 *MagmaSphere_GetLevelState(struct MagmaSphereContext *ctx)
{
    return (s32 *)((u8 *)ctx + 200);
}

/* 0x08022958: MagmaSphere_SetSubState */
void MagmaSphere_SetSubState(struct MagmaSphereContext *ctx, u8 subState)
{
    ctx->subState = subState;
}

/* 0x08022970: MagmaSphere_SetCameraTarget */
void MagmaSphere_SetCameraTarget(struct MagmaSphereContext *ctx, void *target)
{
    ctx->cameraTarget = target;
}

/* 0x0802297c: MagmaSphere_GetCameraTarget */
void *MagmaSphere_GetCameraTarget(const struct MagmaSphereContext *ctx)
{
    return ctx->cameraTarget;
}

/* 0x080229c0: MagmaSphere_GetMaxSpeed */
s32 MagmaSphere_GetMaxSpeed(const struct MagmaSphereContext *ctx)
{
    return ctx->maxSpeed;
}

/* 0x080229c8: MagmaSphere_GetAccel */
s32 MagmaSphere_GetAccel(const struct MagmaSphereContext *ctx)
{
    return ctx->accel;
}

/* 0x08022a58: MagmaSphere_GetControlFlags */
u32 MagmaSphere_GetControlFlags(const struct MagmaSphereContext *ctx)
{
    return (ctx->modeFlags & 0x1F) >> 4;
}

/* 0x08022a6c: MagmaSphere_GetPhysicsMode */
u32 MagmaSphere_GetPhysicsMode(const struct MagmaSphereContext *ctx)
{
    return (ctx->modeFlags & 3) >> 1;
}

/* 0x08022a98: MagmaSphere_SetGameMode */
void MagmaSphere_SetGameMode(struct MagmaSphereContext *ctx, s32 mode)
{
    if (mode == 3) {
        Display_SetObjMapping2D(PTR_SOUND_CTX_E6C, 0x11);
    } else if (ctx->gameMode == 3) {
        ctx->gameMode = mode;
        CheckLevelGemsAndRelics((s32 *)((u8 *)ctx + 200));
    }
    ctx->gameMode = mode;
}

/* 0x08022ae0: MagmaSphere_DecrementLives */
void MagmaSphere_DecrementLives(struct MagmaSphereContext *ctx)
{
    if (ctx->disableDeathFlag == 0) {
        ctx->lives--;
        if (ctx->lives >= 0 && FLAG_FRAME_TICK_1F4 != 0) {
            FUN_08028cf0();
        }
    }
}

/* 0x08022b0c: MagmaSphere_GetWumpaCount */
s32 MagmaSphere_GetWumpaCount(const struct MagmaSphereContext *ctx)
{
    return ctx->wumpaCount;
}

/* 0x08022b10: MagmaSphere_GetSlopeZ */
s32 MagmaSphere_GetSlopeZ(const struct MagmaSphereContext *ctx)
{
    return ctx->slopeZ;
}

/* 0x08022b18: MagmaSphere_GetSlopeY */
s32 MagmaSphere_GetSlopeY(const struct MagmaSphereContext *ctx)
{
    return ctx->slopeY;
}

/* 0x08022b20: MagmaSphere_GetSlopeX */
s32 MagmaSphere_GetSlopeX(const struct MagmaSphereContext *ctx)
{
    return ctx->slopeX;
}

/* 0x08022b30: MagmaSphere_GetFlagA4 */
u8 MagmaSphere_GetFlagA4(const struct MagmaSphereContext *ctx)
{
    return ctx->flagA4;
}

/* 0x08022b58: MagmaSphere_GetFlagA2 */
u8 MagmaSphere_GetFlagA2(const struct MagmaSphereContext *ctx)
{
    return ctx->flagA2;
}

/* 0x08022b68: MagmaSphere_GetFlagA1 */
u8 MagmaSphere_GetFlagA1(const struct MagmaSphereContext *ctx)
{
    return ctx->flagA1;
}

/* 0x08022b80: MagmaSphere_GetFlagA0 */
u8 MagmaSphere_GetFlagA0(const struct MagmaSphereContext *ctx)
{
    return ctx->flagA0;
}

/* 0x08022b90: MagmaSphere_GetFlagA6 */
u8 MagmaSphere_GetFlagA6(const struct MagmaSphereContext *ctx)
{
    return ctx->flagA6;
}

/* 0x08022ba8: MagmaSphere_GetSpinTimer */
s32 MagmaSphere_GetSpinTimer(const struct MagmaSphereContext *ctx)
{
    return ctx->spinTimer;
}

/* 0x08022bb4: MagmaSphere_ClearSpinTimer */
void MagmaSphere_ClearSpinTimer(struct MagmaSphereContext *ctx)
{
    ctx->spinTimer = 0;
}

/* 0x08022bbc: MagmaSphere_GetFlagA5 */
u8 MagmaSphere_GetFlagA5(const struct MagmaSphereContext *ctx)
{
    return ctx->flagA5;
}

/* 0x08022bcc: MagmaSphere_SetFlagA5 */
void MagmaSphere_SetFlagA5(struct MagmaSphereContext *ctx)
{
    MagmaSphere_ClearSpinTimer(ctx);
    ctx->flagA5 = 1;
}

/* 0x08022bec: MagmaSphere_SetArenaContext */
void MagmaSphere_SetArenaContext(struct MagmaSphereContext *ctx, void *arenaCtx)
{
    ctx->arenaCtx = arenaCtx;
}

/* 0x08022bf8: MagmaSphere_GetTargetTime */
s32 MagmaSphere_GetTargetTime(const struct MagmaSphereContext *ctx)
{
    return ctx->targetTime;
}

/* =========================================================================
 * 2. Niveles, Arenas y Coleccionables (0x08022c00 - 0x08022e34)
 * ========================================================================= */

/* 0x08022c00: MagmaSphere_GetLevelId */
s32 MagmaSphere_GetLevelId(const struct MagmaSphereContext *ctx)
{
    return ctx->levelId;
}

/* 0x08022c10: MagmaSphere_CheckRedGem */
void MagmaSphere_CheckRedGem(struct MagmaSphereContext *ctx, u32 param)
{
    (void)ctx;
    CheckLevelGem_Red(param);
}

/* 0x08022c4c: MagmaSphere_GetArenaTimeLimit */
s32 MagmaSphere_GetArenaTimeLimit(const struct MagmaSphereContext *ctx)
{
    if (ctx->levelId > 0x17 && ctx->levelId < 0x1D) {
        return *(s32 *)((u8 *)ctx->arenaCtx + 0x10);
    }
    return 0;
}

/* 0x08022c70: MagmaSphere_GetArenaIndex */
s32 MagmaSphere_GetArenaIndex(const struct MagmaSphereContext *ctx)
{
    switch (ctx->levelId) {
    case 24: return 8;
    case 25: return 9;
    case 26: return 10;
    case 27: return 11;
    case 28: return 12;
    default: return -1;
    }
}

/* 0x08022cc4: MagmaSphere_GetLevelRecord */
union level_record *MagmaSphere_GetLevelRecord(struct MagmaSphereContext *ctx, s32 levelId)
{
    return (union level_record *)((u8 *)ctx + levelId * 4 + 4);
}

/* 0x08022ccc: MagmaSphere_GetCurrentLevelRecord */
union level_record *MagmaSphere_GetCurrentLevelRecord(struct MagmaSphereContext *ctx)
{
    return MagmaSphere_GetLevelRecord(ctx, ctx->levelId);
}

/* 0x08022cdc: MagmaSphere_GetFrameCount */
s32 MagmaSphere_GetFrameCount(const struct MagmaSphereContext *ctx)
{
    return ctx->frameCount;
}

/* 0x08022ce0: MagmaSphere_IsLevelUnlocked */
u8 MagmaSphere_IsLevelUnlocked(const struct MagmaSphereContext *ctx)
{
    const u8 *rec = (const u8 *)ctx + ctx->levelId * 4 + 0x150;
    return *rec & 1;
}

/* 0x08022cf8: MagmaSphere_DecrementWumpas */
void MagmaSphere_DecrementWumpas(struct MagmaSphereContext *ctx)
{
    ctx->wumpaCount--;
    if (ctx->wumpaCount < 0) {
        ctx->wumpaCount = 0;
    }
    if (FLAG_FRAME_TICK_1F4 != 0) {
        FUN_08028d20();
    }
}

/* 0x08022d20: MagmaSphere_AddWumpas */
void MagmaSphere_AddWumpas(struct MagmaSphereContext *ctx)
{
    ctx->wumpaCount++;
    if (ctx->wumpaCount > 99) {
        BrightnessFade_IsActive(PTR_SOUND_CTX_E6C, 0x0F, 0x100);
        ctx->wumpaCount = 0;
        if (ctx->lives < 99) {
            ctx->lives++;
        }
        if (FLAG_FRAME_TICK_1F4 == 0) {
            return;
        }
        FUN_08028cf0();
    }
    if (FLAG_FRAME_TICK_1F4 != 0) {
        FUN_08028d20();
    }
}

/* 0x08022e18: MagmaSphere_SetSphereRadius */
void MagmaSphere_SetSphereRadius(struct MagmaSphereContext *ctx, s32 radius)
{
    ctx->sphereRadius = radius;
}

/* 0x08022e24: MagmaSphere_SetTargetCoords */
void MagmaSphere_SetTargetCoords(struct MagmaSphereContext *ctx, const s32 *coords)
{
    ctx->targetX = (s16)coords[0];
    ctx->targetY = (s16)coords[1];
}

/* 0x08022e34: MagmaSphere_SetFlagA2 */
void MagmaSphere_SetFlagA2(struct MagmaSphereContext *ctx)
{
    if (MagmaSphere_GetFlagA2(ctx) == 0) {
        ctx->flagA2 = 1;
    }
}

/* 0x08022e98: MagmaSphere_CheckStatusFlags */
u32 MagmaSphere_CheckStatusFlags(const struct MagmaSphereContext *ctx)
{
    return (-(u32)ctx->statusFlags | (u32)ctx->statusFlags) >> 31;
}

/* =========================================================================
 * 3. Guardado, Carga y Checkpoints (0x08022ea4 - 0x0802312c)
 * ========================================================================= */

/* 0x08022ea4: MagmaSphere_SaveCheckpointState */
void MagmaSphere_SaveCheckpointState(struct MagmaSphereContext *ctx)
{
    ctx->frameCount = ctx->checkpointFrameCount;
    ctx->flagA6 = ctx->checkpointFlagA6;
    MemCopy32(ctx, ctx->checkpointBuffer, 100);
}

/* 0x080230ec: MagmaSphere_LoadGameState */
void MagmaSphere_LoadGameState(struct MagmaSphereContext *ctx, const void *src)
{
    u16 *saveWords = (u16 *)&ctx->packedSave;
    MemCopy32(ctx, src, 100);
    MemCopy32(saveWords, ctx, 100);

    ctx->lives = *(u8 *)saveWords & 0x7F;
    ctx->wumpaCount = (s32)(*((u8 *)ctx + 0x14D) >> 1);
    ctx->gameMode = (*saveWords & 0x1FF) >> 7;
}

/* 0x0802312c: MagmaSphere_SaveGameState */
void MagmaSphere_SaveGameState(struct MagmaSphereContext *ctx)
{
    u16 *saveWords = (u16 *)&ctx->packedSave;
    u8 *saveBytes = (u8 *)saveWords;

    saveBytes[0] = (saveBytes[0] & 0x80) | ((u8)ctx->lives & 0x7F);
    *((u8 *)ctx + 0x14D) = (*((u8 *)ctx + 0x14D) & 1) | ((u8)(ctx->wumpaCount << 1));
    *saveWords = (*saveWords & (u16)0xFE7F) | (u16)(((u32)ctx->gameMode & 3) << 7);
}

/* =========================================================================
 * 4. Renderizado y Pantalla (0x08023a24 - 0x08023c3c)
 * ========================================================================= */

/* 0x08023a24: MagmaSphere_RenderFrame */
void MagmaSphere_RenderFrame(s32 *param)
{
    FUN_08007b8c(PTR_SYS_CTX_E68);
    FUN_080271a0(PTR_RENDER_CTX_E84);

    u8 *descA = (u8 *)*(void **)PTR_DESC_CTX_EA4;
    u8 *metaA = (u8 *)*(void **)(descA + 0x2C);
    s16 offA = *(s16 *)(metaA + 8);
    u32 argA = *(u32 *)(metaA + 0x0C);
    _call_via_r1(descA + offA, argA);

    FUN_08027468(PTR_SYS_CTX_E78);
    FUN_0802b478(PTR_SYS_CTX_EB0);

    if (*param < 0x1001) {
        FUN_08027c6c(FLAG_FRAME_TICK_1F4);
        FUN_08009ba4(PTR_ACTOR_CTX_EC4);

        u8 *actor = (u8 *)PTR_ACTOR_CTX_E88;
        u8 *metaB = (u8 *)*(void **)(actor + 0x24);
        s16 offB = *(s16 *)(metaB + 0x30);
        u32 argB = *(u32 *)(metaB + 0x34);
        if (_call_via_r1(actor + offB, argB) != 0) {
            if (*(s32 *)(actor + 0x54) == -1) {
                s16 offC = *(s16 *)(metaB + 0x28);
                u32 argC = *(u32 *)(metaB + 0x2C);
                _call_via_r1(actor + offC, argC);
            } else {
                FUN_08025d0c(PTR_BOSS_CTX_EAC, actor);
            }
        }

        FUN_08009ba4(PTR_SYS_CTX_EC0);
        FUN_08009ba4(PTR_SYS_CTX_EBC);
        FUN_08009ba4(PTR_SYS_CTX_ECC);
        FUN_0800a2d0(PTR_SYS_CTX_EB4);
        FUN_08009ba4(PTR_SYS_CTX_EC8);

        FUN_08025ce0(PTR_BOSS_CTX_EAC);
        *(u32 *)((u8 *)PTR_BOSS_CTX_EAC + 0x200) = 0;

        FUN_08007440(PTR_SYS_CTX_E9C);
        FrameLimiter_WaitForVBlank();
        FUN_080074a4(PTR_SYS_CTX_E9C);
        FUN_08007ae4(PTR_SYS_CTX_E68);
        FUN_08026a44(PTR_DESC_CTX_EA4);
        FUN_08007514();
    }
}

/* 0x08023c3c: MagmaSphere_InitDisplay */
void MagmaSphere_InitDisplay(struct MagmaSphereContext *ctx)
{
    FUN_08007b8c(PTR_SYS_CTX_E68);

    volatile u32 *dmaRegs = (volatile u32 *)0x040000D4;
    void **levelGfxPtr = *(void ***)((u8 *)ctx + 0x18);
    dmaRegs[0] = (u32)*levelGfxPtr;
    dmaRegs[1] = 0x05000000;
    dmaRegs[2] = 0x80000100;

    *(volatile u32 *)0x05000000 = 0;

    FUN_08007670(PTR_SYS_CTX_E98);
    FUN_08007488(PTR_SYS_CTX_E9C);
    FUN_08026f10(PTR_RENDER_CTX_E84);

    u8 *desc = (u8 *)PTR_DESC_CTX_EA4;
    u8 *meta = (u8 *)*(void **)(desc + 0x2C);
    s16 off = *(s16 *)(meta + 0x10);
    u32 arg = *(u32 *)(meta + 0x14);
    _call_via_r1(desc + off, arg);

    MagmaSphere_RenderFrame((s32 *)ctx);

    Display_SetMode(0);
    Display_ShowBg0();
    Display_CommitDispcnt();
    Display_CommitBlendRegs();
}

/* =========================================================================
 * 5. Requisitos de Gemas y Reliquias (0x08023de4 - 0x08023f54)
 * ========================================================================= */

/* 0x08023de4: MagmaSphere_CheckCollectibleRequirement */
u64 MagmaSphere_CheckCollectibleRequirement(s32 levelId, s32 requirementId)
{
    u32 found = 0;
    const struct LevelDefinition *levelDefs = LEVEL_DEFINITIONS_TABLE;
    const struct LevelDefCollectibles *colls = levelDefs[levelId].collectibles;
    s32 i = 0;

    if (colls != NULL && colls->count > 0) {
        const void **entry = colls->entries;
        do {
            u8 *item = (u8 *)*entry;
            u32 type = *(u32 *)(item + 8);
            if ((type - 3) > 1) {
                u8 *sub1 = (u8 *)*(void **)(item + 4);
                u8 *sub2 = (u8 *)*(void **)(sub1 + 0x1C);
                u8 *data = (u8 *)*(void **)(sub2 + 0x10);
                u16 req = *(u16 *)(data + requirementId * 2);
                found = -(u32)req >> 31;
            }
            entry++;
            i++;
        } while (i < colls->count && found == 0);
    }

    if (found == 0 && colls != NULL) {
        if (colls->altEntry1 != 0) {
            u8 *item = (u8 *)colls->altEntry1;
            u32 type = *(u32 *)(item + 8);
            if ((type - 3) > 1) {
                u8 *sub1 = (u8 *)*(void **)(item + 4);
                u8 *sub2 = (u8 *)*(void **)(sub1 + 0x1C);
                u8 *data = (u8 *)*(void **)(sub2 + 0x10);
                u16 req = *(u16 *)(data + requirementId * 2);
                found = -(u32)req >> 31;
            }
        }
        if (found == 0 && colls->altEntry2 != 0) {
            u8 *item = (u8 *)colls->altEntry2;
            u32 type = *(u32 *)(item + 8);
            if ((type - 3) > 1) {
                u8 *sub1 = (u8 *)*(void **)(item + 4);
                u8 *sub2 = (u8 *)*(void **)(sub1 + 0x1C);
                u8 *data = (u8 *)*(void **)(sub2 + 0x10);
                u16 req = *(u16 *)(data + requirementId * 2);
                found = -(u32)req >> 31;
            }
        }
    }

    return (u64)found;
}

/* 0x08023ea8: MagmaSphere_CheckRelicRequirement */
u64 MagmaSphere_CheckRelicRequirement(const s32 *param)
{
    s32 levelId = param[0];
    const struct LevelDefinition *levelDefs = LEVEL_DEFINITIONS_TABLE;
    const struct LevelDefCollectibles *colls = levelDefs[levelId].collectibles;
    s32 targetTime = colls->altEntry1;

    u32 match = (param[6] == targetTime);
    return (u64)match;
}

/* 0x08023ed0: CheckLevelGem_Red */
void CheckLevelGem_Red(u32 levelId)
{
    MagmaSphere_CheckCollectibleRequirement((s32)levelId, 8);
}

/* 0x08023f54: CheckLevelGemsAndRelics */
void CheckLevelGemsAndRelics(s32 *levelStatePtr)
{
    u8 soundId;
    struct MagmaSphereContext *ctx = PTR_GLOBAL_CONTEXT_E70;

    if (ctx->gameMode == 3) {
        soundId = 0x11;
    } else {
        if ((u8)MagmaSphere_CheckRelicRequirement(levelStatePtr) == 0) {
            s32 levelId = levelStatePtr[0];
            const struct LevelDefinition *levelDefs = LEVEL_DEFINITIONS_TABLE;
            u8 *sub = (u8 *)levelDefs[levelId].unk_04;
            soundId = sub[(u32)RELIC_DATA_OFFSET_TABLE];
        } else {
            soundId = 8;
        }
    }

    FUN_08001c1c(PTR_SOUND_CTX_E6C, soundId);
}
