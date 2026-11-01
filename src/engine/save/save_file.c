/*
 * src/engine/save/save_file.c
 *
 * Gestor de Archivos de Guardado, Visualización de Slots y Despacho de Eventos
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x08038d94 - 0x08039f80 (8 funciones).
 */

#include "engine/save.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void *FUN_080273ec(u32 size);
extern void *FUN_080273d0(u32 size);
extern void  FUN_080273e0(void *ptr);
extern void *FUN_0802744c(u32 id);
extern u32   FUN_08007ca8(void);
extern void  FUN_08007a68(void *p1, u16 p2, u32 p3);
extern void  FUN_08029390(u32 p1, u32 p2);
extern void  FUN_0800763c(u32 p1, u32 p2);
extern u32   FUN_080097b0(void);
extern u32   FUN_08007d80(u32 p1, u16 p2);
extern void  FUN_0800962c(s32 p1);
extern void  FUN_08009620(s32 p1);
extern void  FUN_0800956c(s32 p1, u32 p2);
extern void  FUN_08008e58(void);

extern void  KeyInput_Update(u32 p1);
extern void  WarpRoom_PrevPortal(s32 p1);
extern void  WarpRoom_NextPortal(void *p1);
extern void  BrightnessFade_IsActive(u32 p1, u32 p2, u32 p3);

extern void  FUN_08007b8c(u32 p1);
extern void  FUN_08007488(u32 p1);
extern void  FUN_08007670(u32 p1);
extern void  FUN_08007440(u32 p1);
extern void  FrameLimiter_WaitForVBlank(void);
extern void  Display_CommitDispcnt(void);
extern void  FUN_080074a4(u32 p1);
extern void  FUN_08007ae4(u32 p1);
extern void  FUN_08007514(void);
extern u32   __umodsi3(u32 a, u32 b);

/* Trampolines Thumb para llamadas indirectas C++ / virtuales */
extern void *_call_via_r1(void *arg0, void (*func)(void *));
extern void *_call_via_r2(void *arg0, void *arg1, void (*func)(void *, void *));

/* Literales y punteros de datos de baserom.gba */
extern u16   DAT_08038f1c;
extern void *DAT_08038e0c[];
extern u32  *DAT_08038fb0;

extern u32  *DAT_08039010;
extern u32   DAT_08039014;
extern void *DAT_08039018;
extern u32  *DAT_0803901c;
extern u32  *DAT_08039020;
extern u32  *DAT_08039024;
extern void *DAT_080390e0;
extern u32  *DAT_080390e4;

extern u32  *DAT_080391e4;
extern u32  *DAT_080391e8;
extern u32  *DAT_080391ec;
extern void *DAT_080391f0;
extern u16   DAT_080391f4;

extern u32  *DAT_08039238;
extern u32  *DAT_0803923c;
extern u32  *DAT_08039240;
extern void *DAT_08039244;
extern void *DAT_08039248;
extern void *DAT_08039288;
extern u32  *DAT_0803928c;
extern u32  *DAT_08039290;
extern void *DAT_08039294[];
extern void *DAT_080393dc[];
extern u32   DAT_080393e0;
extern u32  *DAT_080393e4;

extern u32  *DAT_080394b0;
extern void *DAT_080394b4;
extern u32  *DAT_080394b8;
extern u32  *DAT_080394bc;
extern u16   DAT_080394cc;

extern void *DAT_080396c8[];
extern void *DAT_08039f98[];

/* =========================================================================
 * 0x08038d94 -> SaveFile_Init
 * ========================================================================= */
void *SaveFile_Init(u32 *param_1, u16 *param_2, s32 param_3, u8 param_4, s8 param_5)
{
    u16 uVar1;

    if (param_3 == 0) {
        *param_1 = 0;
    }
    param_1[1] = (param_3 == 0) ? 1 : 0;
    *(u8 *)(param_1 + 0x15) = 0;
    param_1[0x14] = 0xffffffff;
    param_1[9] = (u32)param_2;
    param_1[4] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[2] = param_3;
    *(u8 *)(param_1 + 3) = param_4;
    param_1[0xd] = 0;
    param_1[0xc] = 0;
    param_1[0x12] = 0;
    *(s8 *)(param_1 + 0x11) = param_5;
    if ((param_5 != 0) && (param_3 != 0)) {
        param_1[0x12] = *(u32 *)(param_3 + 0x48);
    }
    param_1[0xf] = 0;

    while (1) {
        if (*param_2 == (u16)DAT_08038f1c) {
            SaveFile_SetupView((s32)param_1);
            param_1[4] = 0xffffffff;
            WarpRoom_NextPortal(param_1);
            return param_1;
        }
        uVar1 = *param_2;
        param_2++;
        if (uVar1 <= 9) {
            break;
        }
    }

    typedef void *(*InitHandler)(void);
    InitHandler *table = (InitHandler *)DAT_08038e0c;
    return table[uVar1]();
}

/* =========================================================================
 * 0x08038f20 -> SaveFile_Destroy
 * ========================================================================= */
void SaveFile_Destroy(s32 param_1)
{
    u8 *p = (u8 *)param_1;
    u32 *puVar1 = DAT_08038fb0;
    u8 cVar2;
    s32 iVar3;
    s32 iVar4;

    if (*(s32 *)(p + 0x40) != 0) {
        FUN_080273e0((void *)*DAT_08038fb0);
        *puVar1 = *(u32 *)(p + 0x40);
        *(u32 *)(p + 0x40) = 0;
    }
    if ((*(s32 *)(p + 0x48) != 0) && (*(s8 *)(p + 0x44) == 0)) {
        cVar2 = FlashStorage_IsActive((void *)*(s32 *)(p + 0x48));
        if (cVar2 != 0) {
            FlashStorage_FreeStreamBuffer((u32 *)*(s32 *)(p + 0x48));
        }
        if (*(s32 *)(p + 0x48) != 0) {
            FlashStorage_CloseStream((void *)*(s32 *)(p + 0x48), 3);
        }
        *(u32 *)(p + 0x48) = 0;
    }
    iVar3 = *(s32 *)(p + 0x38);
    if (iVar3 != 0) {
        iVar4 = 0;
        if (0 < *(s32 *)(p + 0x3c)) {
            do {
                iVar3 = *(s32 *)(iVar4 * 4 + *(s32 *)(p + 0x38));
                if (iVar3 != 0) {
                    _call_via_r2((void *)(iVar3 + *(s16 *)(*(s32 *)(iVar3 + 0x24) + 0x58)), (void *)3, (void (*)(void *, void *))*(u32 *)(*(s32 *)(iVar3 + 0x24) + 0x5c));
                }
                iVar4++;
                iVar3 = *(s32 *)(p + 0x38);
            } while (iVar4 < *(s32 *)(p + 0x3c));
        }
        FUN_080273e0((void *)iVar3);
        *(u32 *)(p + 0x38) = 0;
    }
}

/* =========================================================================
 * 0x08038fb4 -> SaveFile_SetupView
 * ========================================================================= */
void SaveFile_SetupView(s32 param_1)
{
    u8 *p = (u8 *)param_1;
    u32 *puVar1;
    s32 iVar2;
    void *uVar3;
    u32 uVar4;
    s32 iVar5;
    s32 iVar6;
    s32 iVar7;
    u16 *puVar8;
    s32 iVar9;

    *(u32 *)(p + 0x5c) = 0;
    *(u32 *)(p + 0x60) = 0;
    *(u32 *)(p + 0x58) = 0;
    *(u32 *)(p + 0x68) = 0;
    *(u32 *)(p + 100) = 0;
    *(u32 *)(p + 0x6c) = 0;

    puVar1 = DAT_08039010;
    if (*(s32 *)(p + 8) == 0) {
        *(u32 *)(p + 0x40) = *DAT_08039010;
        FUN_080273ec((u32)DAT_08039014);
        uVar3 = (void *)FUN_08007ca8();
        *puVar1 = (u32)uVar3;
        FUN_08007a68(uVar3, *(u16 *)((u8 *)DAT_08039018 + 0xe), *(u32 *)((u8 *)DAT_08039018 + 8));
        FUN_08029390(*DAT_0803901c, 0);
        FUN_08029390(*DAT_08039020, 0);
        FUN_0800763c(*DAT_08039024, 0);
    } else {
        *(u32 *)(p + 0x40) = 0;
    }

    if (*(s32 *)(p + 0x3c) == 0) {
        *(u32 *)(p + 0x38) = 0;
    } else {
        uVar3 = FUN_080273d0(*(s32 *)(p + 0x3c) << 2);
        *(u32 *)(p + 0x38) = (u32)uVar3;
        iVar2 = (s32)DAT_080390e0;
        puVar8 = *(u16 **)(p + 0x28);
        iVar5 = 0;
        if (0 < *(s32 *)(p + 0x3c)) {
            iVar6 = (s32)DAT_080390e0 + 8;
            do {
                iVar7 = *(s32 *)(p + 0x38);
                iVar9 = iVar5 * 4;
                iVar5++;
                uVar4 = *(u32 *)((u32)*puVar8 * 0xc + iVar2);
                while ((uVar4 & 0x40) == 0) {
                    puVar8++;
                    uVar4 = *(u32 *)((u32)*puVar8 * 0xc + iVar2);
                }
                FUN_080273ec(0x60);
                uVar3 = (void *)FUN_080097b0();
                *(u32 *)(iVar9 + iVar7) = (u32)uVar3;
                iVar7 = *(s32 *)(p + 0x38);
                uVar3 = (void *)FUN_08007d80(*DAT_080390e4, *(u16 *)((u32)*puVar8 * 0xc + iVar6));
                *(u32 *)(*(s32 *)(iVar9 + iVar7) + 0x2c) = (u32)uVar3;
                iVar7 = *(s32 *)(iVar9 + *(s32 *)(p + 0x38));
                *(s8 *)(iVar7 + 0x40) = (s8)*(u16 *)((u32)*puVar8 * 0xc + iVar6 + 2);
                FUN_0800962c(iVar7);
                FUN_08009620(iVar7);
                FUN_0800956c(iVar7, 0);
            } while (iVar5 < *(s32 *)(p + 0x3c));
        }
    }
}

/* =========================================================================
 * 0x080390f8 -> SaveFile_ProcessInput
 * ========================================================================= */
void SaveFile_ProcessInput(s32 param_1)
{
    u8 *p = (u8 *)param_1;
    u16 uVar1;
    u32 uVar2;
    s32 iVar3;
    u32 *puVar4;
    u32 uVar5;
    s32 iVar6;
    u16 uStack_1a;

    KeyInput_Update(*DAT_080391e4);
    uVar2 = *DAT_080391e8;
    if ((uVar2 >> 0x10 & *(u32 *)(p + 0x34)) != 0) {
        WarpRoom_PrevPortal(param_1);
        BrightnessFade_IsActive(*DAT_080391ec, 0x3f, 0x100);
    }
    uStack_1a = (u16)(uVar2 >> 0x10);
    if (((u32)uStack_1a & *(u32 *)(p + 0x30)) != 0) {
        WarpRoom_NextPortal((void *)param_1);
        BrightnessFade_IsActive(*DAT_080391ec, 0x3f, 0x100);
    }
    iVar3 = (s32)DAT_080391f0;
    uVar2 = (u32)*(u16 *)(*(s32 *)(p + 0x10) * 2 + *(s32 *)(p + 0x28));
    if ((*(u16 *)(uVar2 * 0xc + (s32)DAT_080391f0 + 4) & uStack_1a) != 0) {
        SaveFile_DispatchAction(param_1, uVar2, uStack_1a);
    }
    uVar2 = (u32)DAT_080391f4;
    iVar6 = 0;
    if (0 < *(s32 *)(p + 0x14)) {
        do {
            if (iVar6 != *(s32 *)(p + 0x10)) {
                uVar5 = (u32)*(u16 *)(iVar6 * 2 + *(s32 *)(p + 0x28));
                puVar4 = (u32 *)(uVar5 * 0xc + iVar3);
                if (((*puVar4 & 0x20) != 0) &&
                    ((uVar1 = (u16)puVar4[1], uVar1 == uVar2 || ((uStack_1a & uVar1) != 0)))) {
                    SaveFile_DispatchAction(param_1, uVar5, uStack_1a);
                }
            }
            iVar6++;
        } while (iVar6 < *(s32 *)(p + 0x14));
    }
    if ((*(s32 *)(p + 0x1c) == 2) && (iVar3 = *(s32 *)(p + 8), iVar3 != 0)) {
        *(u32 *)(iVar3 + 0x1c) = 2;
        *(u32 *)(iVar3 + 0x20) = *(u32 *)(p + 0x20);
    }
}

/* =========================================================================
 * 0x080391f8 -> SaveFile_RenderFrame
 * ========================================================================= */
u32 SaveFile_RenderFrame(s32 *param_1)
{
    u32 *puVar1;
    u8 cVar2;
    u16 uVar3;
    s32 iVar5;
    u16 *puVar6;

    FUN_08007b8c(*DAT_08039238);
    FUN_08007488(*DAT_0803923c);
    puVar1 = DAT_08039240;
    FUN_08007670(*DAT_08039240);
    if (param_1[0x12] != 0) {
        FUN_0800763c(*puVar1, 0x200);
    }
    SaveFile_DrawSlots((s32)param_1);
    if (param_1[0x12] == 0) {
        uVar3 = 0x1040;
        puVar6 = (u16 *)DAT_08039288;
    } else {
        uVar3 = (u16)(uintptr_t)DAT_08039248;
        puVar6 = (u16 *)DAT_08039244;
    }
    *puVar6 = uVar3;
    puVar1 = DAT_0803928c;
    FUN_08007440(*DAT_0803928c);
    FrameLimiter_WaitForVBlank();
    Display_CommitDispcnt();
    FUN_080074a4(*puVar1);
    FUN_08007ae4(*DAT_08039290);
    FUN_08007514();

    if ((u32)param_1[1] < 5) {
        typedef u32 (*FrameHandler)(void);
        FrameHandler *table = (FrameHandler *)DAT_08039294;
        return table[param_1[1]]();
    }
    if ((param_1[1] != 0) && (iVar5 = *param_1, *param_1 = iVar5 + 1, 0xf < iVar5 + 1)) {
        param_1[1] = 0;
    }
    if (((param_1[0x12] != 0) && (param_1[1] != 2)) && ((param_1[1] != 1 || (*param_1 < 3)))) {
        cVar2 = FlashStorage_IsReady((void *)param_1[0x12]);
        if (((cVar2 != 0) && ((s8)param_1[0x15] != 0)) && (param_1[0x14] != -1)) {
            FlashStorage_FreeStreamBuffer((u32 *)param_1[0x12]);
            FlashStorage_InitStreamBuffer((u32 *)param_1[0x12], (u32 *)*(u32 *)(param_1[0x14] * 4 + (s32)DAT_080393dc), (u32)DAT_080393e0, 0xf0);
            param_1[0x14] = -1;
            *(s8 *)(param_1 + 0x15) = 0;
        }
        cVar2 = FlashStorage_IsReady((void *)param_1[0x12]);
        if (((cVar2 == 0) || ((s8)param_1[0x15] == 0)) &&
            (cVar2 = FlashStorage_CheckTimeout((void *)param_1[0x12]), cVar2 == 0)) {
            FlashStorage_DmaWriteChannel((void *)param_1[0x12], 0x05000000, 0x06000000, 0xf0);
            FlashStorage_StepStreamBuffer((u32 *)param_1[0x12]);
        }
    }
    FUN_08029390(*DAT_080393e4, 0);
    return 0;
}

/* =========================================================================
 * 0x080393e8 -> SaveFile_DrawSlots
 * ========================================================================= */
void SaveFile_DrawSlots(s32 param_1)
{
    u8 *p = (u8 *)param_1;
    s32 iVar1;
    u16 *puVar2;
    u32 *puVar3;
    s32 *piVar4;
    char *pcVar5;
    char cVar6;
    u32 uVar7;
    u32 uVar8;
    s32 iVar9;
    char *pcVar10;
    char *pcVar11;
    s32 iVar12;
    u16 *puVar13;
    u16 *puVar14;
    char local_140[256];
    u32 local_40;
    u32 local_3c;
    s32 local_38;
    u32 local_34;
    u32 *local_30;
    s32 local_2c;
    u32 *local_24;

    iVar1 = __umodsi3(*DAT_080394b0, 5);
    if (iVar1 == 0) {
        *(u32 *)(p + 0x18) = (*(s32 *)(p + 0x18) == 0) ? 1 : 0;
    }
    puVar2 = *(u16 **)(p + 0x2c);
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    iVar1 = 0;
    if (0 < *(s32 *)(p + 0x14)) {
        do {
            puVar3 = (u32 *)((u32)*(u16 *)(iVar1 * 2 + *(s32 *)(p + 0x28)) * 0xc + (s32)DAT_080394b4);
            if (((*(s32 *)(p + 0x48) == 0) || ((*puVar3 & 0x200) == 0)) ||
                (local_2c = iVar1 + 1, *(s32 *)(p + 0x50) == -1)) {
                iVar12 = *DAT_080394b8;
                uVar7 = *puVar3;
                if ((uVar7 & 0x100) != 0) {
                    iVar12 = *DAT_080394bc;
                }
                local_2c = iVar1 + 1;
                if (puVar3[2] != 0xffffffff) {
                    uVar8 = (u32)*puVar2;
                    puVar14 = puVar2 + 1;
                    if (uVar8 != 3) {
                        if (uVar8 < 4) {
                            if (uVar8 == 2) {
                                local_40 = (u32)*puVar14;
                                local_3c = (u32)puVar2[2];
                                puVar14 = puVar2 + 3;
                            }
                        } else {
                            puVar13 = puVar14;
                            if ((uVar8 == 4) || (puVar13 = puVar2, uVar8 == (u32)DAT_080394cc)) {
                                local_3c += 10;
                                puVar14 = puVar13;
                            }
                        }
                    }
                    puVar2 = puVar14;
                    if ((uVar7 & 0x40) == 0) {
                        if (((uVar7 & 2) == 0) || (local_2c = iVar1 + 1, *(s32 *)(p + 0x18) != 0)) {
                            local_2c = iVar1 + 1;
                            if ((iVar1 == *(s32 *)(p + 0x10)) && ((uVar7 & 0x10) == 0)) {
                                if (*(s32 *)(p + 0x18) == 0) {
                                    FUN_08029390(iVar12, 0);
                                } else {
                                    FUN_08029390(iVar12, 1);
                                }
                            } else {
                                FUN_08029390(iVar12, 0);
                            }
                            if ((*puVar3 & 0x80) == 0) {
                                pcVar5 = (char *)FUN_0802744c(puVar3[2]);
                            } else {
                                pcVar5 = (char *)SaveFile_HandleEvent((void *)param_1, local_140, *(u16 *)(iVar1 * 2 + *(s32 *)(p + 0x28)));
                            }
                            uVar7 = local_3c;
                            local_2c = iVar1 + 1;
                            if (pcVar5 != NULL) {
                                local_34 = local_40;
                                if ((*puVar3 & 8) != 0) {
                                    uVar8 = (u32)_call_via_r2((void *)(iVar12 + *(s16 *)(*(s32 *)(iVar12 + 0x138) + 0x20)), pcVar5, (void (*)(void *, void *))*(u32 *)(*(s32 *)(iVar12 + 0x138) + 0x24));
                                    uVar7 -= (uVar8 >> 1);
                                }
                                cVar6 = *pcVar5;
                                if (cVar6 != '\0') {
                                    piVar4 = (s32 *)(iVar12 + 0x138);
                                    do {
                                        local_24 = (u32 *)(iVar12 + 0x114);
                                        local_30 = (u32 *)(iVar12 + 0x118);
                                        pcVar10 = local_140;
                                        if (cVar6 == '\0') {
                                            pcVar11 = pcVar10;
                                            if (*pcVar5 == '\n') goto LAB_08039620;
                                        } else {
                                            pcVar10 = local_140;
                                            pcVar11 = local_140;
                                            if (cVar6 != '\n') {
                                                do {
                                                    *pcVar10 = cVar6;
                                                    pcVar5++;
                                                    pcVar10++;
                                                    cVar6 = *pcVar5;
                                                    if (cVar6 == '\0') break;
                                                } while (cVar6 != '\n');
                                                pcVar11 = pcVar10;
                                                if (*pcVar5 == '\n') goto LAB_08039620;
                                            } else {
LAB_08039620:
                                                pcVar5++;
                                            }
                                        }
                                        *pcVar11 = '\0';
                                        if ((*puVar3 & 4) != 0) {
                                            uVar8 = (u32)_call_via_r2((void *)(iVar12 + *(s16 *)(*piVar4 + 0x18)), local_140, (void (*)(void *, void *))*(u32 *)(*piVar4 + 0x1c));
                                            local_34 = local_40 - (uVar8 >> 1);
                                        }
                                        *local_24 = local_34;
                                        *local_30 = uVar7;
                                        _call_via_r2((void *)(iVar12 + *(s16 *)(*piVar4 + 0x10)), local_140, (void (*)(void *, void *))*(u32 *)(*piVar4 + 0x14));
                                        iVar1 = (s32)_call_via_r2((void *)(iVar12 + *(s16 *)(*piVar4 + 0x20)), local_140, (void (*)(void *, void *))*(u32 *)(*piVar4 + 0x24));
                                        uVar7 += iVar1;
                                        cVar6 = *pcVar5;
                                    } while (cVar6 != '\0');
                                }
                            }
                        }
                    } else {
                        iVar12 = local_38 * 4;
                        piVar4 = *(s32 **)(iVar12 + *(s32 *)(p + 0x38));
                        *piVar4 = local_40 << 8;
                        piVar4[1] = local_3c << 8;
                        FUN_08008e58();
                        iVar12 = *(s32 *)(iVar12 + *(s32 *)(p + 0x38));
                        iVar9 = *(s32 *)(iVar12 + 0x24);
                        _call_via_r1((void *)(iVar12 + *(s16 *)(iVar9 + 0x28)), (void (*)(void *))*(u32 *)(iVar9 + 0x2c));
                        local_38++;
                        local_2c = iVar1 + 1;
                    }
                }
            }
            iVar1 = local_2c;
        } while (local_2c < *(s32 *)(p + 0x14));
    }
    if ((*(s32 *)(p + 8) != 0) && (*(s8 *)(p + 0xc) != 0)) {
        SaveFile_DrawSlots(*(s32 *)(p + 8));
    }
}

/* =========================================================================
 * 0x080396ac -> SaveFile_DispatchAction
 * ========================================================================= */
u32 SaveFile_DispatchAction(s32 param_1, u32 param_2, u32 param_3)
{
    if (param_2 > 0x1f) {
        return 0;
    }
    typedef u32 (*ActionHandler)(s32, u32);
    ActionHandler *table = (ActionHandler *)DAT_080396c8;
    return table[param_2](param_1, param_3);
}

/* =========================================================================
 * 0x08039f80 -> SaveFile_HandleEvent
 * ========================================================================= */
u32 SaveFile_HandleEvent(void *param_1, void *param_2, s32 param_3)
{
    if ((u32)(param_3 - 0xd) < 0x15) {
        typedef u32 (*EventHandler)(void *, void *);
        EventHandler *table = (EventHandler *)DAT_08039f98;
        return table[param_3 - 0xd](param_1, param_2);
    }
    return 0;
}
