/*
 * src/engine/save/flash_storage.c
 *
 * Motor de Almacenamiento Flash 64K / EEPROM, Buffers de Streaming y DMA
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x08038004 - 0x08038b34 (19 funciones).
 */

#include "engine/save.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void  FUN_0802cab0(u32 param_1);
extern void  FUN_0802f7f8(void *param_1, u32 param_2, u32 param_3);
extern void *FUN_080273ec(u32 size);
extern void *FUN_080273d0(u32 size);
extern void  FUN_080273c4(void);
extern void  FUN_080273e0(void *ptr);
extern void *mem_alloc(u32 size, u32 flags);
extern void  CpuSet(const void *src, void *dst, u32 control);
extern s32   LevelTransition_CalcVolume(s32 volume, s32 duration);
extern void  Irq_RemoveVBlankCallback(u32 cb);
extern u32   Irq_AddVBlankCallback(void *cb);

/* Trampolines Thumb para llamadas indirectas C++ / virtuales */
extern void *_call_via_r1(void *arg0, void (*func)(void *));
extern void *_call_via_r2(void *arg0, void *arg1, void (*func)(void *, void *));
extern void *_call_via_r3(void *arg0, void *arg1, void *arg2, void (*func)(void *, void *, void *));

/* Literales y punteros de datos de baserom.gba */
extern u8   *DAT_08038050;
extern u8   *DAT_08038054;
extern u8   *DAT_08038058;
extern u32  *DAT_0803805c;
extern u32  *DAT_08038060;
extern u32  *DAT_08038064;
extern u32  *DAT_08038068;
extern u32 **DAT_0803806c;

extern u8   *DAT_080380ac;
extern u8   *DAT_080380b0;

extern vu32 *DAT_080383ec;
extern u32   DAT_080384cc;
extern s32  *DAT_080384d0;

extern void *DAT_0803859c[];

extern s32  *DAT_080386d8;
extern u32  *DAT_080386e8;

extern vu32 *DAT_08038748;
extern vu32 *DAT_08038808;
extern u32   DAT_0803880c;
extern s32  *DAT_0803883c;

extern s32  *DAT_080388d8;
extern u32  *DAT_080388dc;
extern s32  *DAT_0803891c;
extern void *DAT_08038920;
extern u32  *DAT_08038924;

extern void *DAT_08038a7c;
extern u32   DAT_08038a80;
extern void *DAT_08038b48;

/* =========================================================================
 * 0x08038004 -> FlashStorage_ResetState
 * ========================================================================= */
void FlashStorage_ResetState(void *param_1)
{
    u8 *p = (u8 *)param_1;
    if ((*DAT_08038050 == 0) && (*(s32 *)(p + 0x28) != 2)) {
        FUN_0802cab0(0x3c);
        *DAT_08038054 = 1;
        *DAT_08038058 = 1;
        FUN_0802f7f8(param_1, 2, 0);
        *DAT_0803805c = 0;
        *DAT_08038060 = 0;
        *DAT_08038064 = 0;
        *DAT_08038068 = 0;
        u8 *ptr = (u8 *)*DAT_0803806c;
        *(u32 *)(ptr + 0x58) = 0;
        *(u32 *)(ptr + 0x5c) = 0;
    }
}

/* =========================================================================
 * 0x08038070 -> FlashStorage_TriggerTransfer
 * ========================================================================= */
void FlashStorage_TriggerTransfer(void *param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u8 param_6, u8 param_7)
{
    (void)param_4;
    FUN_0802cab0(param_5);
    *DAT_080380ac = param_6;
    *DAT_080380b0 = param_7;
    FUN_0802f7f8(param_1, param_2, param_3);
}

/* =========================================================================
 * 0x0803839c -> FlashStorage_InitStreamBuffer
 * ========================================================================= */
void FlashStorage_InitStreamBuffer(u32 *param_1, u32 *param_2, u32 param_3, u32 param_4)
{
    u32 *puVar1;
    u8 cVar2;
    u32 uVar3;
    void *uVar4;
    s32 iVar5;
    u16 local_18[2];

    puVar1 = (u32 *)DAT_080383ec;
    *DAT_080383ec = 0;
    puVar1[1] = 0;
    *(u16 *)(puVar1 - 2) = 0x100;
    *(u16 *)((u8 *)puVar1 - 6) = 0;
    *(u16 *)(puVar1 - 1) = 0;
    *(u16 *)((u8 *)puVar1 - 2) = 0x100;

    cVar2 = FlashStorage_IsActive(param_1);
    if (cVar2 != 0) {
        FlashStorage_FreeStreamBuffer(param_1);
    }
    uVar3 = (*param_2 & 0xff) >> 4;
    if (uVar3 == 0) {
        uVar4 = FUN_080273ec(0x24);
        iVar5 = (s32)FlashStorage_InitDirectBuffer((u32 *)uVar4, (s32)param_2);
    } else {
        if (uVar3 != 1) goto LAB_0803840c;
        uVar4 = FUN_080273ec(0x1c);
        iVar5 = (s32)FlashStorage_AllocIndexedBuffer((u32 *)uVar4, param_2);
    }
    *param_1 = (u32)iVar5;

LAB_0803840c:
    param_1[0x2c] = param_3;
    param_1[0x2d] = param_4;
    param_1[0x2e] = param_4 >> 1;

    iVar5 = *(s32 *)*param_1;
    _call_via_r3((void *)(*param_1 + (s32)*(s16 *)(iVar5 + 0x10)), (void *)0x80, (void *)(param_1 + 2), (void (*)(void *, void *, void *))*(u32 *)(iVar5 + 0x14));

    iVar5 = (u32)*(u16 *)(param_1 + 4) * (u32)*(u16 *)((u8 *)param_1 + 0x12);
    param_1[0x26] = iVar5;
    iVar5 = (s32)FUN_080273d0(iVar5 + 8);
    param_1[0x2b] = iVar5;
    iVar5 = (s32)FUN_080273d0((s16)param_1[4]);
    param_1[0x2a] = iVar5;

    iVar5 = *(s32 *)*param_1;
    _call_via_r2((void *)(*param_1 + (s32)*(s16 *)(iVar5 + 0x18)), (void *)param_1[0x16], (void (*)(void *, void *))*(u32 *)(iVar5 + 0x1c));

    local_18[0] = 0;
    CpuSet(local_18, param_1 + 0x2f, (u32)DAT_080384cc);

    FlashStorage_DispatchStreamChunk(param_1);

    iVar5 = *(s32 *)*param_1;
    _call_via_r2((void *)(*param_1 + (s32)*(s16 *)(iVar5 + 0x18)), (void *)param_1[0x17], (void (*)(void *, void *))*(u32 *)(iVar5 + 0x1c));

    iVar5 = *(s32 *)*param_1;
    iVar5 = (s32)_call_via_r1((void *)(*param_1 + (s32)*(s16 *)(iVar5 + 0x20)), (void (*)(void *))*(u32 *)(iVar5 + 0x24));
    param_1[1] = iVar5;

    iVar5 = LevelTransition_CalcVolume(*DAT_080384d0 * 1000, 0x3c);
    param_1[0x28] = iVar5;
    *(u8 *)(param_1 + 0xaf) = 0;
}

/* =========================================================================
 * 0x080384d4 -> FlashStorage_StepStreamBuffer
 * ========================================================================= */
void FlashStorage_StepStreamBuffer(u32 *param_1)
{
    u32 uVar1;
    s32 iVar2;
    u32 *puVar3;

    param_1[0x28] = param_1[0x28] + param_1[6];
    puVar3 = param_1 + 0x27;
    uVar1 = *puVar3;
    if (uVar1 < *(u16 *)((u8 *)param_1 + 0xe)) {
        *puVar3 = uVar1 + 1;
        FlashStorage_DispatchStreamChunk(param_1);
    } else if (uVar1 == *(u16 *)((u8 *)param_1 + 0xe)) {
        *puVar3 = uVar1 + 1;
        FlashStorage_DispatchStreamChunk(param_1);
        *(u8 *)(param_1 + 0xaf) = 1;
    } else {
        iVar2 = *(s32 *)*param_1;
        _call_via_r2((void *)(*param_1 + (s32)*(s16 *)(iVar2 + 0x28)), (void *)param_1[1], (void (*)(void *, void *))*(u32 *)(iVar2 + 0x2c));
        *puVar3 = 2;
        FlashStorage_DispatchStreamChunk(param_1);
    }
}

/* =========================================================================
 * 0x08038538 -> FlashStorage_DispatchStreamChunk
 * ========================================================================= */
u32 FlashStorage_DispatchStreamChunk(u32 *param_1)
{
    s32 iVar2;
    u32 uVar3;
    s32 local_1c;
    u16 local_18;

    iVar2 = *(s32 *)*param_1;
    _call_via_r3((void *)(*param_1 + (s32)*(s16 *)(iVar2 + 0x10)), (void *)0x10, param_1 + 0x22, (void (*)(void *, void *, void *))*(u32 *)(iVar2 + 0x14));

    uVar3 = 0;
    while (1) {
        if (*(u16 *)((u8 *)param_1 + 0x8e) <= uVar3) {
            return 0;
        }
        iVar2 = *(s32 *)*param_1;
        _call_via_r3((void *)(*param_1 + (s32)*(s16 *)(iVar2 + 0x10)), (void *)6, &local_1c, (void (*)(void *, void *, void *))*(u32 *)(iVar2 + 0x14));
        iVar2 = *(s32 *)*param_1;
        _call_via_r3((void *)(*param_1 + (s32)*(s16 *)(iVar2 + 0x10)), (void *)(local_1c - 6), (void *)param_1[0x2b], (void (*)(void *, void *, void *))*(u32 *)(iVar2 + 0x14));
        if ((u16)(local_18 - 4) < 0xf) break;
        uVar3++;
    }

    typedef u32 (*ChunkHandler)(void);
    ChunkHandler *table = (ChunkHandler *)DAT_0803859c;
    return table[local_18 - 4]();
}

/* =========================================================================
 * 0x080386ac -> FlashStorage_UpdateTimer
 * ========================================================================= */
void FlashStorage_UpdateTimer(void *param_1)
{
    u8 *p = (u8 *)param_1;
    s32 iVar1;
    iVar1 = LevelTransition_CalcVolume((*DAT_080386d8 - *(s32 *)(p + 0xa4)) * 1000, 0x3c);
    *(s32 *)(p + 0xa0) += iVar1;
}

/* =========================================================================
 * 0x080386dc -> FlashStorage_ResetTimer
 * ========================================================================= */
void FlashStorage_ResetTimer(void *param_1)
{
    u8 *p = (u8 *)param_1;
    *(u32 *)(p + 0xa4) = *DAT_080386e8;
}

/* =========================================================================
 * 0x080386ec -> FlashStorage_IsActive
 * ========================================================================= */
u32 FlashStorage_IsActive(void *param_1)
{
    u8 *p = (u8 *)param_1;
    u32 val = *(u32 *)(p + 0xa8);
    return (-val | val) >> 31;
}

/* =========================================================================
 * 0x080386f8 -> FlashStorage_IsReady
 * ========================================================================= */
u8 FlashStorage_IsReady(void *param_1)
{
    u8 *p = (u8 *)param_1;
    return *(u8 *)(p + 700);
}

/* =========================================================================
 * 0x08038704 -> FlashStorage_DmaCopyChannel
 * ========================================================================= */
void FlashStorage_DmaCopyChannel(void *param_1, u32 param_2)
{
    u8 *p = (u8 *)param_1;
    vu32 *piVar1 = (vu32 *)DAT_08038748;
    u32 iVar2 = *(u32 *)(p + 0xb0);
    u32 uVar3 = 0;
    if (*(s16 *)(p + 0x12) != 0) {
        do {
            piVar1[0] = param_2;
            piVar1[1] = iVar2;
            piVar1[2] = ((u32)*(u16 *)(p + 0x10) >> 1) | 0x80000000;
            param_2 += (u32)*(u16 *)(p + 0x10);
            iVar2 += *(s32 *)(p + 0xb8) * 2;
            uVar3++;
        } while (uVar3 < *(u16 *)(p + 0x12));
    }
}

/* =========================================================================
 * 0x0803879c -> FlashStorage_DmaWriteChannel
 * ========================================================================= */
void FlashStorage_DmaWriteChannel(void *param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u8 *p = (u8 *)param_1;
    vu32 *piVar1 = (vu32 *)DAT_08038808;
    u32 iVar2 = *(u32 *)(p + 0xb0);
    u32 uVar3 = 0;
    if (*(s16 *)(p + 0x12) != 0) {
        do {
            piVar1[0] = iVar2;
            piVar1[1] = param_3;
            piVar1[2] = ((u32)*(u16 *)(p + 0x10) >> 1) | 0x80000000;
            iVar2 += *(s32 *)(p + 0xb8) * 2;
            param_3 += (param_4 & 0xfffffffe);
            uVar3++;
        } while (uVar3 < *(u16 *)(p + 0x12));
    }
    piVar1 = (vu32 *)DAT_08038808;
    piVar1[0] = (u32)(p + 0xbc);
    piVar1[1] = param_2;
    piVar1[2] = (u32)DAT_0803880c;
}

/* =========================================================================
 * 0x08038810 -> FlashStorage_CheckTimeout
 * ========================================================================= */
u32 FlashStorage_CheckTimeout(void *param_1)
{
    u8 *p = (u8 *)param_1;
    u32 uVar1 = LevelTransition_CalcVolume(*DAT_0803883c * 1000, 0x3c);
    return (uVar1 < *(u32 *)(p + 0xa0)) ? 1 : 0;
}

/* =========================================================================
 * 0x08038840 -> FlashStorage_FreeStreamBuffer
 * ========================================================================= */
void FlashStorage_FreeStreamBuffer(u32 *param_1)
{
    u8 cVar1 = FlashStorage_IsActive(param_1);
    if (cVar1 != 0) {
        if (param_1[0x2a] != 0) {
            FUN_080273c4();
        }
        param_1[0x2a] = 0;
        param_1[0x2c] = 0;
        if (param_1[0x2b] != 0) {
            FUN_080273c4();
        }
        param_1[0x2b] = 0;
        s32 *piVar2 = (s32 *)*param_1;
        if (piVar2 != NULL) {
            _call_via_r2((void *)((u32)piVar2 + (s32)*(s16 *)(*piVar2 + 8)), (void *)3, (void (*)(void *, void *))*(u32 *)(*piVar2 + 0xc));
        }
        *param_1 = 0;
    }
}

/* =========================================================================
 * 0x08038894 -> FlashStorage_CloseStream
 * ========================================================================= */
void FlashStorage_CloseStream(void *param_1, u32 param_2)
{
    u8 cVar2 = FlashStorage_IsActive(param_1);
    if (cVar2 != 0) {
        FlashStorage_FreeStreamBuffer((u32 *)param_1);
    }
    s32 iVar3 = *DAT_080388d8 - 1;
    *DAT_080388d8 = iVar3;
    if (iVar3 == 0) {
        Irq_RemoveVBlankCallback(*DAT_080388dc);
        *DAT_080388dc = 0xffffffff;
    }
    if ((param_2 & 1) != 0) {
        FUN_080273e0(param_1);
    }
}

/* =========================================================================
 * 0x080388e0 -> FlashStorage_OpenStream
 * ========================================================================= */
u32 *FlashStorage_OpenStream(u32 *param_1)
{
    param_1[0x27] = 1;
    param_1[0x2c] = 0;
    param_1[0x2a] = 0;
    param_1[0x2b] = 0;
    *param_1 = 0;
    s32 iVar1 = *DAT_0803891c + 1;
    *DAT_0803891c = iVar1;
    if (iVar1 == 1) {
        u32 uVar2 = Irq_AddVBlankCallback((void *)DAT_08038920);
        *DAT_08038924 = uVar2;
    }
    return param_1;
}

/* =========================================================================
 * 0x08038a40 -> FlashStorage_AllocIndexedBuffer
 * ========================================================================= */
u32 *FlashStorage_AllocIndexedBuffer(u32 *param_1, u32 *param_2)
{
    s32 *piVar1;
    u32 uVar2;

    *param_1 = (u32)DAT_08038a7c;
    piVar1 = (s32 *)mem_alloc((u32)DAT_08038a80, 0x80000000);
    param_1[1] = (u32)piVar1;
    *piVar1 = (s32)(param_2 + 1);
    uVar2 = *param_2;
    piVar1[1] = uVar2 >> 8;
    piVar1[2] = uVar2 >> 8;
    piVar1[3] = 0;
    piVar1[4] = -1;
    piVar1[5] = 0;
    *(u8 *)(piVar1 + 6) = 0;
    *(u8 *)((u8 *)piVar1 + 0x19) = 0;
    param_1[6] = 0;
    return param_1;
}

/* =========================================================================
 * 0x08038aa4 -> FlashStorage_ReadIndexedEntry
 * ========================================================================= */
u32 FlashStorage_ReadIndexedEntry(void *param_1, s32 param_2)
{
    u8 *p = (u8 *)param_1;
    s32 iVar1 = 0;
    if ((-1 < param_2) && (param_2 < *(s32 *)(p + 0x10))) {
        iVar1 = 1;
    }
    if (iVar1 != 0) {
        *(u32 *)(p + 0xc) = *(u32 *)(p + 0x14 + param_2 * 4);
    }
    return iVar1;
}

/* =========================================================================
 * 0x08038ae8 -> FlashStorage_SeekIndexedEntry
 * ========================================================================= */
u32 FlashStorage_SeekIndexedEntry(void *param_1, u32 param_2)
{
    u8 *p = (u8 *)param_1;
    u32 uVar1 = **(u32 **)(p + 4) >> 8;
    if (param_2 <= uVar1) {
        *(u32 *)(p + 0xc) = param_2;
    }
    return (param_2 <= uVar1) ? 1 : 0;
}

/* =========================================================================
 * 0x08038b34 -> FlashStorage_InitDirectBuffer
 * ========================================================================= */
void *FlashStorage_InitDirectBuffer(u32 *param_1, s32 param_2)
{
    *param_1 = (u32)DAT_08038b48;
    param_1[1] = param_2;
    param_1[2] = param_2 + 4;
    param_1[3] = 0;
    param_1[4] = 0;
    return param_1;
}
