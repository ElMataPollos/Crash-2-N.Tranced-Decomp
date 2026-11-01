/*
 * src/game/level/minigame_arena.c
 *
 * Entidades, Generadores y Mecánicas de Arena de Minijuegos
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 * Rango ROM: 0x08020034 - 0x08021da8 (34 funciones).
 */

#include "game/vehicles/magma_sphere.h"
#include "game/vehicles/rocket_tug.h"
#include "game/vehicles/carpet.h"

/* =========================================================================
 * Declaraciones Externas de Funciones y Motores del Sistema
 * ========================================================================= */

extern void *RocketTugAsteroid_Init(s16 x, s16 y, s16 z);
extern void *Carpet_Create(s16 x, s16 y, s16 z, u32 spawnIdx);
extern void *FUN_08007d80(void *pool, u32 type);
extern void FUN_080273ec(u32 param);
extern void *FUN_0800e62c(void);
extern void FUN_08009d00(void *mgr, void *entity);
extern void FUN_0800d274(void *component);
extern void FUN_0800962c(void *entity);
extern void FUN_08009620(void *entity);
extern void FUN_0800956c(void *entity, u32 param);
extern void *FUN_0800ad0c(s16 x, s16 y, s16 z, u32 spawnIdx);
extern void *FUN_0801b66c(void);
extern u32 FUN_0802744c(s32 param);
extern void *FUN_08011c80(s16 x, s16 y, s16 z, s16 param4, u32 typeId);
extern void *FUN_0801b328(void);
extern void *FUN_0801b554(void);
extern void FUN_0801b4bc(void *mgr, s32 x, s32 y, u8 p3, s32 p4, s32 p5);
extern void *FUN_08025850(void *ctx, u32 type, u32 unk, s32 x, s32 y, u32 p5, u32 p6);
extern void *FUN_080138e0(s16 x, s16 y, s16 z, s16 param4);
extern void *FUN_08009244(s16 p1, s16 p2, s16 p3, s16 p4);
extern void FUN_08013548(s16 p1, s16 p2, s16 p3, s16 p4);
extern void RocketTug_CheckLaserCollision(u32 flags, s16 targetX, s16 targetY, u32 unk);
extern void FUN_0802df38(void);
extern void FUN_08028cc0(void);
extern void _call_via_r2(void *fn, void *arg1, u32 arg2);

/* Punteros a variables globales en EWRAM */
#define PTR_GFX_POOL_E80       (*(void **)0x02000e80)
#define PTR_ENTITY_MGR_EBC     (*(void **)0x02000ebc)
#define PTR_ENTITY_MGR_EC0     (*(void **)0x02000ec0)
#define PTR_ENTITY_MGR_EB8     (*(void **)0x02000eb8)
#define PTR_EFFECT_CTX_E8C     (*(void **)0x02000e8c)
#define PTR_SPAWN_DATA_TABLE   (*(void ***)0x02000e64)
#define PTR_MAGMA_CONTEXT      (*(struct MagmaSphereContext **)0x02000e70)
#define PTR_LASER_MGR_1C8      (*(void **)0x020001c8)
#define FLAG_FRAME_TICK_1F4    (*(u8 *)0x020001f4)

static const void * const sObstacleConfig_081cf7c4 = (const void *)0x081cf7c4;
static const void * const sObstacleConfig_081cf7ac = (const void *)0x081cf7ac;
static const void * const sObstacleConfig_081cf8d8 = (const void *)0x081cf8d8;
static const void * const sObstacleConfig_081cf8c0 = (const void *)0x081cf8c0;

/* Helper para obtener puntero a metadatos de spawn */
static inline u8 *GetSpawnMetadata(u32 spawnIdx)
{
    void **table = *PTR_SPAWN_DATA_TABLE;
    u16 *offsets = (u16 *)table[2];
    u8 *base = (u8 *)table[3];
    return base + offsets[spawnIdx & 0xFFFF];
}

/* =========================================================================
 * 1. Generación de Obstáculos y Entidades de Arena (0x08020034 - 0x0802076c)
 * ========================================================================= */

/* 0x08020034: MinigameArena_SpawnObstacleA */
void *MinigameArena_SpawnObstacleA(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    u8 *entity = (u8 *)RocketTugAsteroid_Init(x, y, z);
    void *sprite = FUN_08007d80(PTR_GFX_POOL_E80, 0x16);
    *(void **)(entity + 0x2c) = sprite;

    FUN_080273ec(0x204);
    u8 *comp = (u8 *)FUN_0800e62c();
    *(const void **)(comp + 0x1d0) = sObstacleConfig_081cf7c4;
    *(const void **)(comp + 0x1cc) = sObstacleConfig_081cf7ac;
    *(void **)(entity + 100) = comp;

    if (comp != NULL) {
        void *desc = *(void **)(comp + 0x0c);
        s16 offset = *(s16 *)((u8 *)desc + 0x20);
        u32 param = *(u32 *)((u8 *)desc + 0x24);
        _call_via_r2(comp + offset, entity, param);
    }

    entity[10] = 1;
    entity[0x18] &= 0x7F;

    u8 *meta = GetSpawnMetadata(spawnIdx);
    u8 b2 = (*meta >> 1 & 1) << 4;
    u8 b1 = entity[0x34];
    entity[0x34] = (b1 & 0xEF) | b2;
    entity[0x34] = (b1 & 0xCF) | b2 | ((*meta >> 2 & 1) << 5);

    FUN_08009d00(PTR_ENTITY_MGR_EBC, entity);
    *(u32 *)(comp + 0x1b8) = 0x6400;
    entity[0x18] &= 0xFB;
    entity[10] = 0;
    FUN_0800d274(comp);

    return entity;
}

/* 0x08020130: MinigameArena_SpawnObstacleB */
void *MinigameArena_SpawnObstacleB(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    u8 *entity = (u8 *)RocketTugAsteroid_Init(x, y, z);
    void *sprite = FUN_08007d80(PTR_GFX_POOL_E80, 9);
    *(void **)(entity + 0x2c) = sprite;

    FUN_080273ec(0x204);
    u8 *comp = (u8 *)FUN_0800e62c();
    *(const void **)(comp + 0x1d0) = sObstacleConfig_081cf8d8;
    *(const void **)(comp + 0x1cc) = sObstacleConfig_081cf8c0;
    *(void **)(entity + 100) = comp;

    if (comp != NULL) {
        void *desc = *(void **)(comp + 0x0c);
        s16 offset = *(s16 *)((u8 *)desc + 0x20);
        u32 param = *(u32 *)((u8 *)desc + 0x24);
        _call_via_r2(comp + offset, entity, param);
    }

    entity[10] = 1;
    entity[0x18] &= 0x7F;

    void **table = *PTR_SPAWN_DATA_TABLE;
    u16 *offsets = (u16 *)table[2];
    u8 *base = (u8 *)table[3];
    u16 off = offsets[spawnIdx & 0xFFFF];
    u8 *meta = base + off;

    u8 b4 = (*meta >> 1 & 1) << 4;
    u8 b1 = entity[0x34];
    entity[0x34] = (b1 & 0xEF) | b4;
    entity[0x34] = (b1 & 0xCF) | b4 | ((*meta >> 2 & 1) << 5);

    FUN_08009d00(PTR_ENTITY_MGR_EC0, entity);
    entity[0x40] = 1;
    FUN_0800962c(entity);
    FUN_08009620(entity);
    FUN_0800956c(entity, 0);

    s32 speed = *(s32 *)(base + off + 4);
    *(u32 *)(comp + 0x198) = 0;
    *(s32 *)(comp + 0x19c) = speed << 8;
    FUN_0800d274(comp);

    return entity;
}

/* 0x08020304: MinigameArena_SpawnCollectible */
void *MinigameArena_SpawnCollectible(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    if (MagmaSphere_GetFlagA4(PTR_MAGMA_CONTEXT) != 0) {
        return NULL;
    }

    u8 *entity = (u8 *)FUN_0800ad0c(x, y, z, spawnIdx & 0xFFFF);
    void *sprite = FUN_08007d80(PTR_GFX_POOL_E80, 0x1E);
    *(void **)(entity + 0x2c) = sprite;
    entity[0x40] = 2;
    FUN_0800962c(entity);
    FUN_08009620(entity);
    FUN_0800956c(entity, 0);

    FUN_080273ec(0x18);
    u8 *comp = (u8 *)FUN_0801b66c();
    u8 *meta = GetSpawnMetadata(spawnIdx);
    u32 anim = FUN_0802744c((s32)(s8)meta[4] + 0x7A);
    *(u32 *)(comp + 0x10) = anim;
    *(void **)(entity + 100) = comp;

    if (comp != NULL) {
        void *desc = *(void **)(comp + 0x0c);
        s16 offset = *(s16 *)((u8 *)desc + 0x20);
        u32 param = *(u32 *)((u8 *)desc + 0x24);
        _call_via_r2(comp + offset, entity, param);
    }

    FUN_08009d00(PTR_ENTITY_MGR_EC0, entity);
    return entity;
}

/* 0x080204e0: MinigameArena_SpawnHazard_24 */
void *MinigameArena_SpawnHazard_24(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x18);
}

/* 0x08020504: MinigameArena_SpawnMovingHazard */
void *MinigameArena_SpawnMovingHazard(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    u8 *entity = (u8 *)FUN_0800ad0c(x, y, z, spawnIdx & 0xFFFF);
    FUN_080273ec(0x54);
    u8 *comp = (u8 *)FUN_0801b328();
    u8 *meta = GetSpawnMetadata(spawnIdx);
    u32 val = *(u32 *)(meta + 4);
    *(u32 *)(comp + 0x1c) = 0;
    *(u32 *)(comp + 0x18) = val;
    *(void **)(entity + 100) = comp;

    if (comp != NULL) {
        void *desc = *(void **)(comp + 0x0c);
        s16 offset = *(s16 *)((u8 *)desc + 0x20);
        u32 param = *(u32 *)((u8 *)desc + 0x24);
        _call_via_r2(comp + offset, entity, param);
    }

    void *sprite = FUN_08007d80(PTR_GFX_POOL_E80, 0x27);
    *(void **)(entity + 0x2c) = sprite;
    entity[0x40] = 1;
    FUN_0800962c(entity);
    FUN_08009620(entity);
    FUN_0800956c(entity, 0);
    entity[0x18] &= 0xFB;

    FUN_08009d00(PTR_ENTITY_MGR_EC0, entity);
    return entity;
}

/* 0x0802063c: MinigameArena_InitLaserManager */
void MinigameArena_InitLaserManager(void *arg0, u32 x, u32 y, u32 spawnIdx)
{
    (void)arg0;
    if (PTR_LASER_MGR_1C8 == NULL) {
        FUN_080273ec(0x3C8);
        PTR_LASER_MGR_1C8 = FUN_0801b554();
    }

    u8 *meta = GetSpawnMetadata(spawnIdx);
    FUN_0801b4bc(PTR_LASER_MGR_1C8, (x & 0xFFFF) << 8, (y & 0xFFFF) << 8,
                 meta[5], (s32)(s8)meta[4], (s32)(s8)meta[6]);
}

/* 0x080206a0: MinigameArena_SpawnImpactFx */
void MinigameArena_SpawnImpactFx(const s32 *pos)
{
    u8 *fx = (u8 *)FUN_08025850(PTR_EFFECT_CTX_E8C, 0x13, 0, pos[0] >> 8, pos[1] >> 8, 0, 1);
    fx[0x18] &= 0xFB;
}

/* 0x0802076c: MinigameArena_SpawnCarpetEntity */
void *MinigameArena_SpawnCarpetEntity(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    u8 *entity = (u8 *)Carpet_Create(x, y, z, spawnIdx & 0xFFFF);
    u8 *meta = GetSpawnMetadata(spawnIdx);
    u32 param = *(u32 *)(meta + 4);

    *(s16 *)(entity + 0x1c) = y;
    *(s16 *)(entity + 0x1e) = z;
    *(s16 *)(entity + 0x20) = (s16)param;
    *(s16 *)(entity + 0x22) = 0;
    entity[10] = 0x0B;
    entity[0x18] |= 0x14;

    FUN_08009d00(PTR_ENTITY_MGR_EB8, entity);
    return entity;
}

/* =========================================================================
 * 2. Generadores de Peligros y Obstáculos Numerados (0x08020a88 - 0x08020dac)
 * ========================================================================= */

/* 0x08020a88: MinigameArena_SpawnHazard_25 */
void *MinigameArena_SpawnHazard_25(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x19);
}

/* 0x08020aac: MinigameArena_SpawnHazard_23 */
void *MinigameArena_SpawnHazard_23(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x17);
}

/* 0x08020ad0: MinigameArena_SpawnHazard_22 */
void *MinigameArena_SpawnHazard_22(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x16);
}

/* 0x08020af4: MinigameArena_SpawnHazard_18 */
void *MinigameArena_SpawnHazard_18(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x12);
}

/* 0x08020b18: MinigameArena_SpawnHazard_17 */
void *MinigameArena_SpawnHazard_17(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x11);
}

/* 0x08020b3c: MinigameArena_SpawnHazard_16 */
void *MinigameArena_SpawnHazard_16(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x10);
}

/* 0x08020b60: MinigameArena_SpawnHazard_15 */
void *MinigameArena_SpawnHazard_15(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x0F);
}

/* 0x08020b84: MinigameArena_SpawnHazard_14 */
void *MinigameArena_SpawnHazard_14(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x0E);
}

/* 0x08020ba8: MinigameArena_SpawnHazard_13 */
void *MinigameArena_SpawnHazard_13(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x0D);
}

/* 0x08020bcc: MinigameArena_SpawnHazard_12 */
void *MinigameArena_SpawnHazard_12(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x0C);
}

/* 0x08020bf0: MinigameArena_SpawnHazard_11 */
void *MinigameArena_SpawnHazard_11(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 0x0B);
}

/* 0x08020c14: MinigameArena_SpawnHazard_10 */
void *MinigameArena_SpawnHazard_10(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 10);
}

/* 0x08020c38: MinigameArena_SpawnHazard_09 */
void *MinigameArena_SpawnHazard_09(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 9);
}

/* 0x08020c5c: MinigameArena_SpawnHazard_08 */
void *MinigameArena_SpawnHazard_08(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 8);
}

/* 0x08020c80: MinigameArena_SpawnHazard_07 */
void *MinigameArena_SpawnHazard_07(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 7);
}

/* 0x08020ca4: MinigameArena_SpawnHazard_06 */
void MinigameArena_SpawnHazard_06(s16 x, s16 y, s16 z, s16 param4)
{
    if (MagmaSphere_GetFlagA6(PTR_MAGMA_CONTEXT) == 0) {
        FUN_08011c80(x, y, z, param4, 6);
    } else {
        FUN_08011c80(x, y, z, param4, 7);
    }
}

/* 0x08020d1c: MinigameArena_SpawnHazard_04 */
void *MinigameArena_SpawnHazard_04(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 4);
}

/* 0x08020d40: MinigameArena_SpawnHazard_03 */
void *MinigameArena_SpawnHazard_03(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 3);
}

/* 0x08020d64: MinigameArena_SpawnHazard_02 */
void *MinigameArena_SpawnHazard_02(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 2);
}

/* 0x08020d88: MinigameArena_SpawnHazard_01 */
void *MinigameArena_SpawnHazard_01(s16 x, s16 y, s16 z, s16 param4)
{
    return FUN_08011c80(x, y, z, param4, 1);
}

/* 0x08020dac: MinigameArena_SpawnHazard_00 */
void *MinigameArena_SpawnHazard_00(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    u8 *entity = (u8 *)FUN_08011c80(x, y, z, spawnIdx & 0xFFFF, 0);
    u8 *meta = GetSpawnMetadata(spawnIdx);

    if ((*meta & 2) != 0) {
        entity[0x34] = (entity[0x34] & 0xEF) | 0x10;
    }
    if ((*meta & 4) != 0) {
        entity[0x34] = (entity[0x34] & 0xDF) | 0x20;
    }

    return entity;
}

/* =========================================================================
 * 3. Objetivos, Proyectiles y Triggers de Arena (0x08020e38 - 0x08021da8)
 * ========================================================================= */

/* 0x08020e38: MinigameArena_SpawnTargetEntity */
void *MinigameArena_SpawnTargetEntity(s16 x, s16 y, s16 z, s16 param4)
{
    struct MagmaSphereContext *ctx = PTR_MAGMA_CONTEXT;
    if (MagmaSphere_IsLevelUnlocked(ctx) != 0 && MagmaSphere_GetFlagA4(ctx) == 0) {
        u8 *entity = (u8 *)FUN_080138e0(x, y, z, param4);
        void *sprite = FUN_08007d80(PTR_GFX_POOL_E80, 0x1C);
        *(void **)(entity + 0x2c) = sprite;
        entity[0x40] = 0;
        FUN_0800962c(entity);
        FUN_08009620(entity);
        FUN_0800956c(entity, 0);
        entity[10] = 0x24;
        entity[0x18] |= 0x10;
        FUN_08009d00(PTR_ENTITY_MGR_EBC, entity);
        return entity;
    }
    return NULL;
}

/* 0x08020ee4: MinigameArena_SetTargetCoords */
void MinigameArena_SetTargetCoords(void *arg0, u32 x, u32 y)
{
    (void)arg0;
    s32 coords[2];
    coords[0] = (s32)(x & 0xFFFF);
    coords[1] = (s32)(y & 0xFFFF);
    MagmaSphere_SetTargetCoords(PTR_MAGMA_CONTEXT, coords);
}

/* 0x08020f10: MinigameArena_SpawnProjectile */
void *MinigameArena_SpawnProjectile(u32 gfxId, u8 mode, u8 subType, s16 p4, s16 p5, s16 p6, s16 p7)
{
    u8 *entity = (u8 *)FUN_08009244(p4, p5, p6, p7);
    void *sprite = FUN_08007d80(PTR_GFX_POOL_E80, gfxId);
    *(void **)(entity + 0x2c) = sprite;
    entity[0x40] = mode;
    FUN_0800962c(entity);
    FUN_08009620(entity);
    FUN_0800956c(entity, 0);
    entity[10] = subType;
    FUN_08009d00(PTR_ENTITY_MGR_EBC, entity);
    return entity;
}

/* 0x08020f84: MinigameArena_CheckTrigger */
void MinigameArena_CheckTrigger(s16 p1, s16 p2, s16 p3, s16 p4)
{
    struct MagmaSphereContext *ctx = PTR_MAGMA_CONTEXT;
    if (ctx->disableDeathFlag == 0 && MagmaSphere_GetFlagA4(ctx) == 0) {
        FUN_08013548(p1, p2, p3, p4);
    }
}

/* 0x08021da8: MinigameArena_UpdateStep */
void MinigameArena_UpdateStep(struct MagmaSphereContext *ctx)
{
    ctx->frameCount++;
    if (ctx->frameCount == ctx->targetFrameCount &&
        MagmaSphere_GetFlagA0(ctx) == 0 &&
        MagmaSphere_GetFlagA2(ctx) == 0 &&
        ctx->levelId < 0x18) {

        s32 mode = *(s32 *)((u8 *)ctx->modeTable + 8);
        if (mode == 3) {
            u8 *record = (u8 *)MagmaSphere_GetCurrentLevelRecord(ctx);
            *record |= 2;
            FUN_0802df38();
        } else if (mode != 4) {
            RocketTug_CheckLaserCollision(0xFFFF, ctx->targetX, ctx->targetY, 0);
        }
    }

    if (ctx->disableDeathFlag == 0 && FLAG_FRAME_TICK_1F4 != 0) {
        FUN_08028cc0();
    }
}
