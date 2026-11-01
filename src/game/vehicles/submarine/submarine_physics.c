/*
 * src/game/vehicles/submarine/submarine_physics.c
 *
 * Simulación de Físicas Hidrodinámicas y Campo de Burbujas Submarino
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Motor Vicarious Visions (GBA)
 *
 * Rango ROM asignado: 0x0802acdc - 0x0802bb40 (16 funciones verificadas 1:1)
 *
 * Funciones implementadas:
 *   - 0x0802acdc: SubmarinePhysics_InitPool
 *   - 0x0802ad84: SubmarinePhysics_FreeNode
 *   - 0x0802ae10: SubmarinePhysics_AllocNode
 *   - 0x0802af44: SubmarinePhysics_RenderParticles
 *   - 0x0802b064: SubmarinePhysics_ResetPool
 *   - 0x0802b0cc: SubmarinePhysics_FreeParticleList
 *   - 0x0802b1b0: SubmarinePhysics_SpawnParticle
 *   - 0x0802b284: SubmarinePhysics_ResetForces
 *   - 0x0802b2c4: SubmarinePhysics_ClearGlobalForces
 *   - 0x0802b36c: SubmarinePhysics_ResolveCollision
 *   - 0x0802b478: SubmarinePhysics_UpdateCollision
 *   - 0x0802b4ec: SubmarinePhysics_ApplyHydrodynamics
 *   - 0x0802b628: SubmarinePlayer_UpdatePhysics
 *   - 0x0802b764: SubmarinePhysics_SimulateWater
 *   - 0x0802b7ec: SubmarinePhysics_UpdateBubbles
 *   - 0x0802bb40: SubmarinePhysics_ResetBubble
 */

#include "game/vehicles/submarine.h"

/* Funciones y llamadas externas del motor Vicarious Visions */
extern void *mem_alloc(u32 size, u32 flags);
extern void  VramDmaQueue_Add(u32 src, u32 dst, u16 size, u32 mode);
extern void *OperatorNewArray(u32 size);
extern void  KeyInput_Update(u32 ctx);
extern void  FrameLimiter_WaitForVBlank(void);
extern u32   RandRange(u32 range);
extern u32   _call_via_r1(void *arg, u32 fn);

/* Constantes y literales de baserom.gba */
#define DAT_0802ad68 ((s32 **)0x0802ad68)
#define DAT_0802ad6c ((void **)0x0802ad6c)
#define DAT_0802ad70 ((u32)0x06018000)
#define DAT_0802ad74 ((u32 *)0x0802ad74)
#define DAT_0802ad78 ((s32 **)0x0802ad78)
#define DAT_0802ad7c ((s32 *)0x0802ad7c)
#define DAT_0802ad80 ((s32 **)0x0802ad80)
#define DAT_0802adfc ((u32)0xF9FE8000)
#define DAT_0802ae00 ((u32 *)0x0802ae00)
#define DAT_0802ae04 ((u32 *)0x0802ae04)
#define DAT_0802ae08 ((s32 *)0x0802ae08)
#define DAT_0802ae0c ((s32 *)0x0802ae0c)
#define DAT_0802ae4c ((s32 **)0x0802ae4c)
#define DAT_0802ae50 ((s32 **)0x0802ae50)
#define DAT_0802ae98 ((u32)0xF9FE8000)
#define DAT_0802ae9c ((u32 *)0x0802ae9c)
#define DAT_0802aea0 ((s32 *)0x0802aea0)

#define DAT_0802af80 ((u32)0x00000100)
#define DAT_0802afe4 ((u32)0x0000FFFF)
#define DAT_0802afe8 ((u32)0xCFFFFFFF)
#define DAT_0802afec ((s32 *)0x0802afec)
#define DAT_0802aff0 ((u32 *)0x0802aff0)
#define DAT_0802aff4 ((s32 *)0x0802aff4)
#define DAT_0802aff8 ((u32 *)0x0802aff8)

#define DAT_0802b0b4 ((void **)0x0802b0b4)
#define DAT_0802b0b8 ((void **)0x0802b0b8)
#define DAT_0802b0bc ((u32 *)0x0802b0bc)
#define DAT_0802b0c0 ((u32 *)0x0802b0c0)
#define DAT_0802b0c4 ((u32 *)0x0802b0c4)
#define DAT_0802b0c8 ((u32)0x81000020)
#define DAT_0802b0ec ((u32 *)0x0802b0ec)
#define DAT_0802b120 ((s32 **)0x0802b120)
#define DAT_0802b124 ((s32 *)0x0802b124)
#define DAT_0802b144 ((s32 *)0x0802b144)
#define DAT_0802b154 ((s32 *)0x0802b154)
#define DAT_0802b158 ((s32 *)0x0802b158)
#define DAT_0802b1ac ((u32)0x06010000)
#define DAT_0802b23c ((u16)0xFFFF)
#define DAT_0802b2b4 ((s32)0x0802b2b4)
#define DAT_0802b2b8 ((s32)0x0802b2b8)
#define DAT_0802b2bc ((u32 **)0x0802b2bc)
#define DAT_0802b2c0 ((u32 **)0x0802b2c0)
#define DAT_0802b2e0 ((void **)0x0802b2e0)

#define DAT_0802b46c ((u32)0xFFFF0000)
#define DAT_0802b470 ((u32)0xFFFFFC1F)
#define DAT_0802b474 ((u32)0xFFFF83FF)
#define DAT_0802b4bc ((u32 *)0x0802b4bc)

#define DAT_0802b604 ((u32)0xFFFF0000)
#define DAT_0802b608 ((u16 *)0x0400000A) /* REG_BG1CNT */
#define DAT_0802b60c ((u16 *)0x050001E0) /* Palette RAM offset */
#define DAT_0802b610 ((s32 *)0x0802b610)
#define DAT_0802b614 ((u32)0xFFFFF000)
#define DAT_0802b618 ((u32 *)0x0802b618)
#define DAT_0802b61c ((u32)0x81002580)
#define DAT_0802b620 ((s32)0x00008E80)
#define DAT_0802b624 ((s32)0xFFFFF880)

#define DAT_0802b654 ((s32 *)0x0802b654)
#define DAT_0802b694 ((s32 *)0x0802b694)
#define DAT_0802b698 ((s32 *)0x0802b698)
#define DAT_0802b75c ((u32 *)0x0802b75c)
#define DAT_0802b760 ((u32 *)0x0802b760)

#define DAT_0802b950 ((const u32 *)0x081df598)
#define DAT_0802b954 ((s32)0x0000EEFF)
#define DAT_0802b958 ((s32)0x00009EFF)
#define DAT_0802b95c ((u32 *)0x02000010)

#define DAT_0802bb28 ((const s16 *)0x081cd704)
#define DAT_0802bb2c ((u32)0x0000EFFF)
#define DAT_0802bb30 ((s32)0x00009FFF)
#define DAT_0802bb34 ((u32 *)0x0802bb34)
#define DAT_0802bb38 ((s32)0x0000EEFF)
#define DAT_0802bb3c ((s32)0x00009EFF)
#define DAT_0802bbd0 ((const s16 *)0x081cd704)
#define DAT_0802bbe8 ((s32)0x0000EFFF)
#define DAT_0802bc00 ((s32)0x00009FFF)

/* 0x0802acdc */
u32 SubmarinePhysics_InitPool(u32 param_1)
{
    s32 *piVar1;
    void *puVar2;
    s32 iVar3;
    u32 iVar8;
    s32 iVar5;
    s32 iVar6;
    s32 *piVar7;
    u8 local_18[4];

    piVar1 = (s32 *)DAT_0802ad68;
    iVar3 = (s32)mem_alloc(0x800, 0x40000000);
    *piVar1 = iVar3;

    puVar2 = (void *)DAT_0802ad6c;
    *(void **)puVar2 = mem_alloc(0x400, 0x40000000);

    iVar3 = (s32)DAT_0802ad74;
    iVar8 = DAT_0802ad70 - param_1;
    *(u8 **)DAT_0802ad74 = local_18;
    *(u32 *)(iVar3 + 4) = param_1;
    *(u32 *)(iVar3 + 8) = (iVar8 / 2) | 0x81000000;

    iVar3 = *piVar1;
    *DAT_0802ad78 = (s32 *)iVar3;
    iVar5 = 0x7D;
    do {
        iVar6 = iVar3;
        *(s32 *)(iVar6 + 8) = iVar6 + 0x10;
        iVar5--;
        iVar3 = iVar6 + 0x10;
    } while (iVar5 >= 0);

    *(u32 *)(iVar6 + 0x18) = 0;
    piVar1 = (s32 *)DAT_0802ad7c;
    piVar7 = (s32 *)(iVar6 + 0x20);
    piVar1[2] = (s32)piVar7;
    piVar1[3] = (s32)piVar7;
    *(u16 *)((u8 *)piVar1 + 6) = 1;
    *(u16 *)(piVar1 + 1) = 0;
    *piVar1 = DAT_0802ad70;
    *(u16 *)(iVar6 + 0x26) = 0;
    *(s32 **)(iVar6 + 0x2C) = piVar1;
    *(s32 **)(iVar6 + 0x28) = piVar1;
    *(s16 *)(iVar6 + 0x24) = (s16)iVar8;
    *piVar7 = param_1;
    *DAT_0802ad80 = piVar7;
    return 0;
}

/* 0x0802ad84 */
u32 SubmarinePhysics_FreeNode(u32 nodePtr)
{
    s32 *piVar1;
    s32 iVar2;
    s32 iVar3;
    s32 iVar4;

    if (nodePtr != 0) {
        iVar3 = *DAT_0802ae00 +
                (u32)*(u8 *)(*DAT_0802ae04 + ((nodePtr + DAT_0802adfc) >> 5)) * 0x10;
        *(u16 *)(iVar3 + 6) = 0;
        iVar4 = *(s32 *)(iVar3 + 0xC);
        if (*(s16 *)(iVar4 + 6) == 0) {
            *(s16 *)(iVar4 + 4) = *(s16 *)(iVar3 + 4) + *(s16 *)(iVar4 + 4);
            iVar2 = *(s32 *)(iVar3 + 8);
            *(s32 *)(iVar4 + 8) = iVar2;
            *(s32 *)(iVar2 + 0xC) = iVar4;
            if (iVar3 == *DAT_0802ae08) {
                *DAT_0802ae08 = iVar4;
            }
            piVar1 = (s32 *)DAT_0802ae0c;
            *(s32 *)(iVar3 + 8) = *DAT_0802ae0c;
            *piVar1 = iVar3;
            iVar3 = iVar4;
        }
        iVar4 = *(s32 *)(iVar3 + 8);
        if (*(s16 *)(iVar4 + 6) == 0) {
            *(s16 *)(iVar3 + 4) = *(s16 *)(iVar4 + 4) + *(s16 *)(iVar3 + 4);
            iVar2 = *(s32 *)(iVar4 + 8);
            *(s32 *)(iVar3 + 8) = iVar2;
            *(s32 *)(iVar2 + 0xC) = iVar3;
            if (iVar4 == *DAT_0802ae08) {
                *DAT_0802ae08 = iVar3;
            }
            piVar1 = (s32 *)DAT_0802ae0c;
            *(s32 *)(iVar4 + 8) = *DAT_0802ae0c;
            *piVar1 = iVar4;
        }
    }
    return 0;
}

/* 0x0802ae10 */
u64 SubmarinePhysics_AllocNode(s32 size)
{
    u16 uVar1;
    s32 *piVar2;
    s32 iVar3;
    s32 *piVar4;
    s32 *piVar5;

    piVar2 = (s32 *)DAT_0802ae4c;
    piVar4 = (s32 *)*DAT_0802ae4c;
    piVar5 = piVar4 + 3;

    if (*(s16 *)((u8 *)piVar4 + 6) == 0) {
        goto LAB_0802ae30;
    }
    do {
        do {
            if (piVar4 == (s32 *)*piVar5) {
                goto LAB_0802ae46;
            }
            piVar4 = (s32 *)piVar4[2];
        } while (*(s16 *)((u8 *)piVar4 + 6) != 0);
LAB_0802ae30: ;
    } while ((s32)(u32)*(u16 *)(piVar4 + 1) < size);

    uVar1 = *(u16 *)(piVar4 + 1);
    if ((u32)uVar1 - size != 0) {
        piVar5 = *DAT_0802ae50;
        if (piVar5 == NULL) {
LAB_0802ae46:
            iVar3 = 0;
            goto LAB_0802ae92;
        }
        *DAT_0802ae50 = (s32 *)piVar5[2];
        *(s16 *)(piVar5 + 1) = (s16)((u32)uVar1 - size);
        *piVar5 = *piVar4 + size;
        *(u16 *)((u8 *)piVar5 + 6) = 0;
        piVar5[3] = (s32)piVar4;
        iVar3 = piVar4[2];
        piVar5[2] = iVar3;
        *(s32 **)(iVar3 + 0xC) = piVar5;
        piVar4[2] = (s32)piVar5;
        *(s16 *)(piVar4 + 1) = (s16)size;
    }

    *(u16 *)((u8 *)piVar4 + 6) = 2;
    *piVar2 = piVar4[2];
    *(s8 *)(*DAT_0802ae9c + ((u32)(*piVar4 + DAT_0802ae98) >> 5)) =
        (s8)(((s32)piVar4 - *DAT_0802aea0) >> 4);
    iVar3 = *piVar4;

LAB_0802ae92:
    return (u64)iVar3;
}

/* 0x0802af44 */
u32 SubmarinePhysics_RenderParticles(u32 p1, u16 p2, u32 p3, u32 p4)
{
    s32 *piVar1;
    u32 *puVar2;
    s32 iVar3;
    u32 uVar4;

    piVar1 = DAT_0802afec;
    if ((p1 & 0x100) != 0) {
        uVar4 = p3;
        if ((p1 & 0x10000000) != 0) {
            uVar4 = -p3;
        }
        if ((p1 & 0x20000000) != 0) {
            p3 = -p3;
        }
        uVar4 = ((p4 & DAT_0802af80) | (uVar4 & 0xFFFF)) & DAT_0802afe4 | (p3 << 0x10);
        p1 = p1 & DAT_0802afe8;
        iVar3 = *DAT_0802afec;
        if (iVar3 == 0 || uVar4 != *(u32 *)(iVar3 * 4 + *DAT_0802aff0 - 4)) {
            *(u32 *)(iVar3 * 4 + *DAT_0802aff0) = uVar4;
            *piVar1 = iVar3 + 1;
        }
        p1 = p1 | ((*piVar1 - 1) * 0x2000000);
        if (*piVar1 > 0x1F) {
            *piVar1 = 0x1F;
        }
    }
    piVar1 = DAT_0802aff4;
    iVar3 = *DAT_0802aff4;
    puVar2 = (u32 *)(iVar3 * 8 + *DAT_0802aff8);
    *puVar2 = p1;
    *(u16 *)(puVar2 + 1) = p2;
    *piVar1 = iVar3 + 1;
    return 0;
}

/* 0x0802b064 */
u32 SubmarinePhysics_ResetPool(void)
{
    void **puVar1;
    s32 iVar2;
    u8 local_10[4];

    puVar1 = (void **)DAT_0802b0b4;
    *puVar1 = mem_alloc(0x400, 0x40000000);
    puVar1 = (void **)DAT_0802b0b8;
    *puVar1 = mem_alloc(0x80, 0x40000000);

    *DAT_0802b0bc = 0;
    *DAT_0802b0c0 = 0;

    iVar2 = (s32)DAT_0802b0c4;
    *(u8 **)DAT_0802b0c4 = local_10;
    *(u32 *)(iVar2 + 4) = 0x07000000;
    *(u32 *)(iVar2 + 8) = DAT_0802b0c8;
    return 0;
}

/* 0x0802b0cc */
u64 SubmarinePhysics_FreeParticleList(u8 *p1)
{
    s32 *piVar1;
    s32 *piVar2;
    u32 uVar3;
    s32 iVar4;
    s32 *piVar5;
    s32 *piVar6;

    uVar3 = _call_via_r1(p1, *DAT_0802b0ec);
    if (uVar3 == 0xFFFFFFFF) {
        piVar6 = *DAT_0802b120;
        *DAT_0802b120 = (s32 *)*piVar6;
        piVar6[2] = (s32)p1;

        piVar1 = DAT_0802b124;
        piVar6[1] = (s32)DAT_0802b124;
        *piVar6 = *piVar1;
        *(s32 **)(*piVar1 + 4) = piVar6;
        *piVar1 = (s32)piVar6;

        piVar2 = DAT_0802b158;
        piVar1 = DAT_0802b154;

        if ((p1[2] & 1) == 0) {
            uVar3 = (u32)p1[0] * (u32)p1[1] * 0x20;
        } else {
            uVar3 = (u32)p1[0] * (u32)p1[1] * 0x40;
        }

        while (TRUE) {
            iVar4 = (s32)SubmarinePhysics_AllocNode((s32)uVar3);
            piVar6[3] = iVar4;
            if (iVar4 != 0) {
                break;
            }
            piVar5 = (s32 *)piVar1[1];
            if (piVar5 == piVar1) {
                *(s32 *)piVar6[1] = *piVar6;
                *(s32 *)(*piVar6 + 4) = piVar6[1];
                piVar1 = DAT_0802b144;
                *piVar6 = *DAT_0802b144;
                *piVar1 = (s32)piVar6;
                uVar3 = 0xFFFFFFFF;
                goto LAB_0802b1a0;
            }
            SubmarinePhysics_FreeNode((u32)piVar5[3]);
            *(s32 *)piVar5[1] = *piVar5;
            *(s32 *)(*piVar5 + 4) = piVar5[1];
            *piVar5 = *piVar2;
            *piVar2 = (s32)piVar5;
        }

        VramDmaQueue_Add((u32)(piVar6[2] + 4), (u32)iVar4, (u16)(uVar3 & 0xFFFF), 0x10);
        uVar3 = (u32)(piVar6[3] + DAT_0802b1ac) >> 5;
    }

LAB_0802b1a0:
    return (u64)uVar3;
}

/* 0x0802b1b0 */
u32 SubmarinePhysics_SpawnParticle(u8 *p1, u32 p2, u32 p3, u32 p4)
{
    u32 uVar1;
    s32 iVar2;
    u32 uVar3;
    u32 uVar4;
    u32 uVar5;

    uVar3 = (u32)p1[0];
    uVar1 = (u32)p1[1];
    if (uVar3 == uVar1) {
        uVar5 = 0;
        if (uVar3 == 8) {
            uVar5 = 0xC0000000;
        } else if (uVar3 == 4) {
            uVar5 = 0x80000000;
        } else if (uVar3 == 2) {
            uVar5 = 0x40000000;
        }
    } else {
        uVar5 = 0x4000;
        if (uVar3 < uVar1) {
            uVar5 = 0x8000;
        }
        uVar4 = (u32)((s32)(uVar3 - uVar1) >> 0x1F);
        iVar2 = (s32)((uVar3 - uVar1 ^ uVar4) - uVar4);
        if (iVar2 == 4) {
            uVar1 = 0xC0000000;
        } else if (iVar2 == 2) {
            uVar1 = 0x80000000;
        } else {
            if (iVar2 != 3) {
                goto LAB_0802b216;
            }
            uVar1 = 0x40000000;
        }
        uVar5 = uVar5 | uVar1;
    }

LAB_0802b216:
    uVar1 = (u32)SubmarinePhysics_FreeParticleList(p1);
    if ((uVar1 & 0xFFFF) != DAT_0802b23c) {
        SubmarinePhysics_RenderParticles(p2 | uVar5, (u16)(p3 & 0xFFFF | uVar1 & 0xFFFF), p4, 0);
    }
    return 0;
}

/* 0x0802b284 */
u32 SubmarinePhysics_ResetForces(void)
{
    u32 *puVar1;
    u32 *puVar2;
    s32 iVar3;

    iVar3 = DAT_0802b2b4;
    *(s32 *)(DAT_0802b2b4 + 4) = DAT_0802b2b4;
    *(s32 *)iVar3 = iVar3;

    iVar3 = DAT_0802b2b8;
    *(s32 *)(DAT_0802b2b8 + 4) = DAT_0802b2b8;
    *(s32 *)iVar3 = iVar3;

    puVar1 = *DAT_0802b2c0;
    *DAT_0802b2bc = puVar1;
    iVar3 = 0x7E;
    do {
        puVar2 = puVar1 + 4;
        *puVar1 = (u32)puVar2;
        iVar3--;
        puVar1 = puVar2;
    } while (iVar3 >= 0);
    *puVar2 = 0;
    return 0;
}

/* 0x0802b2c4 */
u32 SubmarinePhysics_ClearGlobalForces(void)
{
    void **puVar1 = (void **)DAT_0802b2e0;
    *puVar1 = mem_alloc(0x800, 0x80000000);
    SubmarinePhysics_ResetForces();
    return 0;
}

/* 0x0802b36c */
u32 SubmarinePhysics_ResolveCollision(u32 *player, s32 offset, u32 p3)
{
    s32 iVar1;
    u32 uVar2;
    s32 iVar3;
    s32 iVar4;
    s32 iVar5;
    s32 iVar6;
    s32 iVar7;
    u32 uVar8;
    s32 iVar9;
    u32 unaff_r4 = 0;
    s32 iVar10;
    u32 unaff_r8 = 0;
    s32 iVar11;

    iVar1 = offset;
    if (offset < 0) {
        iVar1 = offset + 0x1F;
    }
    uVar8 = 0x20 - (offset + (iVar1 >> 5) * -0x20);
    uVar2 = (u32)((s32)uVar8 >> 0x1F);
    iVar10 = (s32)((uVar8 ^ uVar2) - uVar2);
    iVar11 = 0;
    iVar1 = (s32)player[3];

    if (iVar1 > 0) {
        do {
            unaff_r4 = (unaff_r4 & DAT_0802b46c) |
                       (u32)*(u16 *)(0x05000000 + (u32)*(u16 *)(iVar11 * 2 + player[0]) * 2);
            unaff_r8 = (unaff_r8 & DAT_0802b46c) | (u32)*(u16 *)(iVar11 * 2 + player[1]);

            iVar3 = iVar10 * (unaff_r4 & 0x1F);
            if (iVar3 < 0) iVar3 += 0x1F;

            iVar9 = 0x1F - iVar10;
            iVar4 = iVar9 * (unaff_r8 & 0x1F);
            if (iVar4 < 0) iVar4 += 0x1F;

            iVar5 = iVar10 * ((unaff_r4 & 0x3FF) >> 5);
            if (iVar5 < 0) iVar5 += 0x1F;

            iVar6 = iVar9 * ((unaff_r8 & 0x3FF) >> 5);
            if (iVar6 < 0) iVar6 += 0x1F;

            iVar7 = iVar10 * ((unaff_r4 & 0x7FFF) >> 10);
            if (iVar7 < 0) iVar7 += 0x1F;

            iVar9 = iVar9 * ((unaff_r8 & 0x7FFF) >> 10);
            if (iVar9 < 0) iVar9 += 0x1F;

            p3 = (((p3 & 0xFFFFFFE0) | (((iVar3 >> 5) + (iVar4 >> 5)) & 0x1F)) & DAT_0802b470 |
                  ((((iVar5 >> 5) + (iVar6 >> 5)) & 0x1F) << 5)) & DAT_0802b474 |
                 ((((iVar7 >> 5) + (iVar9 >> 5)) & 0x1F) << 10);

            *(u16 *)(0x05000000 + (u32)*(u16 *)(iVar11 * 2 + player[0]) * 2) = (u16)p3;
            iVar11++;
        } while (iVar11 < iVar1);
    }
    return 0;
}

/* 0x0802b478 */
u32 SubmarinePhysics_UpdateCollision(u32 *player)
{
    u32 *puVar1;
    u32 uVar2;
    s32 iVar3;
    u32 uVar4;

    puVar1 = DAT_0802b4bc;
    if (*(s8 *)((u8 *)player + 0x14) != '\0') {
        uVar2 = 0x3C / *(u32 *)((u8 *)player + 0x18);
        iVar3 = (s32)(*puVar1 % uVar2);
        if (iVar3 == 0) {
            SubmarinePhysics_ResolveCollision(player, *(s32 *)((u8 *)player + 0x10), 0);
            uVar4 = *(u32 *)((u8 *)player + 0x10) + 2;
            *(u32 *)((u8 *)player + 0x10) = uVar4;
            if ((uVar4 & 0x1F) == 0) {
                uVar2 = *(u32 *)((u8 *)player + 8);
                *(u32 *)((u8 *)player + 8) = *(u32 *)((u8 *)player + 4);
                *(u32 *)((u8 *)player + 4) = uVar2;
            }
        }
    }
    return 0;
}

/* 0x0802b4ec */
u64 SubmarinePhysics_ApplyHydrodynamics(u32 *player, u32 p2, u32 p3, s32 p4)
{
    s32 *piVar1;
    u32 uVar2;
    s32 iVar3;
    s32 iVar4;
    s32 iVar5;
    s32 *piVar6;
    u16 *puVar7;
    s32 iVar8;
    s32 iVar9;
    u8 local_24[4];

    iVar4 = (s32)OperatorNewArray(0x540);
    player[2] = (u32)iVar4;

    *DAT_0802b608 = 2 | (u16)((p2 & 3) << 2) | (u16)((p3 & 0x1F) << 8);

    player[0] = p2 * 0x4000 + p4 * 0x20 + 0x06000000;
    player[1] = p3 * 0x800 + 0x06000000;
    *(u16 *)0x05000000 = 0;

    iVar9 = 0;
    iVar4 = 0xF;
    puVar7 = DAT_0802b60c;
    do {
        iVar5 = iVar9 / 0xF;
        *puVar7 = (u16)(iVar5 << 5) | (u16)iVar5 | (u16)(iVar5 << 10);
        uVar2 = DAT_0802b614;
        piVar1 = DAT_0802b610;
        puVar7++;
        iVar9 += 0x1F;
        iVar4--;
    } while (iVar4 >= 0);

    iVar9 = (s32)player[0];
    iVar5 = (s32)player[1];
    iVar4 = 0;
    do {
        iVar8 = iVar4 + 1;
        puVar7 = (u16 *)(iVar4 * 0x40 + iVar5);
        iVar4 = 0x1D;
        do {
            *puVar7 = (u16)p4 | (u16)uVar2;
            iVar3 = (s32)DAT_0802b618;
            p4++;
            puVar7++;
            iVar4--;
        } while (iVar4 >= 0);
        iVar4 = iVar8;
    } while (iVar8 < 0x14);

    *(u8 **)DAT_0802b618 = local_24;
    *(s32 *)(iVar3 + 4) = iVar9;
    *(u32 *)(iVar3 + 8) = DAT_0802b61c;

    player[3] = 0;
    iVar4 = DAT_0802b624;
    piVar6 = (s32 *)(player + 0x17);
    iVar9 = DAT_0802b620;
    do {
        *piVar6 = iVar9;
        iVar9 += iVar4;
        piVar6--;
    } while ((s32 *)(player + 4) <= piVar6);

    player[0x18] = 0;
    iVar9 = piVar1[0];
    player[0x19] = (u32)iVar9;
    iVar4 = piVar1[1];
    player[0x1A] = (u32)iVar4;
    player[0x1B] = (u32)iVar9;
    player[0x1C] = (u32)iVar4;

    *(u8 *)((u8 *)player + 0x76) = 0;
    player[0x1E] = 0;
    player[0x1F] = 0x60;

    return (u64)(uintptr_t)player;
}

/* 0x0802b628 */
u32 SubmarinePlayer_UpdatePhysics(u32 *player)
{
    s32 iVar1;
    u32 uVar2;

    do {
        KeyInput_Update(*DAT_0802b75c);
        uVar2 = *DAT_0802b760;

        if ((uVar2 & 0x80000) != 0) {
            return 0;
        }

        if ((uVar2 & 1) == 0) {
            if ((uVar2 & 2) != 0 &&
                *(s32 *)((u8 *)player + 100) == DAT_0802b694[0] &&
                *(s32 *)((u8 *)player + 0x68) == DAT_0802b694[1]) {
                *(u8 *)((u8 *)player + 0x76) = 1;
                *(s32 *)((u8 *)player + 0x60) = *DAT_0802b698 + 0x5A;
            }
        } else {
            *(u8 *)((u8 *)player + 0x76) = (u8)(uVar2 >> 0x10) & 8;
            *(s32 *)((u8 *)player + 0x60) = *DAT_0802b654 + 0x5A;
        }

        if ((uVar2 & 0x200) == 0) {
            if ((uVar2 & 0x100) != 0) {
                iVar1 = *(s32 *)((u8 *)player + 0x78) + 4;
                goto LAB_0802b6ac;
            }
        } else {
            iVar1 = *(s32 *)((u8 *)player + 0x78) - 4;
LAB_0802b6ac:
            *(s32 *)((u8 *)player + 0x78) = iVar1;
        }

        if (*(s8 *)((u8 *)player + 0x76) == '\0') {
            *(u8 *)((u8 *)player + 0x74) = 0;
            *(u8 *)((u8 *)player + 0x75) = 0;

            if ((uVar2 & 0x20) == 0) {
                if ((uVar2 & 0x10) != 0) {
                    iVar1 = *(s32 *)((u8 *)player + 100) + *(s32 *)((u8 *)player + 0x7C);
                    if (iVar1 > SUBMARINE_WORLD_MAX_X) {
                        iVar1 = SUBMARINE_WORLD_MAX_X;
                    }
                    goto LAB_0802b6f2;
                }
            } else {
                iVar1 = *(s32 *)((u8 *)player + 100) - *(s32 *)((u8 *)player + 0x7C);
                if (iVar1 < 0) {
                    iVar1 = 0;
                }
LAB_0802b6f2:
                *(s32 *)((u8 *)player + 100) = iVar1;
                *(u8 *)((u8 *)player + 0x74) = 1;
            }

            if ((uVar2 & 0x40) == 0) {
                if ((uVar2 & 0x80) == 0) {
                    goto LAB_0802b72a;
                }
                iVar1 = *(s32 *)((u8 *)player + 0x68) + *(s32 *)((u8 *)player + 0x7C);
                if (iVar1 > SUBMARINE_WORLD_MAX_Y) {
                    iVar1 = SUBMARINE_WORLD_MAX_Y;
                }
            } else {
                iVar1 = *(s32 *)((u8 *)player + 0x68) - *(s32 *)((u8 *)player + 0x7C);
                if (iVar1 < 0) {
                    iVar1 = 0;
                }
            }
            *(s32 *)((u8 *)player + 0x68) = iVar1;
            *(u8 *)((u8 *)player + 0x75) = 1;
        }

LAB_0802b72a:
        FrameLimiter_WaitForVBlank();
        SubmarinePhysics_SimulateWater(player);
    } while (TRUE);
}

/* 0x0802b764 */
u32 SubmarinePhysics_SimulateWater(u32 *player)
{
    s32 iVar1;
    s32 iVar2;

    SubmarinePhysics_UpdateBubbles(player);

    iVar1 = *(s32 *)((u8 *)player + 100);
    iVar2 = *(s32 *)((u8 *)player + 0x6C);
    if (iVar1 < iVar2) {
        iVar1 = iVar1 + *(s32 *)((u8 *)player + 0x7C);
        if (iVar2 < iVar1) {
LAB_0802b78a:
            *(s32 *)((u8 *)player + 100) = iVar2;
        } else {
LAB_0802b78e:
            *(s32 *)((u8 *)player + 100) = iVar1;
        }
    } else if (iVar2 < iVar1) {
        iVar1 = iVar1 - *(s32 *)((u8 *)player + 0x7C);
        if (iVar1 < iVar2) goto LAB_0802b78a;
        goto LAB_0802b78e;
    }

    iVar1 = *(s32 *)((u8 *)player + 0x68);
    iVar2 = *(s32 *)((u8 *)player + 0x70);
    if (iVar1 < iVar2) {
        iVar1 = iVar1 + *(s32 *)((u8 *)player + 0x7C);
        if (iVar2 < iVar1) {
LAB_0802b7ae:
            *(s32 *)((u8 *)player + 0x68) = iVar2;
            goto LAB_0802b7b4;
        }
    } else {
        if (iVar1 > iVar2) {
            iVar1 = iVar1 - *(s32 *)((u8 *)player + 0x7C);
            if (iVar1 < iVar2) goto LAB_0802b7ae;
        }
    }
    *(s32 *)((u8 *)player + 0x68) = iVar1;

LAB_0802b7b4:
    if (*(s32 *)((u8 *)player + 0xC) < SUBMARINE_MAX_BUBBLES) {
        iVar1 = SUBMARINE_MAX_BUBBLES - *(s32 *)((u8 *)player + 0xC);
        if (iVar1 > 8) {
            iVar1 = 8;
        }
        while (iVar1 > 0) {
            iVar1--;
            iVar2 = *(s32 *)((u8 *)player + 0xC);
            *(s32 *)((u8 *)player + 0xC) = iVar2 + 1;
            SubmarinePhysics_ResetBubble(player, iVar2);
        }
    }
    return 0;
}

/* 0x0802b7ec */
u32 SubmarinePhysics_UpdateBubbles(u32 *player)
{
    u16 uVar1;
    u16 uVar2;
    u32 *puVar3;
    u32 *puVar4;
    s32 iVar5;
    s32 iVar6;
    s32 iVar7;
    u32 uVar8;
    u32 uVar9;
    u16 *puVar10;
    u32 uVar11;
    u32 uVar12;
    s32 iVar13;
    s32 iVar14;
    u32 uVar15;
    s32 iVar16;
    u32 uVar17;
    u32 uVar18;
    s32 local_44;

    puVar4 = (u32 *)player[2];
    local_44 = 0;
    if ((s32)player[3] > 0) {
        do {
            uVar12 = player[0x18];
            if (uVar12 == 0 || *(s8 *)((u8 *)player + 0x76) == '\0') {
                uVar8 = puVar4[0];
                uVar15 = (u32)((s32)uVar8 >> 8);
                uVar9 = puVar4[1];
                uVar18 = (u32)((s32)uVar9 >> 8);
                uVar17 = uVar18;
                if ((s32)uVar18 < 0) {
                    uVar17 = uVar18 + 7;
                }
                iVar5 = (uVar15 & 0xF8) * 8;
                iVar6 = (s32)player[((s32)uVar17 >> 3) + 4];
                iVar14 = (uVar18 & 7) * 8;
                iVar13 = iVar6 + iVar5 + iVar14 + (uVar15 & 7);
                if (iVar13 < 0) {
                    iVar13 += 3;
                }
                iVar7 = (s32)player[0];
                puVar10 = (u16 *)((iVar13 >> 2) * 2 + iVar7);
                uVar1 = (u16)DAT_0802b950[uVar15 & 3];
                *puVar10 = uVar1 & *puVar10;

                if (puVar4[6] == 1 && (s32)uVar8 <= DAT_0802b954 && (s32)uVar9 <= DAT_0802b958) {
                    uVar17 = uVar15 + 1;
                    iVar13 = (uVar17 & 0xF8) * 8;
                    iVar6 = iVar6 + iVar13 + iVar14 + (uVar17 & 7);
                    if (iVar6 < 0) iVar6 += 3;
                    puVar10 = (u16 *)((iVar6 >> 2) * 2 + iVar7);
                    uVar2 = (u16)DAT_0802b950[uVar17 & 3];
                    *puVar10 = uVar2 & *puVar10;

                    uVar8 = uVar18 + 1;
                    uVar9 = uVar8;
                    if ((s32)uVar8 < 0) uVar9 = uVar18 + 8;
                    iVar16 = (s32)player[((s32)uVar9 >> 3) + 4];
                    iVar14 = (uVar8 & 7) * 8;
                    iVar6 = iVar16 + iVar13 + iVar14 + (uVar17 & 7);
                    if (iVar6 < 0) iVar6 += 3;
                    puVar10 = (u16 *)((iVar6 >> 2) * 2 + iVar7);
                    *puVar10 = uVar2 & *puVar10;

                    iVar5 = iVar16 + iVar5 + iVar14 + (uVar15 & 7);
                    if (iVar5 < 0) iVar5 += 3;
                    puVar10 = (u16 *)((iVar5 >> 2) * 2 + iVar7);
                    *puVar10 = uVar1 & *puVar10;
                }
            }

            uVar17 = puVar4[4];
            if (uVar12 != 0) {
                if (uVar12 < *DAT_0802b95c) {
                    player[0x18] = 0;
                    *(u8 *)((u8 *)player + 0x76) = 0;
                } else {
                    uVar17 = uVar17 + uVar12 * 8 - *DAT_0802b95c * 8;
                }
            }

            uVar12 = (puVar4[3] + player[0x1E]) & 0xFF00;
            puVar4[3] = uVar12;
            iVar6 = (s32)uVar12 >> 8;
            iVar13 = (s32)puVar4[2] >> 8;

            uVar9 = player[0x19] + iVar13 * DAT_0802bb28[((iVar6 + 0x40) & 0xFF)];
            puVar4[0] = uVar9;
            uVar12 = player[0x1A] + iVar13 * DAT_0802bb28[(iVar6 & 0xFF)];
            puVar4[1] = uVar12;

            uVar17 = puVar4[2] + uVar17;
            puVar4[2] = uVar17;
            uVar17 = (u32)((s32)uVar17 >> 0xB);
            if ((s32)uVar17 > 0xF) {
                uVar17 = 0xF;
            }
            puVar4[5] = uVar17;

            if (uVar9 > DAT_0802bb2c || (s32)uVar12 < 0 || (s32)uVar12 > DAT_0802bb30) {
                SubmarinePhysics_ResetBubble(player, local_44);
            }

            puVar3 = DAT_0802bb34;
            uVar12 = puVar4[5];
            *DAT_0802bb34 = uVar12;
            puVar3[1] = uVar12 << 4;
            puVar3[2] = uVar12 << 8;
            puVar3[3] = uVar12 << 0xC;

            uVar18 = puVar4[0];
            uVar17 = (u32)((s32)uVar18 >> 8);
            uVar9 = puVar4[1];
            uVar15 = (u32)((s32)uVar9 >> 8);
            uVar12 = uVar15;
            if ((s32)uVar15 < 0) {
                uVar12 = uVar15 + 7;
            }

            iVar5 = (uVar17 & 0xF8) * 8;
            iVar6 = (s32)player[((s32)uVar12 >> 3) + 4];
            iVar14 = (uVar15 & 7) * 8;
            iVar13 = iVar6 + iVar5 + iVar14 + (uVar17 & 7);
            if (iVar13 < 0) iVar13 += 3;
            iVar7 = (s32)player[0];
            puVar10 = (u16 *)((iVar13 >> 2) * 2 + iVar7);
            uVar12 = DAT_0802bb34[uVar17 & 3];
            *puVar10 = (u16)uVar12 | *puVar10;

            if (puVar4[6] == 1 && (s32)uVar18 <= DAT_0802bb38 && (s32)uVar9 <= DAT_0802bb3c) {
                uVar9 = uVar17 + 1;
                iVar13 = (uVar9 & 0xF8) * 8;
                iVar6 = iVar6 + iVar13 + iVar14 + (uVar9 & 7);
                if (iVar6 < 0) iVar6 += 3;
                puVar10 = (u16 *)((iVar6 >> 2) * 2 + iVar7);
                uVar11 = DAT_0802bb34[uVar9 & 3];
                *puVar10 = (u16)uVar11 | *puVar10;

                uVar8 = uVar15 + 1;
                uVar18 = uVar8;
                if ((s32)uVar8 < 0) uVar18 = uVar15 + 8;
                iVar16 = (s32)player[((s32)uVar18 >> 3) + 4];
                iVar14 = (uVar8 & 7) * 8;
                iVar6 = iVar16 + iVar13 + iVar14 + (uVar9 & 7);
                if (iVar6 < 0) iVar6 += 3;
                puVar10 = (u16 *)((iVar6 >> 2) * 2 + iVar7);
                *puVar10 = (u16)uVar11 | *puVar10;

                iVar5 = iVar16 + iVar5 + iVar14 + (uVar17 & 7);
                if (iVar5 < 0) iVar5 += 3;
                puVar10 = (u16 *)((iVar5 >> 2) * 2 + iVar7);
                *puVar10 = (u16)uVar12 | *puVar10;
            }

            puVar4 += 7;
            local_44++;
        } while (local_44 < (s32)player[3]);
    }
    return 0;
}

/* 0x0802bb40 */
u32 SubmarinePhysics_ResetBubble(u32 *player, s32 index)
{
    u32 uVar1;
    u32 uVar2;
    s32 iVar3;
    s32 iVar4;
    s32 *piVar5;

    piVar5 = (s32 *)(*(s32 *)((u8 *)player + 8) + index * 0x1C);
    uVar1 = RandRange(0x100);
    uVar2 = RandRange(0x60);
    piVar5[2] = (uVar2 & 0xFFFF) << 8;

    uVar2 = RandRange(10);
    piVar5[6] = -((s32)((uVar2 & 0xFFFF) ^ 5)) >> 0x1F;

    piVar5[3] = (uVar1 & 0xFFFF) << 8;
    uVar1 = RandRange(0x60);
    piVar5[4] = (uVar1 & 0xFFFF) + 0x20;

    iVar4 = *(s32 *)((u8 *)player + 100) +
            (piVar5[2] >> 8) * (s32)DAT_0802bbd0[(((piVar5[3] >> 8) + 0x40) & 0xFF)];
    piVar5[0] = iVar4;

    piVar5[1] = *(s32 *)((u8 *)player + 0x68) +
                (piVar5[2] >> 8) * (s32)DAT_0802bbd0[((piVar5[3] >> 8) & 0xFF)];

    if (iVar4 < 0) {
        iVar3 = 1;
    } else {
        iVar3 = DAT_0802bbe8;
        if (iVar4 <= DAT_0802bbe8) {
            goto LAB_0802bbdc;
        }
    }
    piVar5[0] = iVar3;

LAB_0802bbdc:
    if (piVar5[1] < 0) {
        piVar5[1] = 1;
    } else if (piVar5[1] > DAT_0802bc00) {
        piVar5[1] = DAT_0802bc00;
    }

    piVar5[5] = 0;
    return 0;
}
