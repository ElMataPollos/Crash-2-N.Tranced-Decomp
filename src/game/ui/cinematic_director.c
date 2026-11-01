/*
 * src/game/ui/cinematic_director.c
 *
 * Director de Cinemáticas y Gestor de Eventos / Sincronización Cutscene
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x080490a0 - 0x0804a4f0 (24 funciones).
 */

#include "game/ui/cinematic.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void *FUN_080273ec(u32 size);
extern void  FUN_080273e0(void *ptr);
extern void  Matrix3x3_ToEulerAngles(u16 *angles, void *matrix);
extern void  Matrix3x3_FromEulerAngles(void *matrix);
extern char  FUN_0805bcd8(s32 p1, s32 p2);
extern void  Irq_SetHandler(s32 irq, void *handler);
extern s32   __divsi3(s32 a, s32 b);
extern void  CpuSet(const void *src, void *dst, u32 control);
extern void  mem_free(void *ptr);
extern void  FUN_0804bc78(s32 p1);
extern void  Irq_RemoveVBlankCallback(u32 cb);
extern u32   Irq_AddVBlankCallback(void *cb);
extern void  FrameLimiter_WaitForVBlank(void);
extern void  thunk_EXT_FUN_030020ac(void);
extern void  thunk_EXT_FUN_03001d80(void);
extern void  thunk_EXT_FUN_03002144(void *dst, void *src, u32 size);

/* Literales y punteros de datos de baserom.gba */
extern u32 DAT_080490c4[];
extern u32 DAT_080490ec[];
extern u32 DAT_080490fc[];
extern s32 *DAT_08049168[];
extern s32 *DAT_08049270[];
extern s32 *DAT_080492b4[];
extern s32 *DAT_08049340[];
extern u16 *DAT_08049434[];
extern u16 *DAT_08049438[];
extern u32 DAT_0804943c[];
extern u16 *DAT_08049440[];
extern u16 *DAT_08049444[];
extern u32 DAT_08049448[];
extern u16 *DAT_0804944c[];
extern u32 DAT_08049500[];
extern u32 DAT_08049504[];
extern u32 DAT_08049d94[];
extern u16 DAT_08049d98[];
extern u32 DAT_0804a148[];
extern u32 *DAT_0804a218[];
extern u32 DAT_0804a21c[];
extern u32 DAT_0804a220[];
extern u32 DAT_0804a270[];
extern u32 DAT_0804a2e0[];
extern u32 DAT_0804a3d4[];
extern u32 DAT_0804a3d8[];
extern u32 DAT_0804a3dc[];
extern u32 DAT_0804a458[];
extern u32 DAT_0804a45c[];
extern u32 DAT_0804a494[];
extern u32 *DAT_0804a4e4[];
extern u32 DAT_0804a4e8[];
extern u32 DAT_0804a4ec[];
extern u32 *DAT_0804a518[];
extern u32 DAT_0804a51c[];

/* =========================================================================
 * 0x080490a0 -> CinematicDirector_ConstructQueue
 * ========================================================================= */
u64 CinematicDirector_ConstructQueue(u8 *param_1)
{
    u32 *puVar1;

    *param_1 = 0;
    *(u32 *)(param_1 + 4) = (u32)DAT_080490c4;
    puVar1 = (u32 *)FUN_080273ec(0xc);
    *(u32 **)(param_1 + 8) = puVar1;
    *puVar1 = 0;
    puVar1[2] = (u32)puVar1;
    puVar1[1] = (u32)puVar1;
    return (u64)(uintptr_t)param_1;
}

/* =========================================================================
 * 0x080490d0 -> CinematicDirector_DestroyNode
 * ========================================================================= */
u32 CinematicDirector_DestroyNode(s32 param_1, u32 param_2)
{
    *(u32 *)(param_1 + 4) = (u32)DAT_080490ec;
    if ((param_2 & 1) != 0) {
        FUN_080273e0((void *)param_1);
    }
    return 0;
}

/* =========================================================================
 * 0x080490f0 -> CinematicDirector_ResetState
 * ========================================================================= */
void CinematicDirector_ResetState(u8 *param_1)
{
    *(u32 *)(param_1 + 4) = (u32)DAT_080490fc;
    *param_1 = 0;
}

/* =========================================================================
 * 0x0804910c -> CinematicDirector_SetOrientation
 * ========================================================================= */
u32 CinematicDirector_SetOrientation(void *param_1)
{
    u32 uVar1;
    u8 local_18;
    u8 local_17;
    u8 local_16;
    u8 local_15;
    u16 local_14;
    u16 local_12;
    u16 local_10;

    local_10 = 0;
    local_12 = 0;
    local_14 = 0;
    Matrix3x3_ToEulerAngles(&local_14, param_1);
    uVar1 = (u32)local_14;
    local_14 = (u16)(uVar1 + 8);
    local_12 = local_12 + 8;
    local_10 = local_10 + 8;
    local_18 = (u8)(uVar1 + 8 >> 4);
    local_17 = (u8)((s32)((u32)local_12 << 0x10) >> 0x14);
    local_16 = (u8)((s32)((u32)local_10 << 0x10) >> 0x14);
    local_15 = 0;
    CinematicDirector_DispatchEvent((s32)*DAT_08049168, 10, &local_18, 0);
    return 0;
}

/* =========================================================================
 * 0x08049224 -> CinematicDirector_GetOrientation
 * ========================================================================= */
u64 CinematicDirector_GetOrientation(s32 param_1, void *param_2)
{
    char cVar1;
    u8 local_14;
    u8 local_13;
    u8 local_12;
    s16 local_10;
    s16 local_e;
    s16 local_c;

    cVar1 = CinematicDirector_PopParamPacket((s32)*DAT_08049270 + param_1 * 0x100 + 0x4c, 10, (u16 *)&local_14);
    if (cVar1 != '\0') {
        local_10 = (u16)local_14 << 4;
        local_e = (u16)local_13 << 4;
        local_c = (u16)local_12 << 4;
        Matrix3x3_FromEulerAngles(param_2);
    }
    return (u64)(cVar1 != '\0');
}

/* =========================================================================
 * 0x08049280 -> CinematicDirector_GetActorPosition
 * ========================================================================= */
u64 CinematicDirector_GetActorPosition(s32 param_1, s32 *param_2)
{
    s32 *piVar1;
    char cVar2;
    u32 uVar3;
    s32 iVar4;
    s16 local_18;
    s16 sStack_16;
    s16 local_14[2];

    piVar1 = (s32 *)DAT_080492b4;
    iVar4 = param_1 * 0x100 + 0x4c;
    cVar2 = FUN_0805bcd8((s32)*DAT_080492b4 + iVar4, 8);
    if ((cVar2 == '\0') || (cVar2 = FUN_0805bcd8(*piVar1 + iVar4, 9), cVar2 == '\0')) {
        uVar3 = 0;
    } else {
        CinematicDirector_PopParamPacket(*piVar1 + iVar4, 8, (u16 *)&local_18);
        CinematicDirector_PopParamPacket(*piVar1 + iVar4, 9, (u16 *)local_14);
        *param_2 = (s32)local_18 << 8;
        param_2[1] = (s32)sStack_16 << 8;
        param_2[2] = (s32)local_14[0] << 8;
        uVar3 = 1;
    }
    return (u64)uVar3;
}

/* =========================================================================
 * 0x080492f8 -> CinematicDirector_GetActorVelocity
 * ========================================================================= */
u64 CinematicDirector_GetActorVelocity(s32 param_1, s32 *param_2)
{
    char cVar1;
    char local_c;
    char local_b;
    char local_a;

    cVar1 = CinematicDirector_PopParamPacket((s32)*DAT_08049340 + param_1 * 0x100 + 0x4c, 0xb, (u16 *)&local_c);
    if (cVar1 != '\0') {
        *param_2 = (s32)local_c << 5;
        param_2[1] = (s32)local_b << 5;
        param_2[2] = (s32)local_a << 5;
    }
    return (u64)(cVar1 != '\0');
}

/* =========================================================================
 * 0x0804939c -> CinematicDirector_SetupSyncTimer
 * ========================================================================= */
u32 CinematicDirector_SetupSyncTimer(s32 *param_1)
{
    u16 uVar1;
    u16 *puVar2;
    u16 *puVar3;
    s32 iVar4;
    s32 iVar5;

    puVar2 = (u16 *)DAT_08049434;
    *(u16 *)DAT_08049434 = 0;
    uVar1 = *puVar2;
    *puVar2 = 0;
    puVar3 = (u16 *)DAT_08049438;
    *(u16 *)DAT_08049438 = (u16)DAT_0804943c[0] & *(u16 *)DAT_08049438;
    *puVar2 = uVar1;
    uVar1 = *puVar2;
    *puVar2 = 0;
    *puVar3 = *puVar3 & ~(u16)(1 << (*param_1 + 3U & 0xff));
    *puVar2 = uVar1;
    Irq_SetHandler(7, 0);
    Irq_SetHandler(*param_1 + 3, 0);
    *puVar2 = 1;
    *(u16 *)DAT_08049440 = 0;
    puVar2 = (u16 *)DAT_08049444;
    *(u16 *)DAT_08049444 = 0x3000;
    iVar5 = *param_1;
    iVar4 = __divsi3(DAT_08049448[0], param_1[1]);
    *(s32 *)(puVar2 + iVar5 * 2 + -0x14) = 0x10000 - iVar4;
    puVar3 = (u16 *)DAT_0804944c;
    *(u16 *)DAT_0804944c = *(u16 *)DAT_0804944c | 0x80;
    *puVar3 = (u16)(1 << (*param_1 + 3U & 0xff)) | *puVar3;
    return 0;
}

/* =========================================================================
 * 0x08049450 -> CinematicDirector_ClearChannels
 * ========================================================================= */
u32 CinematicDirector_ClearChannels(s32 param_1)
{
    s32 iVar1;
    s32 *piVar2;
    s32 *piVar3;

    *(u8 *)(param_1 + 0x1d) = 0;
    *(u8 *)(param_1 + 0x1e) = 0;
    *(u8 *)(param_1 + 0x1f) = 0;
    *(u32 *)(param_1 + 0x20) = 0xffffffff;
    piVar3 = (s32 *)(param_1 + DAT_08049500[0]);
    *(u32 *)(*piVar3 + 4) = 0xffffffff;
    *(u32 *)(param_1 + 0x24) = 0;
    *(u32 *)(param_1 + 0x2c) = 0;
    *(u32 *)(param_1 + 0x3c) = 1;
    *(u32 *)(param_1 + 0x30) = 0;
    *(u32 *)(param_1 + 0x40) = 1;
    *(u32 *)(param_1 + 0x34) = 0;
    *(u32 *)(param_1 + 0x44) = 1;
    *(u32 *)(param_1 + 0x38) = 0;
    *(u32 *)(param_1 + 0x48) = 1;
    CinematicDirector_InitPacketPool(param_1 + DAT_08049504[0]);
    CinematicDirector_FlushCommands(param_1 + 0x590);
    iVar1 = *piVar3;
    *(s32 *)(iVar1 + 0x88) = iVar1 + 8;
    *(u32 *)(iVar1 + 0x94) = 0x40;
    *(u32 *)(iVar1 + 0x90) = 0;
    *(u32 *)(iVar1 + 0x8c) = 0;
    CinematicDirector_ResetChannelBuffers(param_1 + 0x4c);
    piVar2 = (s32 *)(param_1 + DAT_08049500[0]);
    *(u32 *)(*piVar2 + 0x298) = 0;
    CinematicDirector_ResetChannelBuffers(param_1 + 0x14c);
    *(u32 *)(*piVar2 + 0x29c) = 0;
    CinematicDirector_ResetChannelBuffers(param_1 + 0x24c);
    *(u32 *)(*piVar2 + 0x2a0) = 0;
    CinematicDirector_ResetChannelBuffers(param_1 + 0x34c);
    *(u32 *)(*piVar2 + 0x2a4) = 0;
    *(u16 *)(*piVar3 + 0x2a8) = 0;
    return 0;
}

/* =========================================================================
 * 0x08049c88 -> CinematicDirector_BuildPacketCrc
 * ========================================================================= */
u64 CinematicDirector_BuildPacketCrc(s32 param_1, char param_2, s32 param_3, u16 *param_4, u16 *param_5)
{
    u32 *puVar1;
    u32 uVar2;
    u32 uVar3;
    s32 iVar4;
    u8 *pbVar5;

    iVar4 = *(s32 *)(param_1 + 0x140) - 1;
    *(s32 *)(param_1 + 0x140) = iVar4;
    iVar4 = *(s32 *)(param_1 + 0x100 + iVar4 * 4);
    pbVar5 = (u8 *)(param_1 + iVar4 * 8);
    *pbVar5 = *pbVar5 & 0xf0 | 0xb;
    pbVar5[1] = pbVar5[1] & 7 | (u8)(param_3 << 3);
    puVar1 = (u32 *)(param_1 + 0x80 + param_3 * 4);
    uVar3 = *puVar1 + 1 & 7;
    *puVar1 = uVar3;
    pbVar5[1] = pbVar5[1] & 0xf8 | (u8)uVar3;
    *pbVar5 = *pbVar5 & 0xf | param_2 << 4;
    *(u16 *)(pbVar5 + 2) = *param_4;
    *(u16 *)(pbVar5 + 4) = param_4[1];
    uVar3 = (*DAT_08049d94 >> 8 & 0xffff) << 8 ^
            (u32)*(u16 *)(((*DAT_08049d94 >> 8 & 0xffff) >> 8 ^ (u32)*pbVar5) * 2 + (uintptr_t)DAT_08049d98);
    uVar3 = (uVar3 & 0xffff) << 8 ^
            (u32)*(u16 *)(((uVar3 & 0xffff) >> 8 ^ (u32)pbVar5[1]) * 2 + (uintptr_t)DAT_08049d98);
    uVar3 = (uVar3 & 0xffff) << 8 ^
            (u32)*(u16 *)(((uVar3 & 0xffff) >> 8 ^ (u32)pbVar5[2]) * 2 + (uintptr_t)DAT_08049d98);
    uVar3 = (uVar3 & 0xffff) << 8 ^
            (u32)*(u16 *)(((uVar3 & 0xffff) >> 8 ^ (u32)pbVar5[3]) * 2 + (uintptr_t)DAT_08049d98);
    uVar3 = (uVar3 & 0xffff) << 8 ^
            (u32)*(u16 *)(((uVar3 & 0xffff) >> 8 ^ (u32)pbVar5[4]) * 2 + (uintptr_t)DAT_08049d98);
    uVar3 = (uVar3 & 0xffff) << 8 ^
            (u32)*(u16 *)(((uVar3 & 0xffff) >> 8 ^ (u32)pbVar5[5]) * 2 + (uintptr_t)DAT_08049d98);
    uVar2 = uVar3 & 0xffff;
    *param_5 = (s16)uVar3;
    pbVar5[6] = (u8)uVar2;
    pbVar5[7] = (u8)(uVar2 >> 8);
    return (u64)(u32)iVar4;
}

/* =========================================================================
 * 0x0804a038 -> CinematicDirector_EnqueueCommand
 * ========================================================================= */
u32 CinematicDirector_EnqueueCommand(s32 param_1, char param_2, u8 param_3, u16 param_4)
{
    u8 *pbVar1;

    pbVar1 = (u8 *)(param_1 + *(s32 *)(param_1 + 0x40) * 4);
    *pbVar1 = *pbVar1 & 0xf | param_2 << 4;
    *(u8 *)(param_1 + *(s32 *)(param_1 + 0x40) * 4 + 1) = param_3;
    *(u16 *)(param_1 + *(s32 *)(param_1 + 0x40) * 4 + 2) = param_4;
    *(s32 *)(param_1 + 0x40) = *(s32 *)(param_1 + 0x40) + 1;
    return 0;
}

/* =========================================================================
 * 0x0804a068 -> CinematicDirector_FlushCommands
 * ========================================================================= */
void CinematicDirector_FlushCommands(s32 param_1)
{
    *(u32 *)(param_1 + 0x40) = 0;
}

/* =========================================================================
 * 0x0804a070 -> CinematicDirector_FreePacketSlot
 * ========================================================================= */
u32 CinematicDirector_FreePacketSlot(s32 param_1, s32 param_2)
{
    s32 iVar1;
    u8 *puVar2;

    puVar2 = (u8 *)(param_1 + param_2 * 8);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    iVar1 = *(s32 *)(param_1 + 0x140);
    *(s32 *)(param_1 + 0x100 + iVar1 * 4) = param_2;
    *(s32 *)(param_1 + 0x140) = iVar1 + 1;
    return 0;
}

/* =========================================================================
 * 0x0804a0a0 -> CinematicDirector_InitPacketPool
 * ========================================================================= */
u32 CinematicDirector_InitPacketPool(s32 param_1)
{
    u32 local_10;

    *(u32 *)(param_1 + 0x140) = 0;
    CinematicDirector_FreePacketSlot(param_1, 0xf);
    CinematicDirector_FreePacketSlot(param_1, 0xe);
    CinematicDirector_FreePacketSlot(param_1, 0xd);
    CinematicDirector_FreePacketSlot(param_1, 0xc);
    CinematicDirector_FreePacketSlot(param_1, 0xb);
    CinematicDirector_FreePacketSlot(param_1, 10);
    CinematicDirector_FreePacketSlot(param_1, 9);
    CinematicDirector_FreePacketSlot(param_1, 8);
    CinematicDirector_FreePacketSlot(param_1, 7);
    CinematicDirector_FreePacketSlot(param_1, 6);
    CinematicDirector_FreePacketSlot(param_1, 5);
    CinematicDirector_FreePacketSlot(param_1, 4);
    CinematicDirector_FreePacketSlot(param_1, 3);
    CinematicDirector_FreePacketSlot(param_1, 2);
    CinematicDirector_FreePacketSlot(param_1, 1);
    CinematicDirector_FreePacketSlot(param_1, 0);
    local_10 = 0;
    CpuSet(&local_10, (void *)(param_1 + 0x80), DAT_0804a148[0]);
    return 0;
}

/* =========================================================================
 * 0x0804a14c -> CinematicDirector_PopParamPacket
 * ========================================================================= */
u64 CinematicDirector_PopParamPacket(s32 param_1, s32 param_2, u16 *param_3)
{
    u16 *puVar1;
    char *pcVar2;
    bool bVar3;

    pcVar2 = (char *)(param_1 + 0xe0 + param_2);
    bVar3 = *pcVar2 != '\0';
    if (bVar3) {
        puVar1 = (u16 *)(param_2 * 4 + param_1);
        *param_3 = *puVar1;
        param_3[1] = puVar1[1];
        *pcVar2 = '\0';
    }
    return (u64)(u32)bVar3;
}

/* =========================================================================
 * 0x0804a1d8 -> CinematicDirector_ResetChannelBuffers
 * ========================================================================= */
u32 CinematicDirector_ResetChannelBuffers(s32 param_1)
{
    s32 iVar1;
    u32 uVar2;
    u8 local_4[4];

    iVar1 = (s32)DAT_0804a218[0];
    *(u8 **)DAT_0804a218[0] = local_4;
    *(s32 *)(iVar1 + 4) = param_1 + 0x80;
    *(u32 *)(iVar1 + 8) = DAT_0804a21c[0];
    *(u8 **)iVar1 = local_4;
    *(s32 *)(iVar1 + 4) = param_1 + 0xc0;
    uVar2 = DAT_0804a220[0];
    *(u32 *)(iVar1 + 8) = DAT_0804a220[0];
    *(u8 **)iVar1 = local_4;
    *(s32 *)(iVar1 + 4) = param_1 + 0xe0;
    *(u32 *)(iVar1 + 8) = uVar2;
    return *(u32 *)(iVar1 + 8);
}

/* =========================================================================
 * 0x0804a224 -> CinematicDirector_DispatchEvent
 * ========================================================================= */
u32 CinematicDirector_DispatchEvent(s32 param_1, u32 param_2, void *param_3, char param_4)
{
    u32 uVar1;
    s32 iVar2;
    u16 local_18[2];

    if (*(char *)(param_1 + 0x1f) != '\0') {
        iVar2 = 0;
        if (param_4 != '\0') {
            iVar2 = *(s32 *)(param_1 + 0x24);
        }
        uVar1 = (u32)CinematicDirector_BuildPacketCrc(param_1 + DAT_0804a270[0], iVar2, param_2, (u16 *)param_3, local_18);
        if (iVar2 != 0) {
            CinematicDirector_EnqueueCommand(param_1 + 0x590, iVar2, uVar1, local_18[0]);
        }
    }
    return 0;
}

/* =========================================================================
 * 0x0804a29c -> CinematicDirector_Stop
 * ========================================================================= */
u32 CinematicDirector_Stop(s32 param_1)
{
    CinematicDirector_SetupSyncTimer((s32 *)param_1);
    CinematicDirector_ClearChannels(param_1);
    return 0;
}

/* =========================================================================
 * 0x0804a2b0 -> CinematicDirector_Destroy
 * ========================================================================= */
u32 CinematicDirector_Destroy(s32 param_1, u32 param_2)
{
    CinematicDirector_Stop(param_1);
    FUN_0804bc78(0);
    mem_free((void *)*(u32 *)(param_1 + DAT_0804a2e0[0]));
    if ((param_2 & 1) != 0) {
        FUN_080273e0((void *)param_1);
    }
    return 0;
}

/* =========================================================================
 * 0x0804a364 -> CinematicDirector_SetActive
 * ========================================================================= */
u32 CinematicDirector_SetActive(s32 param_1, char param_2)
{
    if (param_2 == '\0') {
        if (*(char *)(param_1 + 0x1c) != '\0') {
            CinematicDirector_Stop(param_1);
        }
        *(u8 *)(param_1 + 0x1c) = 0;
    } else {
        *(char *)(param_1 + 0x1c) = param_2;
    }
    return 0;
}

/* =========================================================================
 * 0x0804a3a4 -> CinematicDirector_SetSyncRate
 * ========================================================================= */
u32 CinematicDirector_SetSyncRate(s32 *param_1, s32 param_2)
{
    s32 iVar1;
    u32 uVar2;
    u32 *puVar3;

    param_1[1] = param_2;
    if ((char)param_1[7] != '\0') {
        puVar3 = (u32 *)(*param_1 * 4 + DAT_0804a3d4[0]);
        uVar2 = *puVar3 & DAT_0804a3d8[0];
        iVar1 = __divsi3(DAT_0804a3dc[0], param_2);
        *puVar3 = uVar2 | (0x10000U - iVar1);
    }
    return 0;
}

/* =========================================================================
 * 0x0804a3e4 -> CinematicDirector_StartFade
 * ========================================================================= */
u32 CinematicDirector_StartFade(u32 param_1, s32 param_2)
{
    u32 *puVar1;
    u32 uVar2;
    u32 uVar3;

    puVar1 = (u32 *)DAT_0804a458;
    if (param_2 == 0) {
        return 0;
    }
    uVar3 = ~*DAT_0804a458;
    uVar2 = 0;
    if ((s32)(-uVar3 | uVar3) < 0) {
        Irq_RemoveVBlankCallback(*DAT_0804a458);
        *puVar1 = 0xffffffff;
        if ((param_1 & 1) == (puVar1[1] & 1)) goto LAB_0804a42c;
        uVar2 = 0x100000 - puVar1[3];
    }
    puVar1[3] = uVar2;
LAB_0804a42c:
    puVar1 = (u32 *)DAT_0804a458;
    DAT_0804a458[1] = param_1;
    uVar2 = __divsi3(0x100000 - puVar1[3], param_2);
    puVar1[2] = uVar2;
    if (uVar2 != 0) {
        thunk_EXT_FUN_030020ac();
        if ((~(param_1 >> 1) & 1) == 0) {
            while (*(s16 *)((intptr_t)puVar1 + 0xe) < 0x10) {
                thunk_EXT_FUN_030020ac();
                puVar1[3] = puVar1[3] + puVar1[2];
                FrameLimiter_WaitForVBlank();
                thunk_EXT_FUN_03001d80();
            }
            *(u32 *)(DAT_0804a494[0] + 0xc) = 0x100000;
            thunk_EXT_FUN_030020ac();
        } else {
            uVar2 = Irq_AddVBlankCallback((void *)DAT_0804a45c[0]);
            *puVar1 = uVar2;
        }
    }
    return 0;
}

/* =========================================================================
 * 0x0804a498 -> CinematicDirector_SetPaletteBuffer
 * ========================================================================= */
u32 CinematicDirector_SetPaletteBuffer(void *param_1, s32 param_2, u32 param_3)
{
    u32 *puVar1;
    u32 *puVar2;
    u32 uVar3;

    puVar1 = (u32 *)DAT_0804a4e4[0];
    *DAT_0804a4e4 = (uintptr_t)param_1;
    puVar2 = (u32 *)DAT_0804a4e8;
    puVar1[1] = DAT_0804a4e8[4] + param_2 * 2 + 0x200;
    puVar1[2] = param_3 | 0x80000000;
    uVar3 = ~*puVar2;
    if ((-1 < (s32)(-uVar3 | uVar3)) && ((puVar2[1] & 1) != 0)) {
        thunk_EXT_FUN_03002144((void *)(param_2 * 2 + DAT_0804a4ec[0]), param_1, param_3);
    }
    return 0;
}

/* =========================================================================
 * 0x0804a4f0 -> CinematicDirector_UpdatePaletteSlice
 * ========================================================================= */
u32 CinematicDirector_UpdatePaletteSlice(s32 param_1, s32 param_2, u32 param_3)
{
    s32 *piVar1;

    piVar1 = (s32 *)DAT_0804a518[0];
    *piVar1 = *(s32 *)(DAT_0804a51c[0] + 0x10) + param_2 * 2 + 0x200;
    piVar1[1] = param_1;
    piVar1[2] = param_3 | 0x80000000;
    return 0;
}
