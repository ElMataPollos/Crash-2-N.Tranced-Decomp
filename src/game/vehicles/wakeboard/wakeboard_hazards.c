/*
 * src/game/vehicles/wakeboard/wakeboard_hazards.c
 *
 * Peligros y Obstáculos Acuáticos de Wakeboard (Río Nilo)
 * Tiburón del Nilo, Mina de Contacto Flotante y Boya de Señalización
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Motor Vicarious Visions (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x08040e08: WakeboardShark_Init
 *   - 0x08041f88: WakeboardMine_Update
 *   - 0x0804205c: WakeboardShark_Update
 *   - 0x080427d4: WakeboardMine_Init
 *   - 0x08042800: WakeboardBuoy_Init
 *   - 0x080437e0: WakeboardBuoy_Update
 *   - 0x08043834: WakeboardHazards_CheckCollision
 */

#include "game/vehicles/wakeboard.h"
#include "engine/util/math_util.h"
#include "engine/util/rand.h"
#include "globals.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void FUN_0801b498(void);
extern void FUN_0801b478(s32 param, u32 kind);
extern u32  FUN_08009244(u32 a, u32 b, u32 c, u32 d);
extern u32  FUN_08007d80(u32 ctx, u32 id);
extern void FUN_0800962c(s32 entity);
extern void FUN_08009620(s32 entity);
extern void FUN_0800956c(s32 entity, u32 param);
extern void FUN_08009d00(u32 ctx, u32 obj);
extern void FUN_08007f24(s32 entity);
extern void FUN_0800e84c(s32 *param);
extern s32  FUN_08025850(u32 ctx, u32 a, u32 b, s32 c, s32 d, u32 e);
extern u16  FUN_0805afd4(u32 val);
extern s32  __divsi3(s32 a, s32 b);
extern void FUN_08047978(s32 target, s32 a, u8 b, u8 c, s32 d);
extern u32  FUN_08022bf8(u32 ctx);
extern void FUN_08025d24(u32 a, u32 b, s32 c, u32 d, u32 e);

#define DAT_08040f2c 0x08040f2c
#define DAT_08040f30 0x08040f30
#define DAT_08040f34 (*((u32 * const *)0x08040f34))
#define DAT_08040f38 (*((u32 * const *)0x08040f38))

#define DAT_08041fcc (*((u32 * const *)0x08041fcc))
#define DAT_08041fd0 (*((s32 * const *)0x08041fd0))
#define DAT_08041fd4 ((u8 * const)0x08041fd4)
#define DAT_0804201c ((u8 * const)0x0804201c)
#define DAT_08042020 ((u8 * const)0x08042020)
#define DAT_08042058 ((u8 * const)0x08042058)

#define DAT_08042190 (*((u32 * const *)0x08042190))
#define DAT_08042194 (*((s32 * const *)0x08042194))
#define DAT_08042198 (*((u32 * const *)0x08042198))
#define DAT_080421d0 (*((s32 * const *)0x080421d0))

#define DAT_080427fc 0x080427fc
#define DAT_08042870 0x08042870
#define DAT_08042874 (*((s32 * const *)0x08042874))
#define DAT_08042878 (*((u32 * const *)0x08042878))
#define DAT_08043830 (*((u32 * const *)0x08043830))

/* =========================================================================
 * 1. Inicialización y Rutinas del Tiburón Vicioso 1:1
 * ========================================================================= */

/* 0x08040e08: WakeboardShark_Init */
u32 WakeboardShark_Init(s32 param_1)
{
    u32 *puVar1;
    u32 uVar2;
    u8 *pbVar3;
    s32 iVar4;

    FUN_0801b498();
    *(u32 *)(param_1 + 0xc) = DAT_08040f2c;
    *(u32 *)(param_1 + 0x1c) = 0;
    *(u32 *)(param_1 + 8) = 0;
    *(u32 *)(param_1 + 0x20) = 0;
    *(u32 *)(param_1 + 0x34) = 0;
    *(u32 *)(param_1 + 0x24) = 0;
    *(u32 *)(param_1 + 0x48) = 0;
    *(u32 *)(param_1 + 0x4c) = 0;
    FUN_0801b478(param_1, 5);

    uVar2 = FUN_08009244(DAT_08040f30, 0, 0, 0);
    *(u32 *)(param_1 + 0x38) = uVar2;
    uVar2 = FUN_08007d80(*DAT_08040f34, 0x2c);
    iVar4 = *(s32 *)(param_1 + 0x38);
    *(u32 *)(iVar4 + 0x2c) = uVar2;
    *(u8 *)(iVar4 + 0x40) = 0;
    FUN_0800962c(iVar4);
    FUN_08009620(iVar4);
    FUN_0800956c(iVar4, 0);

    *(u8 *)(*(s32 *)(param_1 + 0x38) + 0x18) |= 0x10;
    pbVar3 = (u8 *)(*(s32 *)(param_1 + 0x38) + 0x34);
    *pbVar3 = (*pbVar3 & 0xfc) | 1;
    *(u8 *)(*(s32 *)(param_1 + 0x38) + 0x18) &= 0x7f;
    *(u8 *)(*(s32 *)(param_1 + 0x38) + 0x18) &= 0xfb;
    *(u8 *)(*(s32 *)(param_1 + 0x38) + 0x18) &= 0xfd;

    puVar1 = (u32 *)DAT_08040f38;
    FUN_08009d00(*DAT_08040f38, *(u32 *)(param_1 + 0x38));

    uVar2 = FUN_08009244(DAT_08040f30, 0, 0, 0);
    *(u32 *)(param_1 + 0x3c) = uVar2;
    uVar2 = FUN_08007d80(*DAT_08040f34, 0x2c);
    iVar4 = *(s32 *)(param_1 + 0x3c);
    *(u32 *)(iVar4 + 0x2c) = uVar2;
    *(u8 *)(iVar4 + 0x18) |= 0x10;
    *(u8 *)(*(s32 *)(param_1 + 0x3c) + 0x19) |= 4;
    pbVar3 = (u8 *)(*(s32 *)(param_1 + 0x3c) + 0x34);
    *pbVar3 = (*pbVar3 & 0xfc) | 1;
    *(u8 *)(*(s32 *)(param_1 + 0x3c) + 0x18) &= 0x7f;
    *(u8 *)(*(s32 *)(param_1 + 0x3c) + 0x18) &= 0xfb;
    *(u8 *)(*(s32 *)(param_1 + 0x3c) + 0x18) &= 0xfd;
    FUN_08009d00(*puVar1, *(u32 *)(param_1 + 0x3c));

    return (u32)param_1;
}

/* 0x0804205c: WakeboardShark_Update */
u32 WakeboardShark_Update(s32 *param_1)
{
    s32 *piVar1;
    u16 uVar2;
    u32 uVar3;
    u32 uVar4;
    s32 iVar5;
    u32 uVar6;
    s32 iVar7;
    s32 iVar8;
    s32 iVar9;
    s32 iVar10;
    u8 local_28[4];
    u8 *local_24;

    piVar1 = (s32 *)DAT_08042194;
    if ((*DAT_08042190 & 0xfffffffe) == *DAT_08042190) {
        local_24 = local_28;
        iVar10 = 9;
        do {
            uVar3 = (u32)RandRange((s32)((*(u32 *)(*(s32 *)(*piVar1 + 0x10) + 0x10) & 0xffffff) - 0x8c));
            iVar9 = (s32)((uVar3 & 0xffff) + 0x46);
            uVar3 = (u32)RandRange((s32)((*(u32 *)(*(s32 *)(*piVar1 + 0x10) + 0x14) & 0xffffff) - 0x8c));
            iVar8 = (s32)((uVar3 & 0xffff) + 0x46);
            uVar4 = *DAT_08042198;
            *local_24 = 1;
            iVar5 = FUN_08025850(uVar4, 2, 0, iVar9, iVar8, 0);
            *(u8 *)(iVar5 + 0x18) &= 0x79;
            *(u8 *)(iVar5 + 10) = 1;
            *(u32 *)(*(s32 *)(iVar5 + 100) + 0x10) |= 1;

            uVar3 = (u32)RandRange(0x300);
            uVar6 = (u32)RandRange((s32)(*(u32 *)(*(s32 *)(*piVar1 + 0x10) + 0x10) & 0xffffff));
            iVar9 = (s32)((uVar6 & 0xffff) - (u32)iVar9);
            uVar6 = (u32)RandRange((s32)(*(u32 *)(*(s32 *)(*piVar1 + 0x10) + 0x14) & 0xffffff));
            iVar8 = (s32)((uVar6 & 0xffff) - (u32)iVar8);
            uVar2 = FUN_0805afd4((u32)(iVar9 * iVar9 + iVar8 * iVar8));
            iVar7 = __divsi3((s32)((uVar3 & 0xffff) + 0x100), (s32)uVar2);
            if (iVar7 < 1) {
                iVar7 = 1;
            }
            iVar9 = iVar7 * iVar9;
            iVar7 = iVar7 * iVar8;
            *(s32 *)(iVar5 + 0x80) = iVar9;
            *(s32 *)(iVar5 + 0x68) = iVar9;
            *(u32 *)(iVar5 + 0x6c) = 1;
            *(s32 *)(iVar5 + 0x70) = iVar9;
            *(s32 *)(iVar5 + 0x84) = iVar7;
            *(s32 *)(iVar5 + 0x74) = iVar7;
            *(u32 *)(iVar5 + 0x78) = 1;
            *(s32 *)(iVar5 + 0x7c) = iVar7;
            iVar10--;
        } while (iVar10 >= 0);
    } else {
        FUN_08047978(*DAT_080421d0 + (s32)*(s16 *)(*(s32 *)(*DAT_080421d0 + 0x24) + 0x88), 0, 0x21,
                     *(u8 *)(*param_1 + 0x30), *param_1);
    }
    return 0;
}

/* =========================================================================
 * 2. Inicialización y Rutinas de Mina Flotante 1:1
 * ========================================================================= */

/* 0x080427d4: WakeboardMine_Init */
u32 WakeboardMine_Init(s32 param_1)
{
    FUN_0801b498();
    *(u32 *)(param_1 + 0xc) = DAT_080427fc;
    *(u32 *)(param_1 + 0x24) = 0;
    *(u32 *)(param_1 + 0x28) = 0;
    FUN_0801b478(param_1, 4);
    *(u32 *)(param_1 + 0x34) = 0;
    *(u32 *)(param_1 + 0x38) = 1;

    return (u32)param_1;
}

/* 0x08041f88: WakeboardMine_Update */
u32 WakeboardMine_Update(s32 *param_1)
{
    s32 *piVar1;
    s32 iVar2;
    s32 iVar3;
    s32 *piVar4;
    u32 uVar5;
    s32 iVar6;

    if ((u32)param_1[6] <= *DAT_08041fcc) {
        FUN_08007f24(*param_1);
    }
    piVar1 = (s32 *)DAT_08041fd0;
    piVar4 = (s32 *)*param_1;
    if (*piVar4 >> 8 < *(s32 *)*DAT_08041fd0 >> 8) {
        *(u8 *)(piVar4 + 0xd) &= 0xef;
        iVar2 = *param_1;
        uVar5 = *(u32 *)(DAT_08041fd4 + 4);
        iVar3 = *(s32 *)(DAT_08041fd4 + 8);
        *(u32 *)(iVar2 + 0x68) = 0;
        *(u32 *)(iVar2 + 0x6c) = uVar5;
        *(s32 *)(iVar2 + 0x70) = iVar3;
    } else if (*(s32 *)*DAT_08041fd0 >> 8 < *piVar4 >> 8) {
        *(u8 *)(piVar4 + 0xd) = (u8)((*(u8 *)(piVar4 + 0xd) & 0xef) | 0x10);
        iVar3 = -*(s32 *)(DAT_0804201c + 8);
        iVar2 = *param_1;
        uVar5 = *(u32 *)(DAT_0804201c + 4);
        *(u32 *)(iVar2 + 0x68) = 0;
        *(u32 *)(iVar2 + 0x6c) = uVar5;
        *(s32 *)(iVar2 + 0x70) = iVar3;
    }

    iVar2 = *param_1;
    iVar6 = *(s32 *)(iVar2 + 4) >> 8;
    iVar3 = *(s32 *)(*piVar1 + 4) >> 8;
    if (iVar6 < iVar3) {
        uVar5 = *(u32 *)(DAT_08042020 + 4);
        iVar3 = *(s32 *)(DAT_08042020 + 8);
    } else {
        if (iVar6 > iVar3) {
            iVar3 = -*(s32 *)(DAT_08042058 + 8);
            uVar5 = *(u32 *)(DAT_08042058 + 4);
        } else {
            goto LAB_08042038;
        }
    }
    *(u32 *)(iVar2 + 0x74) = 0;
    *(u32 *)(iVar2 + 0x78) = uVar5;
    *(s32 *)(iVar2 + 0x7c) = iVar3;

LAB_08042038:
    if (((*(u8 *)(iVar2 + 0x18) >> 3) & 1) != 0) {
        WakeboardShark_Update(param_1);
    }
    FUN_0800e84c(param_1);
    return 0;
}

/* =========================================================================
 * 3. Inicialización y Rutinas de Boya Fluvial 1:1
 * ========================================================================= */

/* 0x08042800: WakeboardBuoy_Init */
u32 WakeboardBuoy_Init(s32 param_1)
{
    u32 uVar1;
    s32 iVar2;

    FUN_0801b498();
    *(u32 *)(param_1 + 0xc) = DAT_08042870;
    *(u32 *)(param_1 + 0x4c) = 0;
    *(u32 *)(param_1 + 0x80) = 0x2c00;
    *(u8 *)(param_1 + 0x88) = 0;
    *(u8 *)(param_1 + 0x85) = 0;
    *(u32 *)(param_1 + 100) = 0;
    *(u32 *)(param_1 + 0x68) = 0;
    *(u32 *)(param_1 + 0x58) = 0;
    *(u32 *)(param_1 + 0x44) = 1;
    *(u8 *)(param_1 + 0x86) = 0;
    *(u8 *)(param_1 + 0x87) = 0;
    *(s32 *)(param_1 + 0x74) = *DAT_08042874 + 0x78;
    *(u32 *)(param_1 + 0x78) = 0;
    *(u32 *)(param_1 + 0x7c) = 0;
    *(u8 *)(param_1 + 0x84) = 0;

    uVar1 = FUN_08022bf8(*DAT_08042878);
    *(u32 *)(param_1 + 0x48) = uVar1;
    iVar2 = RandRange(3);
    *(u32 *)(param_1 + 0x40) = (u32)(iVar2 & 0xffff);
    FUN_0801b478(param_1, 3);

    return (u32)param_1;
}

/* 0x080437e0: WakeboardBuoy_Update */
u32 WakeboardBuoy_Update(s32 *param_1)
{
    s32 iVar1;

    iVar1 = *param_1;
    if ((*(u8 *)(iVar1 + 0x40) == 3) && (*(u8 *)(iVar1 + 0x4c) != 0)) {
        *(u8 *)(iVar1 + 0x40) = 5;
        FUN_0800962c(iVar1);
        FUN_08009620(iVar1);
        FUN_0800956c(iVar1, 0);
        FUN_08025d24(*DAT_08043830, 1, *param_1, 9, 0);
    }
    return 0;
}

/* =========================================================================
 * 4. Colisiones de Peligros y Obstáculos 1:1
 * ========================================================================= */

/* 0x08043834: WakeboardHazards_CheckCollision */
void WakeboardHazards_CheckCollision(s32 *param_1)
{
    s32 iVar1;

    iVar1 = *param_1;
    *(u32 *)(iVar1 + 0x80) = 0;
    *(u32 *)(iVar1 + 0x68) = 0;
    *(u32 *)(iVar1 + 0x6c) = 0x10;
    *(u32 *)(iVar1 + 0x70) = 0;
}
