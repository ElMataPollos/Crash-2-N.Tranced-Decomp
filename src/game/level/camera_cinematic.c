/*
 * src/game/level/camera_cinematic.c
 *
 * Cámara Cinemática de Escenario, Scroll de Capas y Proyecciones 3D
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x0804a86c - 0x0804b5d4 (11 funciones).
 */

#include "game/ui/cinematic.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void  CameraCinematic_StreamBgTiles(s32 param_1, s32 param_2, s32 param_3);
extern void  FUN_08047970(s32 p1, u32 p2, u32 p3);
extern void  FUN_08047974(s32 p1, s32 p2, s32 p3, u32 p4);
extern void  FUN_0804bb48(s32 p1, u32 p2);
extern void  AtlasphereArena_InitReciprocalLut(void);
extern void *mem_alloc(u32 size, u32 flags);
extern void  mem_free(void *ptr);
extern void  AtlasphereArena_FreeLut(void);
extern void  FUN_080273e0(void *ptr);
extern void  FUN_0804bc00(u8 p1, u32 p2, u32 p3, void *p4, u8 p5, u32 p6);
extern void  CpuFastSet(const void *src, void *dst, u32 control);
extern void  Matrix3x3_Identity(void *matrix);
extern s32   __divsi3(s32 a, s32 b);
extern void  thunk_EXT_FUN_03000ed8(void *layer, s32 x, s32 y);
extern void  thunk_EXT_FUN_03000e40(void *layer, s32 x, s32 y);

/* Literales y punteros de datos de baserom.gba */
extern s32 DAT_0804a984[];
extern u32 DAT_0804aaf0[];
extern u32 *DAT_0804aaf4[];
extern s32 DAT_0804b130[];
extern u32 DAT_0804b134[];
extern u8  DAT_0804b138[];
extern s32 *DAT_0804b13c[];
extern u32 DAT_0804b140[];
extern u32 DAT_0804b144[];
extern u32 DAT_0804b148[];
extern u32 DAT_0804b14c[];
extern u32 DAT_0804b150[];
extern u32 DAT_0804b154[];
extern u32 DAT_0804b158[];
extern u32 DAT_0804b474[];
extern s32 *DAT_0804b478[];
extern u8  DAT_0804b47c[];
extern u32 *DAT_0804b520[];
extern u32 *DAT_0804b5a4[];
extern u32 DAT_0804b5a8[];

/* =========================================================================
 * 0x0804a86c -> CameraCinematic_SetScroll
 * ========================================================================= */
u32 CameraCinematic_SetScroll(s32 param_1, s32 param_2, s32 param_3)
{
    if (param_2 < 0) {
        param_2 = 0;
    } else if (*(s32 *)(param_1 + 0x24) < param_2) {
        param_2 = *(s32 *)(param_1 + 0x24);
    }
    if (param_3 < 0) {
        param_3 = 0;
    } else if (*(s32 *)(param_1 + 0x28) < param_3) {
        param_3 = *(s32 *)(param_1 + 0x28);
    }
    *(s32 *)(param_1 + 0x1c) = param_2;
    *(s32 *)(param_1 + 0x20) = param_3;
    param_2 = param_2 >> 8;
    param_3 = param_3 >> 8;
    if (*(s32 *)(param_1 + 0xc) != 0) {
        CameraCinematic_StreamBgTiles(*(s32 *)(param_1 + 0xc), param_2, param_3);
    }
    if (*(s32 *)(param_1 + 0x10) != 0) {
        CameraCinematic_StreamBgTiles(*(s32 *)(param_1 + 0x10), param_2, param_3);
    }
    if (*(s32 *)(param_1 + 0x14) != 0) {
        CameraCinematic_StreamBgTiles(*(s32 *)(param_1 + 0x14), param_2, param_3);
    }
    if (*(s32 *)(param_1 + 0x18) != 0) {
        CameraCinematic_StreamBgTiles(*(s32 *)(param_1 + 0x18), param_2, param_3);
    }
    return 0;
}

/* =========================================================================
 * 0x0804a914 -> CameraCinematic_StepPosition
 * ========================================================================= */
u32 CameraCinematic_StepPosition(s32 param_1, s32 param_2, s32 param_3)
{
    s32 iVar1;

    if (param_2 < 0) {
        param_2 = 0;
    } else if (*(s32 *)(param_1 + 0x24) < param_2) {
        param_2 = *(s32 *)(param_1 + 0x24);
    }
    if (param_3 < 0) {
        param_3 = 0;
    } else if (*(s32 *)(param_1 + 0x28) < param_3) {
        param_3 = *(s32 *)(param_1 + 0x28);
    }
    param_2 = param_2 - *(s32 *)(param_1 + 0x1c);
    param_3 = param_3 - *(s32 *)(param_1 + 0x20);
    iVar1 = 0x1000;
    if ((0x1000 < param_2) || (iVar1 = DAT_0804a984[0], param_2 < (s32)DAT_0804a984[0])) {
        param_2 = iVar1;
    }
    iVar1 = 0x1000;
    if ((0x1000 < param_3) || (iVar1 = DAT_0804a984[0], param_3 < (s32)DAT_0804a984[0])) {
        param_3 = iVar1;
    }
    *(s32 *)(param_1 + 0x1c) = *(s32 *)(param_1 + 0x1c) + param_2;
    *(s32 *)(param_1 + 0x20) = *(s32 *)(param_1 + 0x20) + param_3;
    return 0;
}

/* =========================================================================
 * 0x0804a988 -> CameraCinematic_ClampBounds
 * ========================================================================= */
u32 CameraCinematic_ClampBounds(s32 param_1, s32 *param_2, s32 *param_3)
{
    s32 iVar1;
    s32 iVar2;

    iVar1 = *param_2;
    iVar2 = *param_3;
    if (iVar1 < 0) {
        iVar1 = 0;
    } else if (*(s32 *)(param_1 + 0x24) < iVar1) {
        iVar1 = *(s32 *)(param_1 + 0x24);
    }
    if (iVar2 < 0) {
        iVar2 = 0;
    } else if (*(s32 *)(param_1 + 0x28) < iVar2) {
        iVar2 = *(s32 *)(param_1 + 0x28);
    }
    *param_2 = iVar1;
    *param_3 = iVar2;
    return 0;
}

/* =========================================================================
 * 0x0804aa6c -> CameraCinematic_Destroy
 * ========================================================================= */
u32 CameraCinematic_Destroy(s32 param_1, u32 param_2)
{
    s32 iVar1;

    *(u32 *)(param_1 + 4) = (u32)DAT_0804aaf0[0];
    *(u32 *)DAT_0804aaf4[0] = 0;
    iVar1 = *(s32 *)(param_1 + 0x18);
    if (iVar1 != 0) {
        FUN_08047970(iVar1 + *(s16 *)(*(s32 *)(iVar1 + 0x28) + 8), 3,
                     *(u32 *)(*(s32 *)(iVar1 + 0x28) + 0xc));
    }
    iVar1 = *(s32 *)(param_1 + 0x14);
    if (iVar1 != 0) {
        FUN_08047970(iVar1 + *(s16 *)(*(s32 *)(iVar1 + 0x28) + 8), 3,
                     *(u32 *)(*(s32 *)(iVar1 + 0x28) + 0xc));
    }
    iVar1 = *(s32 *)(param_1 + 0x10);
    if (iVar1 != 0) {
        FUN_08047970(iVar1 + *(s16 *)(*(s32 *)(iVar1 + 0x28) + 8), 3,
                     *(u32 *)(*(s32 *)(iVar1 + 0x28) + 0xc));
    }
    iVar1 = *(s32 *)(param_1 + 0xc);
    if (iVar1 != 0) {
        FUN_08047970(iVar1 + *(s16 *)(*(s32 *)(iVar1 + 0x28) + 8), 3,
                     *(u32 *)(*(s32 *)(iVar1 + 0x28) + 0xc));
    }
    if (*(s32 *)(param_1 + 8) != 0) {
        FUN_0804bb48(*(s32 *)(param_1 + 8), 3);
    }
    CinematicDirector_DestroyNode(param_1, param_2);
    return 0;
}

/* =========================================================================
 * 0x0804ab0c -> CameraCinematic_TransformLight
 * ========================================================================= */
u32 CameraCinematic_TransformLight(s32 param_1)
{
    char *pcVar1;
    char *pcVar2;
    char *pcVar3;

    pcVar1 = (char *)(param_1 + 0xb8);
    pcVar3 = (char *)(param_1 + 0xb9);
    pcVar2 = (char *)(param_1 + 0xba);
    *(char *)(param_1 + 0x6c) =
         (char)((s32)*pcVar1 * (*(s32 *)(param_1 + 0x70) >> 8) +
                (s32)*pcVar3 * (*(s32 *)(param_1 + 0x7c) >> 8) +
                (s32)*pcVar2 * (*(s32 *)(param_1 + 0x88) >> 8) >> 0x16);
    *(char *)(param_1 + 0x6d) =
         (char)((s32)*pcVar1 * (*(s32 *)(param_1 + 0x74) >> 8) +
                (s32)*pcVar3 * (*(s32 *)(param_1 + 0x80) >> 8) +
                (s32)*pcVar2 * (*(s32 *)(param_1 + 0x8c) >> 8) >> 0x16);
    *(char *)(param_1 + 0x6e) =
         (char)((s32)*pcVar1 * (*(s32 *)(param_1 + 0x78) >> 8) +
                (s32)*pcVar3 * (*(s32 *)(param_1 + 0x84) >> 8) +
                (s32)*pcVar2 * (*(s32 *)(param_1 + 0x90) >> 8) >> 0x16);
    return 0;
}

/* =========================================================================
 * 0x0804ae18 -> CameraCinematic_InitArena
 * ========================================================================= */
u64 CameraCinematic_InitArena(s32 *param_1, void *param_2, s32 param_3)
{
    u8 stack_buf[0x260];
    u8 *puVar14 = stack_buf;
    u8 *puVar15 = stack_buf;
    u8 bVar1;
    u8 *pbVar3;
    s32 *piVar4;
    s32 iVar5;
    u32 uVar6;
    s32 iVar7;
    s32 iVar8;
    u8 *puVar9;
    s32 iVar10;
    s32 iVar11;
    s32 iVar12;
    s32 iVar13;
    s32 v_1e0;
    s32 v_1e8;
    s32 v_1ec;
    s32 v_1f0;
    s32 v_1f4;
    s32 v_1f8;
    s32 v_1fc;
    s32 *v_200;
    s32 *v_204;
    s32 *v_208;
    s32 *v_20c;
    s32 *v_210;
    s32 *v_214;
    s32 *v_218;
    s32 *v_21c;
    s32 *v_220;
    s32 *v_224;
    s32 *v_228;
    s32 v_22c;
    s32 v_230;
    s32 *v_234;
    s32 *v_238;
    s32 *v_23c;

    param_1[0x31] = (s32)DAT_0804b134[0];
    if ((*(u8 *)DAT_0804b138 == 0) && (*(u8 *)(DAT_0804b138 + 1) == 0)) {
        AtlasphereArena_InitReciprocalLut();
        piVar4 = (s32 *)DAT_0804b13c;
        iVar5 = (s32)(uintptr_t)mem_alloc(0x1000, 0x80000000);
        *piVar4 = iVar5;
    }
    pbVar3 = (u8 *)DAT_0804b138;
    bVar1 = *(u8 *)DAT_0804b138;
    *param_1 = -((s32)-(u32)bVar1 >> 0x1f);
    pbVar3[-((s32)-(u32)bVar1 >> 0x1f)] = 1;
    *(s32 **)(*param_1 * 4 + DAT_0804b140[0]) = param_1;
    param_1[3] = param_3;
    param_1[8] = *(s32 *)((uintptr_t)param_2 + 4);
    param_1[4] = DAT_0804b144[0];
    param_1[5] = 0x30;
    param_1[6] = DAT_0804b148[0];
    param_1[7] = 0x30;
    iVar5 = *(s32 *)((uintptr_t)param_2 + 8);
    *(u8 *)(param_1 + 0xd) = *(u8 *)(iVar5 + 0xc);
    *(u8 *)((intptr_t)param_1 + 0x35) = *(u8 *)(iVar5 + 0xc);
    *(u8 *)((intptr_t)param_1 + 0x36) = *(u8 *)(iVar5 + 0x10);
    param_1[0xe] = iVar5 + *(s32 *)(iVar5 + 0x14);
    CameraCinematic_SetKeyframes((s32)(uintptr_t)param_1, (u8 *)(iVar5 + *(s32 *)(iVar5 + 0x18)));
    CinematicDirector_UpdatePaletteSlice((s32)(uintptr_t)puVar14, 0, 0x100);
    *(u8 *)((intptr_t)param_1 + 10) = 0x57 - (char)*param_1;
    param_1[9] = *(s32 *)((uintptr_t)param_2 + 0x28);
    *(u16 *)(stack_buf + (u32)*(u8 *)((intptr_t)param_1 + 10) * 2) =
        (u16)(*(u8 *)(*(s32 *)((uintptr_t)param_2 + 0x28)) >> 3) |
        (u16)(*(u8 *)(*(s32 *)((uintptr_t)param_2 + 0x28) + 2) >> 3) << 10 |
        (u16)(*(u8 *)(*(s32 *)((uintptr_t)param_2 + 0x28) + 1) >> 3) << 5;
    iVar5 = *param_1 * 0x54;
    v_1f0 = 0;
    v_228 = (s32 *)((intptr_t)param_1 + 0xbb);
    v_234 = param_1 + 0x1c;
    v_21c = param_1 + 0x2e;
    v_220 = (s32 *)((intptr_t)param_1 + 0xb9);
    v_224 = (s32 *)((intptr_t)param_1 + 0xba);
    v_238 = param_1 + 0x25;
    v_23c = param_1 + 0x26;
    v_200 = param_1 + 0x27;
    v_204 = param_1 + 0x28;
    v_208 = param_1 + 0x29;
    v_20c = param_1 + 0x2a;
    v_210 = param_1 + 0x2b;
    v_214 = param_1 + 0x2c;
    v_218 = param_1 + 0x2d;
    do {
        iVar11 = (s32)(uintptr_t)param_2 + v_1f0 * 4;
        uVar6 = (u32)DAT_0804b14c[0] & (u32)v_1e8 | (u32)*(u8 *)(iVar11 + 0xc);
        v_1e8 = uVar6;
        v_1e8 = uVar6 & DAT_0804b150[0] | (u32)*(u8 *)(iVar11 + 0xd) << 0x10;
        v_1ec = DAT_0804b14c[0] & (u32)v_1ec | (u32)*(u8 *)(iVar11 + 0xe);
        v_1f4 = 0;
        v_230 = v_1f0 << 1;
        v_22c = v_1f0 + 1;
        v_1f8 = v_1e8 & 0xffff;
        v_1fc = v_1ec & 0xffff;
        iVar11 = DAT_0804b154[0];
        do {
            iVar7 = __divsi3(iVar11 * v_1f8, 0xc);
            iVar8 = __divsi3(iVar11 * ((u32)v_1e8 >> 0x10), 0xc);
            uVar6 = (u32)__divsi3(iVar11 * v_1fc, 0xc);
            iVar13 = iVar11 + 0x6a;
            iVar12 = (v_230 + v_1f0) * 4 + iVar5 + 0x58;
            iVar10 = v_1f4;
            *(u16 *)(stack_buf + (iVar12 + iVar10) * 2) =
                (u16)(((uVar6 & 0xffffff) >> 0xb) << 10) |
                (u16)(((iVar8 >> 8 & 0xffffU) >> 3) << 5) | (u16)((iVar7 >> 8 & 0xffffU) >> 3);
            iVar7 = __divsi3(iVar13 * v_1f8, 0xc);
            iVar8 = __divsi3(iVar13 * ((u32)v_1e8 >> 0x10), 0xc);
            uVar6 = (u32)__divsi3(iVar13 * v_1fc, 0xc);
            iVar11 = iVar11 + 0xd4;
            *(u16 *)(stack_buf + (iVar12 + iVar10 + 1) * 2) =
                (u16)(((uVar6 & 0xffffff) >> 0xb) << 10) |
                (u16)(((iVar8 >> 8 & 0xffffU) >> 3) << 5) | (u16)((iVar7 >> 8 & 0xffffU) >> 3);
            iVar7 = v_1f4;
            v_1f4 = iVar7 + 2;
        } while (iVar7 + 2 < 0xc);
        v_1f0 = v_22c;
    } while (v_22c < 7);
    CinematicDirector_SetPaletteBuffer(puVar15, 0, 0x100);
    puVar9 = (u8 *)v_228;
    *puVar9 = (char)(iVar5 + 0x58 >> 1);
    puVar9[1] = (char)(iVar5 + 100 >> 1);
    puVar9[2] = (char)(iVar5 + 0x70 >> 1);
    puVar9[3] = (char)(iVar5 + 0x7c >> 1);
    puVar9[4] = (char)(iVar5 + 0x88 >> 1);
    puVar9[5] = (char)(iVar5 + 0x94 >> 1);
    puVar9[6] = (char)(iVar5 + 0xa0 >> 1);
    iVar5 = *(s32 *)DAT_0804b13c;
    param_1[1] = iVar5;
    v_1e0 = 0;
    CpuFastSet(&v_1e0, (void *)iVar5, DAT_0804b158[0]);
    Matrix3x3_Identity(v_234);
    *(u8 *)v_21c = 0x2d;
    *(u8 *)v_220 = 0;
    *(u8 *)v_224 = 0x2d;
    *(u32 *)v_238 = 0xc0000000;
    *(u32 *)v_23c = 0x40000000;
    *(u32 *)v_200 = 0;
    *(u32 *)v_204 = 0x20000000;
    *(u32 *)v_208 = 0x20000000;
    *(u32 *)v_20c = 0xc0000000;
    *(u32 *)v_210 = 0xc0000000;
    *(u32 *)v_214 = 0xc0000000;
    *(u32 *)v_218 = 0;
    param_1[0xb] = 0;
    return (u64)(uintptr_t)param_1;
}

/* =========================================================================
 * 0x0804b3f0 -> CameraCinematic_SetKeyframes
 * ========================================================================= */
void CameraCinematic_SetKeyframes(s32 param_1, u8 *param_2)
{
    *(u8 *)(param_1 + 0x3c) = *param_2;
    *(u8 *)(param_1 + 0x3d) = param_2[1];
    *(u8 *)(param_1 + 0x3e) = param_2[2];
    *(u8 **)(param_1 + 0x40) = param_2 + 4;
    *(u8 **)(param_1 + 0x44) = param_2 + 4 + ((s32)(*(u8 *)(param_1 + 0x34) + 3) >> 2) * 0xc;
}

/* =========================================================================
 * 0x0804b420 -> CameraCinematic_FreeArena
 * ========================================================================= */
u32 CameraCinematic_FreeArena(s32 *param_1, u32 param_2)
{
    s32 *piVar1;
    char *pcVar2;

    param_1[0x31] = (s32)DAT_0804b474[0];
    piVar1 = (s32 *)DAT_0804b478[0];
    if (param_1[1] != *(s32 *)DAT_0804b478[0]) {
        mem_free((void *)param_1[1]);
    }
    pcVar2 = (char *)DAT_0804b47c;
    ((char *)DAT_0804b47c)[*param_1] = '\0';
    if ((*pcVar2 == '\0') && (pcVar2[1] == '\0')) {
        mem_free((void *)*piVar1);
        *piVar1 = 0;
        AtlasphereArena_FreeLut();
    }
    if ((param_2 & 1) != 0) {
        FUN_080273e0(param_1);
    }
    return 0;
}

/* =========================================================================
 * 0x0804b4f4 -> CameraCinematic_RenderFrame
 * ========================================================================= */
u32 CameraCinematic_RenderFrame(s32 param_1, u8 param_2, void *param_3)
{
    FUN_0804bc00(param_2, *(u32 *)(param_1 + 0x30), *(u32 *)(param_1 + 0x18), param_3,
                 *(u8 *)(param_1 + 0x28), *(u32 *)DAT_0804b520[0]);
    return 0;
}

/* =========================================================================
 * 0x0804b588 -> CameraCinematic_ClearBuffer
 * ========================================================================= */
u32 CameraCinematic_ClearBuffer(void)
{
    u32 local_8 = 0;
    CpuFastSet(&local_8, (void *)*(u32 *)DAT_0804b5a4[0], DAT_0804b5a8[0]);
    return 0;
}

/* =========================================================================
 * 0x0804b5d4 -> CameraCinematic_StreamBgTiles
 * ========================================================================= */
u64 CameraCinematic_StreamBgTiles(s32 param_1, s32 param_2, s32 param_3)
{
    u16 uVar1;
    s32 iVar2;
    s32 iVar3;
    s32 iVar4;

    iVar2 = *(s32 *)(param_1 + 0x20);
    while (iVar3 = iVar2, iVar3 <= *(s32 *)(param_1 + 0x24)) {
        iVar4 = *(s32 *)(param_1 + 0x18);
        iVar2 = iVar3 + 1;
        if (iVar4 <= *(s32 *)(param_1 + 0x1c)) {
            do {
                thunk_EXT_FUN_03000ed8((void *)param_1, iVar4, iVar3);
                iVar4 = iVar4 + 1;
            } while (iVar4 <= *(s32 *)(param_1 + 0x1c));
        }
    }
    iVar2 = param_2;
    if (param_2 < 0) {
        iVar2 = param_2 + 0xf;
    }
    *(s32 *)(param_1 + 0x18) = iVar2 >> 4;
    iVar2 = param_3;
    if (param_3 < 0) {
        iVar2 = param_3 + 0xf;
    }
    *(s32 *)(param_1 + 0x20) = iVar2 >> 4;
    iVar3 = param_2 + 0xef;
    if (iVar3 < 0) {
        iVar3 = param_2 + 0xfe;
    }
    *(s32 *)(param_1 + 0x1c) = iVar3 >> 4;
    iVar3 = param_3 + 0x9f;
    if (iVar3 < 0) {
        iVar3 = param_3 + 0xae;
    }
    *(s32 *)(param_1 + 0x24) = iVar3 >> 4;
    iVar4 = *(s32 *)(*(s32 *)(param_1 + 0xc) + 0x9c);
    FUN_08047974(*(s32 *)(param_1 + 0xc) + (s32)*(s16 *)(iVar4 + 0x10), iVar2 >> 4, iVar3 >> 4,
                 *(u32 *)(iVar4 + 0x14));
    iVar2 = *(s32 *)(param_1 + 0x20);
    while (iVar3 = iVar2, iVar3 <= *(s32 *)(param_1 + 0x24)) {
        iVar4 = *(s32 *)(param_1 + 0x18);
        iVar2 = iVar3 + 1;
        if (iVar4 <= *(s32 *)(param_1 + 0x1c)) {
            do {
                thunk_EXT_FUN_03000e40((void *)param_1, iVar4, iVar3);
                iVar4 = iVar4 + 1;
            } while (iVar4 <= *(s32 *)(param_1 + 0x1c));
        }
    }
    **(s16 **)(param_1 + 4) = (s16)param_2;
    uVar1 = *(u16 *)(*(s32 *)(param_1 + 4) + 2);
    *(s16 *)(*(s32 *)(param_1 + 4) + 2) = (s16)param_3;
    return (u64)uVar1;
}
