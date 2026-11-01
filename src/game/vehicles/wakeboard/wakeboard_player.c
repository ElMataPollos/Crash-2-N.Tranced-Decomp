/*
 * src/game/vehicles/wakeboard/wakeboard_player.c
 *
 * Controlador de Jugador en Wakeboard (Río Nilo)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Motor Vicarious Visions (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x08040c08: Wakeboard_Init
 *   - 0x0804287c: Wakeboard_DispatchAction
 *   - 0x080436c8: Wakeboard_ResetState
 *   - 0x08043714: Wakeboard_GetLateralSpeed
 *   - 0x08043740: Wakeboard_GetTrickFrame
 *   - 0x08043848: Wakeboard_CutTurn
 *   - 0x080438d0: Wakeboard_Hurt
 *   - 0x08043a20: Wakeboard_HandleInput
 *   - 0x08043b08: Wakeboard_RampJump
 *   - 0x08043bc0: Wakeboard_LevelLoop
 *   - 0x08043c70: Wakeboard_Draw
 *   - 0x08043ef0: Wakeboard_Update
 *   - 0x08043f2c: Wakeboard_Destroy
 *   - 0x08043f70: Wakeboard_Cleanup
 *   - 0x08043ff8: Wakeboard_GetLevelEntry
 */

#include "game/vehicles/wakeboard.h"
#include "engine/sys/display.h"
#include "engine/sys/memory.h"
#include "engine/gfx/fade.h"
#include "globals.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void *FUN_080273ec(u32 size);
extern void  FUN_080273e0(u32 ptr);
extern void *FUN_0802744c(u32 ptr);
extern void  FUN_0800add0(void);
extern void  FUN_080408fc(void *self);
extern void  FUN_0805b4b0(s32 a, s32 b, s32 c);
extern s32   FUN_08047a3c(s32 a, s32 b);
extern void  Display_CommitBlendRegs(void);
extern u32   FUN_08001b7c(u32 a);
extern void  FUN_08001c1c(u32 a, u32 b);
extern void *FUN_0804400c(u32 a);
extern u32   FUN_08043fc8(s32 a);
extern u8    FUN_08044018(s32 a);
extern void  FUN_0805afa8(u32 *a, u32 b, u32 c);
extern u32   FUN_08007ca8(void);
extern void  FUN_08007a68(u32 a, u16 b, u32 c);
extern void  FUN_08029390(u32 a, u32 b);
extern u32   FUN_080388e0(void);
extern void  FUN_0803839c(u32 a, u32 b, u32 c, u32 d);
extern u8    FUN_0804403c(u32 a);
extern u8    FUN_080386f8(u32 a);
extern void  BrightnessFade_IsActive(u8 a, u32 b, u32 c);
extern void  FUN_08007488(u32 a);
extern void  FUN_08007670(u32 a);
extern void  FUN_0800763c(u32 a, u32 b);
extern void  FUN_08007440(u32 a);
extern void  FrameLimiter_WaitForVBlank(void);
extern void  Display_CommitDispcnt(void);
extern void  FUN_080074a4(u32 a);
extern void  FUN_08007b8c(u32 a);
extern void  FUN_08007ae4(u32 a);
extern void  FUN_08007514(void);
extern u8    FUN_08038810(void);
extern void  FUN_0803879c(u32 a, void *b, u32 c, u32 d);
extern void  FUN_080384d4(u32 a);
extern void  FUN_080386dc(void);
extern void  FUN_080386ac(void);
extern u8    FUN_080386ec(void);
extern void  FUN_08038840(u32 a);
extern void  FUN_08038894(s32 a, u32 b);
extern u32   FUN_0804402c(u32 a);

#define DAT_08040c68 0x08040c68
#define DAT_0804289c 0x0804289c

#define DAT_080436f0 (*((s32 * const *)0x080436f0))
#define DAT_080436f4 (*((u32 * const *)0x080436f4))
#define DAT_08043868 (*((s32 * const *)0x08043868))
#define DAT_0804390c (*((u32 * const *)0x0804390c))

#define DAT_08043a58 (*((u16 * const *)0x08043a58))
#define DAT_08043a5c ((u32 * const)0x08043a5c)
#define DAT_08043a60 (*((u32 * const *)0x08043a60))
#define DAT_08043af4 (*((u32 * const *)0x08043af4))
#define DAT_08043af8 (*((u16 * const *)0x08043af8))
#define DAT_08043afc ((u32 * const)0x08043afc)
#define DAT_08043b00 (*((u32 * const *)0x08043b00))
#define DAT_08043b04 ((u16 * const)0x08043b04)

#define DAT_08043b74 0x08043b74
#define DAT_08043b78 (*((u32 * const *)0x08043b78))
#define DAT_08043b7c 0x08043b7c
#define DAT_08043b80 ((u8 * const)0x08043b80)
#define DAT_08043b84 (*((u32 * const *)0x08043b84))
#define DAT_08043b88 0x08043b88
#define DAT_08043bbc (*((u32 * const *)0x08043bbc))
#define DAT_08043bd8 (*((u32 * const *)0x08043bd8))

#define DAT_08043d8c (*((u32 * const *)0x08043d8c))
#define DAT_08043d90 (*((u32 * const *)0x08043d90))
#define DAT_08043d94 (*((u16 * const *)0x08043d94))
#define DAT_08043d98 0x08043d98
#define DAT_08043d9c (*((u32 * const *)0x08043d9c))
#define DAT_08043da0 (*((u32 * const *)0x08043da0))
#define DAT_08043da4 (*((u8 * const *)0x08043da4))
#define DAT_08043f28 (*((u32 * const *)0x08043f28))
#define DAT_08044008 0x08044008

/* =========================================================================
 * 1. Inicialización y Entrada de Nivel 1:1
 * ========================================================================= */

/* 0x08043ff8: Wakeboard_GetLevelEntry */
s32 Wakeboard_GetLevelEntry(s32 param_1)
{
    return param_1 * 0x24 + (s32)DAT_08044008;
}

/* 0x08040c08: Wakeboard_Init */
void *Wakeboard_Init(u16 param_1, u32 param_2, u32 param_3)
{
    s32 *piVar1;

    piVar1 = (s32 *)FUN_080273ec(0x198);
    FUN_0800add0();
    piVar1[9] = DAT_08040c68;
    FUN_080408fc(piVar1);
    piVar1[0x26] = 0;
    piVar1[0x27] = 0;
    piVar1[0x65] = 0;
    *(u16 *)(piVar1 + 2) = param_1;
    *piVar1 = (s32)((param_2 & 0xffff) << 8);
    piVar1[1] = (s32)((param_3 & 0xffff) << 8);

    return (void *)piVar1;
}

/* =========================================================================
 * 2. Dispatcher de Acciones y Jump Table 1:1
 * ========================================================================= */

/* 0x0804287c: Wakeboard_DispatchAction */
u32 Wakeboard_DispatchAction(u32 param_1, u32 param_2)
{
    typedef u32 (*ActionFunc)(void);
    ActionFunc *jumpTable;

    (void)param_1;
    if ((param_2 & 0xff) > 8) {
        return 0;
    }
    jumpTable = (ActionFunc *)DAT_0804289c;
    return jumpTable[param_2 & 0xff]();
}

/* 0x080436c8: Wakeboard_ResetState */
void Wakeboard_ResetState(s32 *param_1)
{
    s32 *piVar1;
    s32 iVar2;

    *(u8 *)((u8 *)param_1 + 0x85) = 0;
    piVar1 = (s32 *)DAT_080436f0;
    iVar2 = *piVar1;
    *(u32 *)(iVar2 + 0x14) = 1;
    FUN_0805b4b0(iVar2, 0, 0);
    *(u32 *)(*piVar1 + 0x10) = *DAT_080436f4;
}

/* 0x08043714: Wakeboard_GetLateralSpeed */
s32 Wakeboard_GetLateralSpeed(s32 *param_1)
{
    if (*(s32 *)((u8 *)param_1 + 0x44) == 1) {
        return 0xc0;
    }
    return 0x180;
}

/* 0x08043740: Wakeboard_GetTrickFrame */
s32 Wakeboard_GetTrickFrame(s32 *param_1)
{
    s32 iVar1;

    iVar1 = FUN_08047a3c(*(s32 *)((u8 *)param_1 + 0x40) + *(s32 *)((u8 *)param_1 + 0x44), 3);
    return iVar1 + 1;
}

/* 0x08043848: Wakeboard_CutTurn */
void Wakeboard_CutTurn(s32 *param_1)
{
    s32 iVar1;
    s32 iVar2;

    if (*(s32 *)(*(s32 *)DAT_08043868) - *(s32 *)(*(s32 *)param_1) < 1) {
        iVar1 = Wakeboard_GetLateralSpeed(param_1);
    } else {
        iVar1 = Wakeboard_GetLateralSpeed(param_1);
        iVar1 = -iVar1;
    }
    iVar2 = *param_1;
    *(u32 *)(iVar2 + 0x68) = 0;
    *(u32 *)(iVar2 + 0x6c) = 0x10;
    *(s32 *)(iVar2 + 0x70) = iVar1;
}

/* 0x080438d0: Wakeboard_Hurt */
void Wakeboard_Hurt(s32 *param_1)
{
    u8 cVar1;
    s32 iVar2;

    *(u8 *)(*param_1 + 0x18) |= 0x80;
    if (*DAT_0804390c <= (u32)param_1[0x16]) {
        return;
    }
    cVar1 = (u8)WakeboardPhysics_ResolveBoundary((u32 *)param_1);
    if (cVar1 == 0) {
        return;
    }
    WakeboardHazards_CheckCollision(param_1);
    iVar2 = param_1[0x11];
    if (iVar2 == 2) {
        iVar2 = 8;
    } else if (iVar2 < 3) {
        if (iVar2 != 1) goto LAB_08043922;
        iVar2 = 4;
    } else {
        if (iVar2 != 3) goto LAB_08043922;
        iVar2 = 0xc;
    }
    param_1[0x14] = iVar2;

LAB_08043922:
    param_1[0x13] = 0;
    Wakeboard_ResetState(param_1);
    Wakeboard_DispatchAction((u32)param_1, 2);
    Display_CommitBlendRegs();
}

/* 0x08043a20: Wakeboard_HandleInput */
void Wakeboard_HandleInput(u32 param_1, s32 param_2)
{
    u16 uVar1;
    u32 *puVar2;
    u16 *puVar3;
    u8 cVar4;
    u8 bVar5;
    u32 uVar6;
    s32 iVar7;
    s32 *piVar8;
    u32 uVar9;
    u32 uVar10;
    s32 iVar11;

    uVar1 = *DAT_08043a58;
    uVar9 = *DAT_08043a5c;
    uVar10 = DAT_08043a5c[1];
    uVar6 = FUN_08001b7c(*DAT_08043a60);
    bVar5 = 0;
    iVar11 = 0;

    do {
        piVar8 = (s32 *)FUN_0804400c(param_1);
        if (*piVar8 <= iVar11) {
            FUN_08001c1c(*DAT_08043af4, uVar6);
            *DAT_08043af8 = uVar1;
            puVar2 = (u32 *)DAT_08043afc;
            *DAT_08043afc = uVar9;
            puVar2[1] = uVar10;
            *DAT_08043b00 = 0;
            puVar3 = (u16 *)DAT_08043b04;
            *DAT_08043b04 = 0xff;
            puVar3[2] = 0x10;
            return;
        }
        if (bVar5 == 0) {
LAB_08043a86:
            iVar7 = (s32)FUN_0804400c(param_1);
            bVar5 = (u8)FUN_08043fc8(*(s32 *)(iVar7 + 4) + iVar11);
            bVar5 ^= 1;
        } else {
            if (param_2 != 0) {
                if (param_2 == 1) return;
                goto LAB_08043a86;
            }
            iVar7 = (s32)FUN_0804400c(param_1);
            cVar4 = FUN_08044018(*(s32 *)(iVar7 + 4) + iVar11);
            if (cVar4 == 0) goto LAB_08043a86;
        }
        iVar11++;
    } while (1);
}

/* 0x08043b08: Wakeboard_RampJump */
void Wakeboard_RampJump(s32 *param_1)
{
    u32 *puVar1;
    u32 uVar2;
    s32 iVar3;
    u32 local_14;

    local_14 = 0;
    FUN_0805afa8(&local_14, 0x6000000, DAT_08043b74);
    puVar1 = (u32 *)DAT_08043b78;
    *(u32 *)((u8 *)param_1 + 0x24) = *DAT_08043b78;
    FUN_080273ec(DAT_08043b7c);
    uVar2 = FUN_08007ca8();
    *puVar1 = uVar2;
    FUN_08007a68(uVar2, *(u16 *)(DAT_08043b80 + 0xe), *(u32 *)(DAT_08043b80 + 8));
    puVar1 = (u32 *)DAT_08043b84;
    FUN_08029390(*DAT_08043b84, 0);

    if (*(s32 *)((u8 *)param_1 + 8) == 0) {
        *(u32 *)((u8 *)param_1 + 0x28) = 0;
        uVar2 = *DAT_08043bbc;
    } else {
        FUN_080273ec(0x2c0);
        uVar2 = FUN_080388e0();
        *(u32 *)((u8 *)param_1 + 0x28) = uVar2;
        FUN_0803839c(uVar2, *(u32 *)((u8 *)param_1 + 8), DAT_08043b88, 0xf0);
        uVar2 = *puVar1;
    }
    *(u32 *)((u8 *)param_1 + 0x2c) = uVar2;
    *(u8 *)((u8 *)param_1 + 0x14) = 0;
    *(u8 *)((u8 *)param_1 + 0x15) = 1;
    iVar3 = Wakeboard_GetLevelEntry(*(s32 *)((u8 *)param_1 + 0xc));
    *(u8 *)((u8 *)param_1 + 0x1c) = (u8)((((-~*(u32 *)(iVar3 + 0x18)) >> 0x18) | (~*(u32 *)(iVar3 + 0x18) >> 0x18)) >> 7);
    *(u32 *)((u8 *)param_1 + 0x10) = 0;
    *(u32 *)((u8 *)param_1 + 0x18) = 0;
    *(u8 *)((u8 *)param_1 + 0x1d) = 1;
}

/* 0x08043bc0: Wakeboard_LevelLoop */
u32 Wakeboard_LevelLoop(s32 param_1)
{
    u8 cVar1;
    s32 iVar2;
    u32 uVar3;

    uVar3 = *DAT_08043bd8;
    iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
    FUN_08001c1c(uVar3, *(u32 *)(iVar2 + 8));

    while (*(u8 *)(param_1 + 0x14) == 0) {
        iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
        if (*(s32 *)(iVar2 + 0x10) != 0) {
            iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
            if (*(u32 *)(iVar2 + 0x10) <= *(u32 *)(param_1 + 0x10)) break;
        }
        Wakeboard_Draw(param_1);
        WakeboardPhysics_ApplyWaterDrag((u32 *)param_1);
        cVar1 = FUN_0804403c(*(u32 *)(param_1 + 0xc));
        if (((cVar1 == 0) && (cVar1 = FUN_080386f8(*(u32 *)(param_1 + 0x28)), cVar1 != 0)) &&
            (iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc)), *(s32 *)(iVar2 + 0x10) == 0)) {
            *(u8 *)(param_1 + 0x14) = 1;
        }
    }

    iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
    if (*(s32 *)(iVar2 + 0x1c) != -1) {
        iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
        BrightnessFade_IsActive(*(u8 *)(iVar2 + 0x1c), 1, 0);
    }
    uVar3 = 0;
    if ((*(u8 *)(param_1 + 0x15) != 0) ||
        (iVar2 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc)), *(u8 *)(iVar2 + 0x14) == 0)) {
        uVar3 = 1;
    }
    return uVar3;
}

/* 0x08043c70: Wakeboard_Draw */
void Wakeboard_Draw(s32 param_1)
{
    u32 *puVar1;
    u32 *puVar2;
    u16 *puVar3;
    u8 cVar4;
    s32 iVar5;
    u8 uVar6;

    puVar1 = (u32 *)DAT_08043d8c;
    FUN_08007488(*DAT_08043d8c);
    puVar2 = (u32 *)DAT_08043d90;
    FUN_08007670(*DAT_08043d90);
    FUN_0800763c(*puVar2, 0x200);

    if (*(u32 *)(param_1 + 0x18) <= *(u32 *)(param_1 + 0x10)) {
        WakeboardPhysics_UpdateHydro((s32 *)param_1);
    }

    puVar3 = (u16 *)DAT_08043d94;
    *DAT_08043d94 = 0x1040;
    if (*(s32 *)(param_1 + 0x28) != 0) {
        *puVar3 = (u16)(DAT_08043d98 | 0x1040);
    }

    FUN_08007440(*puVar1);
    FrameLimiter_WaitForVBlank();
    Display_CommitDispcnt();
    FUN_080074a4(*puVar1);

    puVar1 = (u32 *)DAT_08043d9c;
    FUN_08007b8c(*DAT_08043d9c);
    FUN_08007ae4(*puVar1);
    FUN_08007514();

    if (((*(s32 *)(param_1 + 0x28) != 0) && (cVar4 = FUN_08038810(), cVar4 == 0)) &&
        ((cVar4 = FUN_0804403c(*(u32 *)(param_1 + 0xc)), cVar4 != 0 ||
         (cVar4 = FUN_080386f8(*(u32 *)(param_1 + 0x28)), cVar4 == 0)))) {
        FUN_0803879c(*(u32 *)(param_1 + 0x28), (void *)0x05000000, 0x6000000, 0xf0);
        FUN_080384d4(*(u32 *)(param_1 + 0x28));
    }

    *DAT_08043da0 = 0;
    if (*(u8 *)(param_1 + 0x1c) != 0) {
        if (*(s32 *)(param_1 + 0x28) != 0) {
            FUN_080386dc();
        }
        iVar5 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
        BrightnessFade_IsActive((u8)((*(u32 *)(iVar5 + 0x18) | 0xffffff80) & 0xff), 1, 0);
        if (*(s32 *)(param_1 + 0x28) != 0) {
            FUN_080386ac();
        }
        *(u8 *)(param_1 + 0x1c) = 0;
        iVar5 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
        if (*(s32 *)(iVar5 + 0xc) != 0x40) {
            uVar6 = *DAT_08043da4;
            iVar5 = Wakeboard_GetLevelEntry(*(s32 *)(param_1 + 0xc));
            BrightnessFade_IsActive(uVar6, *(u32 *)(iVar5 + 0xc), 0x100);
        }
    }

    *(s32 *)(param_1 + 0x10) += 1;
    FUN_08029390(*(u32 *)(param_1 + 0x2c), 0);
}

/* 0x08043ef0: Wakeboard_Update */
void Wakeboard_Update(s32 param_1)
{
    u32 *puVar1;
    u8 cVar2;

    puVar1 = (u32 *)DAT_08043f28;
    FUN_080273e0(*DAT_08043f28);
    *puVar1 = *(u32 *)(param_1 + 0x24);
    if (*(s32 *)(param_1 + 0x28) != 0) {
        cVar2 = FUN_080386ec();
        if (cVar2 != 0) {
            FUN_08038840(*(u32 *)(param_1 + 0x28));
        }
        if (*(s32 *)(param_1 + 0x28) != 0) {
            FUN_08038894(*(s32 *)(param_1 + 0x28), 3);
        }
    }
}

/* 0x08043f2c: Wakeboard_Destroy */
void *Wakeboard_Destroy(u32 *param_1, u32 param_2)
{
    s32 iVar1;
    void *uVar2;
    s32 *piVar3;
    u32 *puVar4;

    param_1[3] = param_2;
    iVar1 = Wakeboard_GetLevelEntry(param_2);
    uVar2 = FUN_0802744c(*(u32 *)(iVar1 + 4));
    *param_1 = (u32)uVar2;
    piVar3 = (s32 *)Wakeboard_GetLevelEntry(param_1[3]);
    if (*piVar3 == -1) {
        uVar2 = NULL;
    } else {
        puVar4 = (u32 *)Wakeboard_GetLevelEntry(param_1[3]);
        uVar2 = (void *)FUN_0804402c(*puVar4);
    }
    param_1[2] = (u32)uVar2;
    Wakeboard_RampJump((s32 *)param_1);

    return (void *)param_1;
}

/* 0x08043f70: Wakeboard_Cleanup */
void Wakeboard_Cleanup(u32 param_1, u32 param_2)
{
    Wakeboard_Update(param_1);
    if ((param_2 & 1) != 0) {
        FUN_080273e0(param_1);
    }
}
