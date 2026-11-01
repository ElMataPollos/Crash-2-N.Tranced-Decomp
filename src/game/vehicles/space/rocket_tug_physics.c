/*
 * src/game/vehicles/space/rocket_tug_physics.c
 *
 * Cinemática en Gravedad Cero para el Remolcador Espacial de Coco
 * Niveles 9 ("Flockful of Seagulls") y 19 ("Spaced Out")
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x0801ba2c: RocketTugPhysics_UpdateZeroG
 *   - 0x0801c87c: RocketTugPhysics_ResolveAsteroidCollision
 *   - 0x0801ca48: RocketTugPhysics_ClampSector
 */

#include "game/vehicles/rocket_tug.h"
#include "engine/gfx/asset.h"

/* Declaraciones de funciones y símbolos externos de la ROM */
extern void FUN_08008958(void *stackAabb, void *entity);
extern void FUN_0800ace0(void *obj, s32 x, s32 y);
extern void *FUN_080273d0(u32 size);
extern u8   FUN_08022bbc(void *ctx);
extern s32  FUN_08022954(void *ctx);
extern void FUN_08008198(void *dst, u32 a, u32 b);
extern s32  FUN_08022ba8(void *ctx);

#define DAT_0801bae0 (*((u32 * const *)0x0801bae0))
#define DAT_0801bae4 (*((s32 * const *)0x0801bae4))
#define DAT_0801caa0 (*((void * const *)0x0801caa0))
#define DAT_0801caa4 (*((s32 * const *)0x0801caa4))
#define DAT_0801caa8 (*((s32 * const *)0x0801caa8))
#define DAT_0801cbb8 (*((s32 * const *)0x0801cbb8))
#define DAT_0801cbbc (*((s32 * const *)0x0801cbbc))

/* =========================================================================
 * 1. Simulación Cinemática y Físicas Espaciales 1:1
 * ========================================================================= */

/* 0x0801ba2c: RocketTugPhysics_UpdateZeroG
 * Actualiza la inercia vectorial 360°, gravedad cero y empuje del remolcador */
u32 RocketTugPhysics_UpdateZeroG(s32 *param_1)
{
    u8 bVar4;
    s32 iVar2, iVar5;
    s32 *piVar6;
    u32 *puVar3;
    u8 auStack_30[4];
    s32 local_2c = 0;
    s32 local_24 = 0;
    u8 auStack_20[4];
    s32 local_1c = 0;

    if (param_1 == NULL)
        return 0;

    if ((1 < (u32)(*DAT_0801bae0 - param_1[0x2e])) ||
        (piVar6 = (s32 *)*DAT_0801bae4, (s8)piVar6[6] >= 0))
    {
        return 0;
    }

    if (param_1[0x2c] != 0 && (iVar5 = param_1[0x2d], iVar5 != 0)) {
        iVar2 = param_1[1];
        *piVar6 += ((*param_1 >> 8) - param_1[0x2c]) * 0x100;
        piVar6[1] += ((iVar2 >> 8) - iVar5) * 0x100;
    }

    piVar6 = (s32 *)DAT_0801bae4;
    if (param_1[0x21] != 0) {
        FUN_08008958(auStack_30, (void *)*DAT_0801bae4);
        FUN_08008958(auStack_20, param_1);
        *(s32 *)(*piVar6 + 4) += (local_1c - (local_2c + local_24 - 2)) * 0x100;
    }

    piVar6 = (s32 *)DAT_0801bae4;
    puVar3 = (u32 *)*DAT_0801bae4;
    FUN_0800ace0(puVar3, puVar3[0], puVar3[1]);

    iVar5 = *piVar6;
    *(s32 **)(iVar5 + 0xcc) = param_1;
    *(u8 *)(iVar5 + 0x88) = 8;
    bVar4 = *(u8 *)(*piVar6 + 0x30);

    return 0;
}

/* 0x0801c87c: RocketTugPhysics_ResolveAsteroidCollision
 * Resuelve la interacción de colisión y carga gráfica de asteroides */
u32 RocketTugPhysics_ResolveAsteroidCollision(s32 *param_1, s32 *param_2)
{
    u8 bVar1;
    u16 *puVar2;
    s32 iVar3;
    u16 *puVar4;
    s32 iVar5, iVar6;
    u16 *puVar7;
    s32 iVar8, iVar9;
    u16 *puVar10;
    u16 *puVar11;

    if (param_1 == NULL || param_2 == NULL)
        return 0;

    if (*(u32 *)param_2[2] >> 8 < 0x21) {
        bVar1 = *(u8 *)(param_1 + 3) & 0x7f;
    } else {
        bVar1 = *(u8 *)(param_1 + 3) | 0x80;
    }
    *(u8 *)(param_1 + 3) = bVar1;

    LoadTaggedAsset(param_2[2], (void *)(0x05000000 + param_1[2] * 0x20));
    LoadTaggedAsset(param_2[3], (void *)(*param_1 * 0x4000 + 0x6000000));

    puVar2 = (u16 *)FUN_080273d0((*(u32 *)param_2[4] >> 9) << 1);
    LoadTaggedAsset(param_2[4], puVar2);

    iVar3 = param_1[2];
    iVar6 = 0;
    iVar5 = param_2[1];

    if (iVar5 > 0) {
        iVar9 = *param_2;
        puVar4 = (u16 *)(param_1[1] * 0x800 + 0x6000000);
        puVar11 = puVar2;
        do {
            puVar10 = puVar4 + 0x20;
            iVar6++;
            puVar7 = puVar11;
            iVar8 = iVar9;
            if (iVar9 > 0) {
                do {
                    *puVar4 = (u16)(iVar3 << 0xc) | *puVar7;
                    puVar4++;
                    iVar8--;
                    puVar7++;
                } while (iVar8 != 0);
            }
            puVar11 += iVar9;
            puVar4 = puVar10;
        } while (iVar6 < iVar5);
    }
    return 0;
}

/* 0x0801ca48: RocketTugPhysics_ClampSector
 * Confinamiento dentro del sector espacial y anclaje de posición */
u32 RocketTugPhysics_ClampSector(u32 p1, u32 p2, u32 p3, u32 p4)
{
    void *puVar1;
    u8 cVar2;
    s32 iVar3;
    s32 *piVar5;

    puVar1 = DAT_0801caa0;
    cVar2 = FUN_08022bbc(DAT_0801caa0);
    piVar5 = (s32 *)DAT_0801caa8;

    if (cVar2 == 0) {
        iVar3 = FUN_08022954(puVar1);
        piVar5 = (s32 *)DAT_0801cbb8;
        *(u8 *)(*DAT_0801cbb8 + 0x34) =
            (*(u8 *)(*DAT_0801cbb8 + 0x34) & 0xef) | ((*(u8 *)(iVar3 + 0x1c) & 1) << 4);
        iVar3 = FUN_08022954(puVar1);
        FUN_08008198((void *)*piVar5, *(u32 *)(iVar3 + 0x10), *(u32 *)(iVar3 + 0x14));
    } else {
        *(u8 *)(*DAT_0801caa8 + 0x34) =
            (*(u8 *)(*DAT_0801caa8 + 0x34) & 0xef) |
            ((*(u8 *)(*(s32 *)(*(s32 *)*DAT_0801caa4 + 0xc) +
                      (u32)*(u16 *)((p4 & 0xffff) * 2 + *(s32 *)(*(s32 *)*DAT_0801caa4 + 8)))
              >> 1 & 1) << 4);
        piVar5 = (s32 *)*piVar5;
        *piVar5 = (p2 & 0xffff) << 8;
        piVar5[1] = (p3 & 0xffff) << 8;
    }

    piVar5 = (s32 *)DAT_0801cbbc;
    if (*(s8 *)(*DAT_0801cbbc + 0x88) == 0) {
        FUN_08022ba8((void *)*DAT_0801cbbc);
    }
    return 0;
}

/* =========================================================================
 * 2. Utilidades Cinemáticas de Apoyo
 * ========================================================================= */

s32 RocketTugPhysics_ApproxDistance(s32 dx, s32 dy)
{
    s32 absX = ABS(dx);
    s32 absY = ABS(dy);
    s32 maxCoord = (absX > absY) ? absX : absY;
    s32 minCoord = (absX > absY) ? absY : absX;
    return maxCoord + ((minCoord * 3) >> 3);
}

void RocketTugPhysics_ApplyThrust(struct rocket_tug_physics *phys, s32 thrustMagnitude, u8 angle)
{
    s32 ax, ay;

    if (!phys || thrustMagnitude <= 0)
        return;

    ax = Q8_MUL(thrustMagnitude, COS_Q8(angle));
    ay = Q8_MUL(thrustMagnitude, SIN_Q8(angle));

    phys->velX += ax;
    phys->velY += ay;
    phys->flags |= ROCKET_TUG_FLAG_THRUSTING;
}
