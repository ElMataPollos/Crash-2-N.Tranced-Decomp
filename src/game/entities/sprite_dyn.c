/*
 * src/game/entities/sprite_dyn.c
 *
 * Gestor de Entidades Dinámicas, Sprites Dinámicos y Sondeo de Terreno
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1:1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x08024000 - 0x08027280 y 0x0802744C - 0x08027E2C (62 funciones).
 */

#include "core.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/entities/sprite_dyn.h"

/* Tipos auxiliares y macros de compatibilidad con Ghidra */
#ifndef CONCAT44
#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
#endif

typedef u8  undefined1;
typedef u16 undefined2;
typedef u32 undefined4;
typedef u64 undefined8;
typedef void (*code)(void);

/* Declaraciones de funciones externas del motor y juego */
extern void _call_via_r1(void *arg, void *func);
extern s32  _call_via_r2(void *arg1, s32 arg2, void *func);
extern s32  _call_via_r3(void *arg1, s32 arg2, s32 arg3, void *func);
extern void FUN_08008958(void *dst, void *src);
extern void FUN_08008e58(void *node);
extern void FUN_0800956c(void *obj, s32 mode);
extern u32  FUN_08009584(void *obj);
extern void FUN_08009620(void *obj);
extern void FUN_0800962c(void *obj);
extern void FUN_0800971c(void *obj, u32 arg1, s32 arg2);
extern void FUN_08009d00(void *mgr, void *obj);
extern void *FUN_0800ad0c(void *mgr, s32 x, s32 y, s32 z);
extern void FUN_0800cdf8(void);
extern void *FUN_0800ea68(void);
extern void FUN_080282a0(void *group);
extern void FUN_080283a0(void *group);
extern void FUN_08028788(void *group);
extern void FUN_080288a8(void *group);
extern u32  SpriteObj_GetFrame(void *pipeline, u32 frameIdx);
extern void *PaletteCache_GetBuffer(void *cache, u32 id);
extern void PaletteCache_FindOrAlloc(void *cache, void *buf);
extern void MagmaSphere_SetCameraTarget(void *ctx, s32 target);
extern void MagmaSphere_SetSubState(void *ctx, u8 subState);
extern s32  MagmaSphere_GetCameraTarget(void *ctx);
extern s32  MagmaSphere_GetArenaIndex(void *ctx);
extern u8   MagmaSphere_GetFlagA0(void *ctx);
extern u8   MagmaSphere_GetFlagA4(void *ctx);
extern s32  MagmaSphere_GetArenaTimeLimit(void *ctx);
extern u8   MagmaSphere_CheckStatusFlags(void *ctx);
extern s32  MagmaSphere_GetSlopeX(void *ctx);
extern s32  MagmaSphere_GetSlopeY(void *ctx);
extern s32  MagmaSphere_GetSlopeZ(void *ctx);
extern s32  LevelTransition_CalcVolume(s32 slope, s32 step);
extern u32  __umodsi3(u32 a, u32 b);

/* Literales y variables de memoria mapeadas (EWRAM / ROM) */
#define DAT_080248e0 ((void *)0x087F988C)
#define DAT_08024aa8 0x00001024
#define DAT_08024abc 0x00001028
#define DAT_08024ad0 0x0000102C
#define DAT_08024ae4 0x00001030
#define DAT_08024af8 0x00001034
#define DAT_08024b0c 0x00001038
#define DAT_08024b20 0x0000103C
#define DAT_08024b48 0x00001044
#define DAT_08024b5c 0x00001048
#define DAT_08024b70 0x0000104C
#define DAT_08024b84 0x00001050
#define DAT_08024b98 0x00001054
#define DAT_08024bac 0x00001058
#define DAT_08024bf8 0x0000105C
#define DAT_08024cb8 ((void *)0x081D0E14)
#define DAT_08024d80 ((void *)0x081D0E14)
#define DAT_08024d98 ((void *)0x081D0E1C)
#define DAT_08024db4 ((void *)0x081D0E24)
#define DAT_08024de4 ((void *)0x081D0E2C)
#define DAT_08024eb0 ((void *)0x081D0E10)
#define DAT_08024ed4 ((void *)0x081D0E10)
#define DAT_08024ef8 ((void *)0x081D0E10)
#define DAT_08024f2c ((void *)0x081D0E10)
#define DAT_08025934 (*(void **)0x02000EA4)
#define DAT_08025938 0x0000FFFF
#define DAT_0802593c (*(void **)0x02000E80)
#define DAT_08025940 (*(void **)0x02000EC0)
#define DAT_080259b8 ((void *)0x081CE4A4)
#define DAT_08025a80 ((void *)0x081CE4A4)
#define DAT_08025a84 (*(void **)0x02000EC4)
#define DAT_08025aa8 (*(void **)0x02000EC8)
#define DAT_080260ec 0x0000041F
#define DAT_08026578 ((void *)0x087F9904)
#define DAT_0802657c ((void *)0x087F98B4)
#define DAT_08026628 0x00004808
#define DAT_0802662c 0x000001FF
#define DAT_08026630 0x00004408
#define DAT_0802672c 0x00003FFF
#define DAT_08026730 0x00004808
#define DAT_08026734 0x00004408
#define DAT_08026f40 0xFFFFE556
#define DAT_08026f44 0xFFFFED8A
#define DAT_08026f50 0x00001276
#define DAT_08026f54 0xFFFFF000
#define DAT_08026fa8 (*(void **)0x02000EA4)
#define DAT_08026fac 0xFFFF8800
#define DAT_08026fb0 0xFFFFB000
#define DAT_08026fdc 0xFFFFE556
#define DAT_08026fe0 0xFFFFFF00
#define DAT_08027010 0x00001AA9
#define DAT_08027014 0xFFFFD800
#define DAT_08027018 0xFFFFFF00
#define DAT_08027048 0x000027FF
#define DAT_0802704c 0xFFFFFF00
#define DAT_08027070 0xFFFFFF00
#define DAT_0802715c 0xFFFFD800
#define DAT_0802719c 0xFFFFE556
#define DAT_080271b8 ((void *)0x080271BC)
#define DAT_08027228 (*(void **)0x02000EA4)
#define DAT_0802722c 0xFFFF8800
#define DAT_08027230 0xFFFFB000
#define DAT_08027274 (*(void **)0x02000EA4)
#define DAT_08027278 0xFFFF8800
#define DAT_0802727c 0xFFFFB000
#define DAT_0802733c (*(void **)0x02000E70)
#define DAT_08027460 (*(void **)0x020001D8)
#define DAT_08027464 (*(void **)0x020001F0)
#define DAT_080274e8 (*(void **)0x020001CC)
#define DAT_080276a8 ((void *)0x081DEA40)
#define DAT_080276d8 ((void *)0x087F99C4)
#define DAT_080276dc (*(void **)0x02000E70)
#define DAT_08027710 (*(void **)0x02000E68)
#define DAT_0802773c (*(void **)0x020001F8)
#define DAT_08027a20 (*(void **)0x02000E80)
#define DAT_08027a24 0x00000514
#define DAT_08027a28 ((void *)0x081DEA4C)
#define DAT_08027a2c 0x00000554
#define DAT_08027a30 0x00000549
#define DAT_08027a34 (*(void **)0x02000E70)
#define DAT_08027a38 0x00000898
#define DAT_08027a78 ((void *)0x08027A7C)
#define DAT_08027b1c (*(void **)0x02000E70)
#define DAT_08027c18 ((void *)0x081DEC14)
#define DAT_08027c60 ((void *)0x081DEC3A)
#define DAT_08027c64 0x040000D4
#define DAT_08027c68 0x85000009
#define DAT_08027ca8 (*(void **)0x020001F8)
#define DAT_08027cac (*(void **)0x02000E70)
#define DAT_08027cdc 0x00000D48
#define DAT_08027d68 (*(void **)0x02000E70)
#define DAT_08027e10 (*(void **)0x020001F8)
#define DAT_08027e14 ((void *)0x081DEAE4)
#define DAT_08027e18 0x00000898
#define DAT_08027e1c 0x000008D8
#define DAT_08027e20 (*(void **)0x02000E70)
#define DAT_08027e24 0x000008FC
#define DAT_08027e28 0x0000093C
#define DAT_08027ec0 (*(void **)0x020001F8)
#define DAT_08027ec4 (*(void **)0x02000E70)
#define DAT_08027ec8 0x000005DC
#define DAT_08027ecc 0x000006A4
#define DAT_08027ed0 0x00000834
#define DAT_08027ed4 0x0000076C
#define DAT_08027f50 0x000005DC
#define DAT_08027f54 0x000006A4
#define DAT_08027f58 0x00000834
#define DAT_08027f5c 0x0000076C
#define DAT_08027fd0 0x000005DC
#define DAT_08027fd4 0x000006A4
#define DAT_08027fd8 0x00000834
#define DAT_08027fdc 0x0000076C
#define DAT_08028058 0x000005DC
#define DAT_0802805c 0x000006A4
#define DAT_08028060 0x00000834
#define DAT_08028064 0x0000076C
#define DAT_0802827c 0x000007AC
#define DAT_08028280 (*(void **)0x02000E70)
#define DAT_08028284 0x000005DC
#define DAT_08028288 0x0000061C
#define DAT_0802828c 0x000006A4
#define DAT_08028290 0x000006E4
#define DAT_08028294 0x00000834
#define DAT_08028298 0x00000874
#define DAT_0802829c 0x0000076C

/* Tablas de salto de máquinas de estado */
static const code s_dyn_state_jt_080271b8[5] = {
    (code)0x080271BC,
    (code)0x080271D0,
    (code)0x080271D8,
    (code)0x080271EE,
    (code)0x08027204
};
#undef DAT_080271b8
#define DAT_080271b8 ((void *)s_dyn_state_jt_080271b8)

/* ========================================================================= */
/* 0x0802449C: Probe_DecompressTileMap */
/* ========================================================================= */
undefined4 Probe_DecompressTileMap(int param_1,int param_2,int param_3)



{

  u16 uVar1;

  short sVar2;

  u32 uVar3;

  u16 *puVar4;

  u16 *puVar5;

  u32 uVar6;

  u32 uVar7;

  u32 uVar8;

  int iVar9;
  iVar9 = 0x7f;

  uVar7 = 0;

  puVar4 = (u16 *)

           (*(int *)(param_1 + 4) + (u32)*(u16 *)(param_2 * 2 + *(int *)(param_1 + 4)) * 4);

  do {

    uVar3 = (u32)(u8)*puVar4;

    puVar5 = puVar4 + 1;

    if ((*puVar4 & 0x8000) == 0) {

      if ((*puVar4 & 0x4000) == 0) {

        iVar9 = iVar9 - uVar3;

        do {

          *(u16 *)((((int)uVar7 >> 4) * 0x40 + (uVar7 & 0xf)) * 2 + param_3) = *puVar5;

          puVar5 = puVar5 + 1;

          uVar7 = uVar7 + 1;

          uVar3 = uVar3 - 1 & 0xffff;

        } while (uVar3 != 0);

      }

      else {

        iVar9 = iVar9 - uVar3;

        uVar6 = (u32)*puVar5;

        *(u16 *)((((int)uVar7 >> 4) * 0x40 + (uVar7 & 0xf)) * 2 + param_3) = *puVar5;

        uVar3 = uVar3 - 1 & 0xffff;

        puVar5 = puVar4 + 2;

        uVar7 = uVar7 + 1;

        do {

          uVar8 = uVar7;

          puVar4 = puVar5;

          uVar1 = *puVar4;

          puVar5 = puVar4 + 1;

          sVar2 = (short)uVar6 + (short)(char)uVar1;

          *(short *)(((uVar8 & 0xf) + ((int)uVar8 >> 4) * 0x40) * 2 + param_3) = sVar2;

          uVar7 = (int)sVar2 + ((int)((u32)uVar1 << 0x10) >> 0x18);

          uVar6 = uVar7 & 0xffff;

          sVar2 = (short)uVar7;

          *(short *)((((int)(uVar8 + 1) >> 4) * 0x40 + (uVar8 + 1 & 0xf)) * 2 + param_3) = sVar2;

          uVar7 = uVar8 + 2;

          uVar3 = uVar3 - 2 & 0xffff;

        } while (1 < uVar3);

        if (uVar3 != 0) {

          uVar1 = *puVar5;

          puVar5 = puVar4 + 2;

          *(short *)((((int)uVar7 >> 4) * 0x40 + (uVar7 & 0xf)) * 2 + param_3) = sVar2 + (char)uVar1

          ;

          uVar7 = uVar8 + 3;

        }

      }

    }

    else {

      uVar1 = *puVar5;

      puVar5 = puVar4 + 2;

      iVar9 = iVar9 - uVar3;

      do {

        *(u16 *)((((int)uVar7 >> 4) * 0x40 + (uVar7 & 0xf)) * 2 + param_3) = uVar1;

        uVar7 = uVar7 + 1;

        uVar3 = uVar3 - 1 & 0xffff;

      } while (uVar3 != 0);

    }

    puVar4 = puVar5;

  } while (-1 < iVar9);

  return;

}

/* ========================================================================= */
/* 0x080245DC: Probe_UpdateMapScroll */
/* ========================================================================= */
undefined4 Probe_UpdateMapScroll(int param_1,int *param_2)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;
  iVar3 = *param_2 >> 7;

  iVar4 = param_2[1] >> 6;

  iVar1 = *(int *)(param_1 + 0xc);

  iVar2 = *(int *)(param_1 + 0x10);

  if (iVar1 < iVar3) {

    Probe_DecompressCol(param_1,iVar1 + 4);

    *(u8 *)(param_1 + 0x14) = *(char *)(param_1 + 0x14) + 1U & 3;

  }

  else if (iVar3 < iVar1) {

    *(u8 *)(param_1 + 0x14) = *(char *)(param_1 + 0x14) - 1U & 3;

    Probe_DecompressCol(param_1,iVar1 + -1);

  }

  *(int *)(param_1 + 0xc) = iVar3;

  if (iVar2 < iVar4) {

    Probe_DecompressRow(param_1,iVar2 + 4);

    *(u8 *)(param_1 + 0x15) = *(char *)(param_1 + 0x15) + 1U & 3;

  }

  else if (iVar4 < iVar2) {

    *(u8 *)(param_1 + 0x15) = *(char *)(param_1 + 0x15) - 1U & 3;

    Probe_DecompressRow(param_1,iVar2 + -1);

  }

  *(int *)(param_1 + 0x10) = iVar4;

  return;

}

/* ========================================================================= */
/* 0x08024654: Probe_GetScreenTileCoord */
/* ========================================================================= */
undefined8 Probe_GetScreenTileCoord(int param_1,int param_2,int param_3,uint *param_4)



{

  u8 bVar1;

  int iVar2;

  int iVar3;
  iVar3 = *(int *)(param_1 + 0xc);

  bVar1 = *(u8 *)(param_1 + 0x14);

  iVar2 = *(int *)(param_1 + 8);

  *param_4 = param_3 + *(int *)(param_1 + 0x10) * -8 + (u32)*(u8 *)(param_1 + 0x15) * 8 & 0x1f;

  return iVar2 + (param_2 + iVar3 * -0x10 + (u32)bVar1 * 0x10 & 0x3f) * 2;

}

/* ========================================================================= */
/* 0x080246E4: Probe_DecompressRow */
/* ========================================================================= */
undefined4 Probe_DecompressRow(int *param_1,int param_2)



{

  int iVar1;

  int iVar2;

  int iVar3;
  if (param_2 < (int)(u32)*(u16 *)(*param_1 + 0x18)) {

    iVar2 = (u32)*(u16 *)(*param_1 + 0x16) * param_2 + param_1[3];

    iVar3 = 0;

    do {

      if (iVar3 + param_1[3] < (int)(u32)*(u16 *)(*param_1 + 0x16)) {

        iVar1 = iVar2 * 2;

        iVar2 = iVar2 + 1;

        Probe_DecompressRow

                  (param_1,*(u16 *)(iVar1 + *(int *)*param_1),

                   param_1[2] + (*(u8 *)((int)param_1 + 0x15) + 4 & 3) * 0x400 +

                   ((u32)*(u8 *)(param_1 + 5) + iVar3 + 4 & 3) * 0x20);

      }

      iVar3 = iVar3 + 1;

    } while (iVar3 < 4);

  }

  return;

}

/* ========================================================================= */
/* 0x08024740: Probe_DecompressCol */
/* ========================================================================= */
undefined4 Probe_DecompressCol(int *param_1,int param_2)



{

  int iVar1;

  int *piVar2;

  int iVar3;
  if (param_2 < (int)(u32)*(u16 *)(*param_1 + 0x16)) {

    param_2 = (u32)*(u16 *)(*param_1 + 0x16) * param_1[4] + param_2;

    iVar3 = 0;

    do {

      piVar2 = (int *)*param_1;

      if (iVar3 + param_1[4] < (int)(u32)*(u16 *)(piVar2 + 6)) {

        iVar1 = param_2 * 2;

        param_2 = param_2 + (u32)*(u16 *)((int)piVar2 + 0x16);

        Probe_DecompressCol

                  (param_1,*(u16 *)(iVar1 + *piVar2),

                   param_1[2] + ((u32)*(u8 *)((int)param_1 + 0x15) + iVar3 + 4 & 3) * 0x400 +

                   (*(u8 *)(param_1 + 5) + 4 & 3) * 0x20);

      }

      iVar3 = iVar3 + 1;

    } while (iVar3 < 4);

  }

  return;

}

/* ========================================================================= */
/* 0x080248AC: Probe_DestroyMapViewport */
/* ========================================================================= */
undefined4 Probe_DestroyMapViewport(int param_1,uint param_2)



{

  int iVar1;
  *(u32 *)(param_1 + 0x30) = DAT_080248e0;

  iVar1 = *(int *)(param_1 + 0x2c);

  if (iVar1 != 0) {

    _call_via_r2(iVar1 + *(short *)(*(int *)(iVar1 + 0x20) + 8),3,

                 *(u32 *)(*(int *)(iVar1 + 0x20) + 0xc));

  }

  if ((param_2 & 1) != 0) {

    OperatorDelete(param_1);

  }

  return;

}

/* ========================================================================= */
/* 0x0802491C: Probe_ClampBoundingBox */
/* ========================================================================= */
undefined4 Probe_ClampBoundingBox(int param_1,int *param_2)



{

  int iVar1;
  iVar1 = *(int *)(param_1 + 8);

  if (*param_2 < *(int *)(param_1 + 8)) {

    iVar1 = *param_2;

  }

  *param_2 = iVar1;

  iVar1 = *(int *)(param_1 + 0xc);

  if (param_2[1] < *(int *)(param_1 + 0xc)) {

    iVar1 = param_2[1];

  }

  param_2[1] = iVar1;

  return;

}

/* ========================================================================= */
/* 0x0802493C: Probe_ScaleBoundingBox */
/* ========================================================================= */
undefined4 Probe_ScaleBoundingBox(int param_1,int *param_2)



{

  int iVar1;
  iVar1 = *param_2 * *(int *)(param_1 + 0x20);

  if (iVar1 < 0) {

    iVar1 = iVar1 + 0xff;

  }

  *param_2 = iVar1 >> 8;

  iVar1 = param_2[1] * *(int *)(param_1 + 0x24);

  if (iVar1 < 0) {

    iVar1 = iVar1 + 0xff;

  }

  param_2[1] = iVar1 >> 8;

  return;

}

/* ========================================================================= */
/* 0x08024968: Probe_TranslateBoundingBox */
/* ========================================================================= */
undefined4 Probe_TranslateBoundingBox(int *param_1,int *param_2)



{

  int iVar1;

  int iVar2;
  iVar1 = _call_via_r2((int)param_1 + (int)*(short *)(param_1[0xc] + 0x20),*param_2 - *param_1,

                       *(u32 *)(param_1[0xc] + 0x24));

  iVar2 = _call_via_r2((int)param_1 + (int)*(short *)(param_1[0xc] + 0x20),param_2[1] - param_1[1],

                       *(u32 *)(param_1[0xc] + 0x24));

  *param_1 = *param_1 + iVar1;

  param_1[1] = param_1[1] + iVar2;

  return;

}

/* ========================================================================= */
/* 0x08024A78: Probe_GetTileLayerBlock */
/* ========================================================================= */
undefined8 Probe_GetTileLayerBlock(int param_1,int param_2)



{

  int iVar1;

  u32 uVar2;

  u32 *puVar3;
  if (param_2 == *(int *)(param_1 + 0x1020)) {

    iVar1 = param_1 + 0x20;

  }

  else {

    if (param_2 == *(int *)(param_1 + DAT_08024aa8)) {

      iVar1 = 0x120;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024abc)) {

      iVar1 = 0x220;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024ad0)) {

      iVar1 = 800;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024ae4)) {

      iVar1 = 0x420;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024af8)) {

      iVar1 = 0x520;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b0c)) {

      iVar1 = 0x620;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b20)) {

      iVar1 = 0x720;

    }

    else if (param_2 == *(int *)(param_1 + 0x1040)) {

      iVar1 = 0x820;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b48)) {

      iVar1 = 0x920;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b5c)) {

      iVar1 = 0xa20;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b70)) {

      iVar1 = 0xb20;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b84)) {

      iVar1 = 0xc20;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024b98)) {

      iVar1 = 0xd20;

    }

    else if (param_2 == *(int *)(param_1 + DAT_08024bac)) {

      iVar1 = 0xe20;

    }

    else {

      if (param_2 != *(int *)(param_1 + DAT_08024bf8)) {

        puVar3 = (u32 *)(param_1 + 0x1060);

        uVar2 = *puVar3 + 0xf & 0xf;

        iVar1 = param_1 + uVar2 * 0x100 + 0x20;

        Probe_UnpackTileBlock(param_1,param_2,iVar1);

        *(int *)(param_1 + 0x1020 + uVar2 * 4) = param_2;

        *puVar3 = *puVar3 + 1 & 0xf;

        goto LAB_08024c02;

      }

      iVar1 = 0xf20;

    }

    iVar1 = param_1 + iVar1;

  }

LAB_08024c02:

  return iVar1;

}

/* ========================================================================= */
/* 0x08024C10: Probe_CheckTileCollisionType */
/* ========================================================================= */
undefined8 Probe_CheckTileCollisionType(undefined4 *param_1,uint param_2,uint param_3)



{

  u16 uVar1;

  int iVar2;

  u32 uVar3;
  if ((((int)param_2 < 1) || ((int)param_1[4] <= (int)param_2)) || (-1 < (int)param_3)) {

    if (((-1 < (int)param_2) && (-1 < (int)param_3)) &&

       (((int)param_2 < (int)param_1[4] && ((int)param_3 < (int)param_1[5])))) goto LAB_08024c50;

  }

  else {

    param_3 = 0;

LAB_08024c50:

    iVar2 = Probe_GetTileLayerBlock(param_1,*(u16 *)

                                  ((((int)param_3 >> 3) * param_1[6] + ((int)param_2 >> 4)) * 2 +

                                  *(int *)*param_1));

    uVar1 = *(u16 *)(((param_3 & 7) * 0x10 + (param_2 & 0xf)) * 2 + iVar2);

    uVar3 = uVar1 & 0xff;

    if (((uVar1 & 0xff) != 0) && (uVar3 < 0x24)) {

      iVar2 = uVar3 * 0x24 + DAT_08024cb8;

      goto LAB_08024caa;

    }

  }

  iVar2 = 0;

LAB_08024caa:

  return iVar2;

}

/* ========================================================================= */
/* 0x08024CBC: Probe_RaycastHorizontal */
/* ========================================================================= */
undefined8 Probe_RaycastHorizontal(undefined4 *param_1,uint param_2,uint param_3,int param_4,byte *param_5)



{

  u16 uVar1;

  u16 uVar2;

  int iVar3;

  u32 uVar4;

  int iVar5;
  iVar5 = 0;

  uVar2 = 0;

  if ((((int)param_2 < 1) || ((int)param_1[4] <= (int)param_2)) || (-1 < (int)param_3)) {

    if (((-1 < (int)param_2) && (-1 < (int)param_3)) &&

       (((int)param_2 < (int)param_1[4] && ((int)param_3 < (int)param_1[5])))) goto LAB_08024d00;

    uVar4 = 0;

  }

  else {

    param_3 = 0;

LAB_08024d00:

    iVar3 = Probe_GetTileLayerBlock(param_1,*(u16 *)

                                  ((((int)param_3 >> 3) * param_1[6] + ((int)param_2 >> 4)) * 2 +

                                  *(int *)*param_1));

    uVar1 = *(u16 *)(((param_3 & 7) * 0x10 + (param_2 & 0xf)) * 2 + iVar3);

    uVar2 = uVar1 >> 0xc;

    if ((uVar1 >> 8 & 0xf) != 0) {

      *param_5 = (u8)(uVar1 >> 8) & 0xf;

    }

    uVar4 = uVar1 & 0xff;

  }

  if (uVar4 < 0x24) {

    iVar5 = 0;

    goto LAB_08024dd6;

  }

  if (param_4 == 1) {

    uVar2 = uVar2 & 1;

    iVar5 = DAT_08024d98;

joined_r0x08024d8c:

    if (uVar2 != 0) {

      iVar5 = 0;

      goto LAB_08024dd6;

    }

  }

  else if (param_4 < 2) {

    if (param_4 != 0) goto LAB_08024dd6;

    iVar5 = DAT_08024d80;

    if ((uVar2 & 4) != 0) {

      iVar5 = 0;

      goto LAB_08024dd6;

    }

  }

  else {

    if (param_4 != 2) {

      if (param_4 != 3) goto LAB_08024dd6;

      uVar2 = uVar2 & 2;

      iVar5 = DAT_08024de4;

      goto joined_r0x08024d8c;

    }

    iVar5 = DAT_08024db4;

    if ((uVar2 & 8) != 0) {

      iVar5 = 0;

      goto LAB_08024dd6;

    }

  }

  iVar5 = uVar4 * 0x24 + iVar5;

LAB_08024dd6:

  return iVar5;

}

/* ========================================================================= */
/* 0x08024DE8: Probe_RaycastVertical */
/* ========================================================================= */
undefined8 Probe_RaycastVertical(undefined4 *param_1,uint param_2,uint param_3,int param_4,byte *param_5)



{

  u16 uVar1;

  u16 uVar2;

  int iVar3;

  u32 uVar4;

  char cVar5;
  cVar5 = '\0';

  uVar2 = 0;

  if ((((int)param_2 < 1) || ((int)param_1[4] <= (int)param_2)) || (-1 < (int)param_3)) {

    if ((((int)param_2 < 0) || ((int)param_3 < 0)) ||

       (((int)param_1[4] <= (int)param_2 || ((int)param_1[5] <= (int)param_3)))) {

      uVar4 = 0;

      goto LAB_08024e72;

    }

  }

  else {

    param_3 = 0;

  }

  iVar3 = Probe_GetTileLayerBlock(param_1,*(u16 *)

                                ((((int)param_3 >> 3) * param_1[6] + ((int)param_2 >> 4)) * 2 +

                                *(int *)*param_1));

  uVar1 = *(u16 *)(((param_3 & 7) * 0x10 + (param_2 & 0xf)) * 2 + iVar3);

  uVar2 = uVar1 >> 0xc;

  if ((uVar1 >> 8 & 0xf) != 0) {

    *param_5 = (u8)(uVar1 >> 8) & 0xf;

  }

  uVar4 = uVar1 & 0xff;

LAB_08024e72:

  if (uVar4 < 0x24) {

    iVar3 = -1;

  }

  else {

    if (param_4 == 1) {

      if ((uVar2 & 1) == 0) {

        cVar5 = *(char *)(uVar4 * 0x24 + DAT_08024ed4 + 1);

      }

      else {

        cVar5 = '\0';

      }

    }

    else if (param_4 < 2) {

      if (param_4 == 0) {

        if ((uVar2 & 4) == 0) {

          cVar5 = *(char *)(uVar4 * 0x24 + DAT_08024eb0);

        }

        else {

          cVar5 = '\0';

        }

      }

    }

    else if (param_4 == 2) {

      if ((uVar2 & 8) == 0) {

        cVar5 = *(char *)(uVar4 * 0x24 + DAT_08024ef8 + 2);

      }

      else {

        cVar5 = '\0';

      }

    }

    else if (param_4 == 3) {

      if ((uVar2 & 2) == 0) {

        cVar5 = *(char *)(uVar4 * 0x24 + DAT_08024f2c + 3);

      }

      else {

        cVar5 = '\0';

      }

    }

    iVar3 = (int)cVar5;

  }

  return iVar3;

}

/* ========================================================================= */
/* 0x08024F30: Probe_UnpackTileBlock */
/* ========================================================================= */
undefined4 Probe_UnpackTileBlock(int param_1,int param_2,ushort *param_3)



{

  u16 uVar1;

  u16 uVar2;

  u32 uVar3;

  u16 *puVar4;

  u32 uVar5;

  u32 uVar6;

  u16 *puVar7;

  u16 *puVar8;

  u16 *puVar9;

  u16 *puVar10;

  int iVar11;

  int iVar12;

  int iVar13;
  iVar11 = 0x7f;

  iVar12 = 0;

  puVar4 = (u16 *)

           (*(int *)(param_1 + 4) + (u32)*(u16 *)(param_2 * 2 + *(int *)(param_1 + 4)) * 4);

  puVar10 = param_3;

  do {

    uVar5 = (u32)(u8)*puVar4;

    puVar8 = puVar4 + 1;

    if ((*puVar4 & 0x8000) == 0) {

      if ((*puVar4 & 0x4000) == 0) {

        iVar11 = iVar11 - uVar5;

        puVar4 = param_3 + iVar12;

        do {

          *puVar4 = *puVar8;

          puVar8 = puVar8 + 1;

          puVar4 = puVar4 + 1;

          puVar10 = puVar10 + 1;

          iVar12 = iVar12 + 1;

          uVar5 = uVar5 - 1 & 0xffff;

        } while (uVar5 != 0);

      }

      else {

        iVar11 = iVar11 - uVar5;

        uVar6 = (u32)*puVar8;

        *puVar10 = *puVar8;

        uVar5 = uVar5 - 1 & 0xffff;

        puVar7 = param_3 + iVar12 + 1;

        puVar8 = puVar4 + 2;

        puVar10 = puVar10 + 1;

        iVar12 = iVar12 + 1;

        do {

          iVar13 = iVar12;

          puVar9 = puVar10;

          puVar4 = puVar8;

          uVar1 = *puVar4;

          puVar8 = puVar4 + 1;

          uVar2 = (short)uVar6 + (short)(char)uVar1;

          *puVar7 = uVar2;

          uVar3 = (int)(short)uVar2 + ((int)((u32)uVar1 << 0x10) >> 0x18);

          uVar6 = uVar3 & 0xffff;

          uVar1 = (u16)uVar3;

          puVar7[1] = uVar1;

          puVar7 = puVar7 + 2;

          puVar10 = puVar9 + 2;

          iVar12 = iVar13 + 2;

          uVar5 = uVar5 - 2 & 0xffff;

        } while (1 < uVar5);

        if (uVar5 != 0) {

          uVar2 = *puVar8;

          puVar8 = puVar4 + 2;

          *puVar10 = uVar1 + (short)(char)uVar2;

          puVar10 = puVar9 + 3;

          iVar12 = iVar13 + 3;

        }

      }

    }

    else {

      uVar1 = *puVar8;

      puVar8 = puVar4 + 2;

      iVar11 = iVar11 - uVar5;

      puVar4 = param_3 + iVar12;

      do {

        *puVar4 = uVar1;

        puVar4 = puVar4 + 1;

        puVar10 = puVar10 + 1;

        iVar12 = iVar12 + 1;

        uVar5 = uVar5 - 1 & 0xffff;

      } while (uVar5 != 0);

    }

    puVar4 = puVar8;

  } while (-1 < iVar11);

  return;

}

/* ========================================================================= */
/* 0x0802505C: Probe_GetTileHeightAt */
/* ========================================================================= */
undefined8 Probe_GetTileHeightAt(undefined4 *param_1,uint param_2,uint param_3,byte *param_4,uint *param_5)



{

  u16 uVar1;

  int iVar2;

  u32 uVar3;
  if ((((int)param_2 < 1) || ((int)param_1[4] <= (int)param_2)) || (-1 < (int)param_3)) {

    if ((((int)param_2 < 0) || ((int)param_3 < 0)) ||

       (((int)param_1[4] <= (int)param_2 || ((int)param_1[5] <= (int)param_3)))) {

      uVar3 = 0;

      goto LAB_080250d6;

    }

  }

  else {

    param_3 = 0;

  }

  iVar2 = Probe_GetTileLayerBlock(param_1,*(u16 *)

                                ((((int)param_3 >> 3) * param_1[6] + ((int)param_2 >> 4)) * 2 +

                                *(int *)*param_1));

  uVar1 = *(u16 *)(((param_3 & 7) * 0x10 + (param_2 & 0xf)) * 2 + iVar2);

  *param_5 = (u32)(uVar1 >> 0xc);

  if ((uVar1 >> 8 & 0xf) != 0) {

    *param_4 = (u8)(uVar1 >> 8) & 0xf;

  }

  uVar3 = uVar1 & 0xff;

LAB_080250d6:

  return uVar3;

}

/* ========================================================================= */
/* 0x08025688: DynEntity_SetBitFlag */
/* ========================================================================= */
undefined4 DynEntity_SetBitFlag(int param_1,int param_2)



{

  int iVar1;

  u32 *puVar2;
  iVar1 = param_2;

  if (param_2 < 0) {

    iVar1 = param_2 + 0x1f;

  }

  puVar2 = (u32 *)(param_1 + 0x108 + (iVar1 >> 5) * 4);

  *puVar2 = *puVar2 | 1 << (param_2 + (iVar1 >> 5) * -0x20 & 0xffU);

  return;

}

/* ========================================================================= */
/* 0x080256EC: DynEntity_TestBitFlag */
/* ========================================================================= */
undefined8 DynEntity_TestBitFlag(int param_1,int param_2)



{

  int iVar1;
  iVar1 = param_2;

  if (param_2 < 0) {

    iVar1 = param_2 + 0x1f;

  }

  return (u32)((*(u32 *)(param_1 + 0x208 + (iVar1 >> 5) * 4) &

                               1 << (param_2 + (iVar1 >> 5) * -0x20 & 0xffU)) != 0);

}

/* ========================================================================= */
/* 0x080257A0: DynEntity_SpawnRelative */
/* ========================================================================= */
undefined8 DynEntity_SpawnRelative(void)



{

  int *piVar1;

  int in_r3;
  int in_stack_00000000;

  int in_stack_00000004;

  u32 in_stack_00000008;

  u8 auStack_38 [8];

  int local_30;

  u8 auStack_28 [8];

  int local_20;

  

  piVar1 = (int *)DynEntity_Create();

  FUN_08008958(auStack_38,piVar1);

  FUN_08008958(auStack_28,in_stack_00000008);

  in_r3 = local_30 / 2 + local_20 / 2 + in_r3;

  if ((int)((u32)*(u8 *)(piVar1 + 0xd) * 0x8000000) < 0) {

    in_r3 = -in_r3;

  }

  *piVar1 = ((*piVar1 >> 8) + in_r3) * 0x100;

  piVar1[1] = ((piVar1[1] >> 8) + in_stack_00000000) * 0x100;

  if ((int)((u32)*(u8 *)(piVar1 + 0xd) * 0x8000000) < 0) {

    in_stack_00000004 = -in_stack_00000004;

    piVar1[0x20] = in_stack_00000004;

    piVar1[0x1a] = in_stack_00000004;

    piVar1[0x1b] = 0x40;

    piVar1[0x1c] = in_stack_00000004;

  }

  else {

    piVar1[0x20] = in_stack_00000004;

    piVar1[0x1a] = in_stack_00000004;

    piVar1[0x1b] = 0x40;

    piVar1[0x1c] = in_stack_00000004;

  }

  return piVar1;

}

/* ========================================================================= */
/* 0x08025850: DynEntity_Create */
/* ========================================================================= */
undefined8

DynEntity_Create(undefined4 param_1,undefined4 param_2,undefined1 param_3,uint param_4,uint param_5,

            uint param_6,char param_7)



{

  u32 uVar1;

  int iVar2;

  u32 uVar3;

  int iVar4;
  if ((int)param_4 < 0) {

    param_4 = 0;

  }

  uVar1 = *(u32 *)(*(int *)(*DAT_08025934 + 0x10) + 0x10);

  if ((int)(uVar1 << 8) >> 8 <= (int)param_4) {

    param_4 = (uVar1 & 0xffffff) - 1;

  }

  if ((int)param_5 < 0) {

    param_5 = 0;

  }

  uVar1 = *(u32 *)(*(int *)(*DAT_08025934 + 0x10) + 0x14);

  if ((int)(uVar1 << 8) >> 8 <= (int)param_5) {

    param_5 = (uVar1 & 0xffffff) - 1;

  }

  iVar2 = FUN_0800ad0c(DAT_08025938,param_4 & 0xffff,param_5 & 0xffff,0);

  *(u8 *)(iVar2 + 0x34) =

       *(u8 *)(iVar2 + 0x34) & 0xef | (u8)(((-param_6 | param_6) >> 0x1f) << 4);

  uVar3 = SpriteObj_GetFrame(*DAT_0802593c,param_2);

  *(u32 *)(iVar2 + 0x2c) = uVar3;

  *(u8 *)(iVar2 + 0x40) = param_3;

  FUN_0800962c(iVar2);

  FUN_08009620(iVar2);

  FUN_0800956c(iVar2,0);

  OperatorNew(0x18);

  iVar4 = FUN_0800ea68();

  *(int *)(iVar2 + 100) = iVar4;

  if (iVar4 != 0) {

    _call_via_r2(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20),iVar2,

                 *(u32 *)(*(int *)(iVar4 + 0xc) + 0x24));

  }

  *(u8 *)(iVar2 + 0x18) = *(u8 *)(iVar2 + 0x18) & 0xf9 | 0x10;

  if (param_7 != '\0') {

    FUN_08009d00(*DAT_08025940,iVar2);

  }

  return iVar2;

}

/* ========================================================================= */
/* 0x08025944: DynEntity_SpawnWithParams */
/* ========================================================================= */
undefined8

DynEntity_SpawnWithParams(undefined4 param_1,undefined4 *param_2,undefined4 param_3,int param_4,char param_5)



{

  int *piVar1;

  int iVar2;

  int iVar3;

  u32 uVar4;

  int iVar5;

  int *piVar6;

  int iVar7;
  piVar1 = (int *)DynEntity_Create(param_1,*param_2,param_2[1],param_3,param_4 + param_2[6],param_5,

                               (param_2[7] & 0x180) == 0);

  iVar2 = DAT_08025a80;

  iVar3 = DAT_080259b8;

  if (param_5 == '\0') {

    iVar3 = param_2[2] * 0xc;

    iVar5 = *(int *)(iVar3 + DAT_08025a80);

    iVar7 = *(int *)(iVar3 + DAT_08025a80 + 4);

    iVar3 = *(int *)(iVar3 + DAT_08025a80 + 8);

    piVar1[0x20] = iVar5;

    piVar1[0x1a] = iVar5;

    piVar1[0x1b] = iVar7;

    piVar1[0x1c] = iVar3;

    *piVar1 = *piVar1 + param_2[5] * 0x100;

  }

  else {

    iVar2 = param_2[2] * 0xc;

    iVar7 = *(int *)(iVar2 + DAT_080259b8);

    iVar5 = *(int *)(iVar2 + DAT_080259b8 + 8);

    iVar2 = *(int *)(iVar2 + DAT_080259b8 + 4);

    piVar1[0x20] = -iVar7;

    piVar1[0x1a] = -iVar7;

    piVar1[0x1b] = iVar2;

    piVar1[0x1c] = -iVar5;

    *piVar1 = *piVar1 + param_2[5] * -0x100;

    iVar2 = iVar3;

  }

  iVar3 = param_2[3] * 0xc;

  iVar5 = *(int *)(iVar3 + iVar2);

  iVar7 = *(int *)(iVar3 + iVar2 + 4);

  iVar3 = *(int *)(iVar3 + iVar2 + 8);

  piVar1[0x21] = iVar5;

  piVar1[0x1d] = iVar5;

  piVar1[0x1e] = iVar7;

  piVar1[0x1f] = iVar3;

  if (*(char *)(param_2 + 4) != '\0') {

    *(u8 *)(piVar1 + 0xd) = *(u8 *)(piVar1 + 0xd) & 0xfc | 1;

  }

  piVar6 = (int *)piVar1[0x19];

  uVar4 = param_2[7];

  piVar6[4] = uVar4;

  if ((uVar4 & 1) != 0) {

    iVar3 = *piVar6;

    *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) | 0x10;

  }

  if (param_2[9] != 0) {

    *(u32 *)(piVar1[0x19] + 0x14) = param_2[9];

  }

  *(char *)((int)piVar1 + 10) = (char)param_2[8];

  *(u8 *)(piVar1 + 6) = *(u8 *)(piVar1 + 6) | 0x84;

  *(u8 *)(piVar1 + 0xc) = 0;

  if ((param_2[7] & 0x80) == 0) {

    if ((param_2[7] & 0x100) != 0) {

      FUN_08009d00(*DAT_08025aa8,piVar1);

    }

  }

  else {

    FUN_08009d00(*DAT_08025a84,piVar1);

  }

  return piVar1;

}

/* ========================================================================= */
/* 0x08025BE8: DynEntity_Destroy */
/* ========================================================================= */
undefined4 DynEntity_Destroy(undefined4 param_1,uint param_2)



{  if ((param_2 & 1) != 0) {

    OperatorDelete(param_1);

  }

  return;

}

/* ========================================================================= */
/* 0x08025C08: DynEntity_SortActiveList */
/* ========================================================================= */
undefined8 DynEntity_SortActiveList(int param_1)



{

  u32 uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;
  uVar1 = *(u32 *)(param_1 + 4);

  iVar2 = *(int *)(param_1 + 0x200);

  iVar6 = *(int *)(param_1 + iVar2 * 4);

  iVar2 = iVar2 + -1;

  *(int *)(param_1 + 0x200) = iVar2;

  iVar5 = 1;

  iVar3 = 2;

  if (1 < iVar2) {

    do {

      iVar4 = iVar3;

      if ((iVar3 < iVar2) &&

         (*(int *)(*(int *)(param_1 + iVar3 * 4) + 0x54) <

          *(int *)(*(int *)(param_1 + (iVar3 + 1) * 4) + 0x54))) {

        iVar4 = iVar3 + 1;

      }

      iVar3 = *(int *)(param_1 + iVar4 * 4);

      if (*(int *)(iVar3 + 0x54) <= *(int *)(iVar6 + 0x54)) break;

      *(int *)(param_1 + iVar5 * 4) = iVar3;

      iVar3 = iVar4 * 2;

      iVar5 = iVar4;

    } while (iVar3 - iVar2 == 0 || iVar3 < iVar2);

  }

  *(int *)(param_1 + iVar5 * 4) = iVar6;

  return uVar1;

}

/* ========================================================================= */
/* 0x08025C7C: DynEntity_ClearAll */
/* ========================================================================= */
undefined4 DynEntity_ClearAll(int param_1,int param_2)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;
  iVar1 = *(int *)(param_1 + 0x200) + 1;

  *(int *)(param_1 + 0x200) = iVar1;

  if (iVar1 != 1) {

    iVar3 = *(int *)(param_2 + 0x54);

    iVar2 = *(int *)(*(int *)(param_1 + (iVar1 / 2) * 4) + 0x54);

    while (iVar2 < iVar3) {

      iVar2 = iVar1 * 4;

      iVar4 = iVar1 - (iVar1 >> 0x1f);

      iVar1 = iVar1 / 2;

      *(u32 *)(param_1 + iVar2) = *(u32 *)(param_1 + iVar1 * 4);

      if (iVar1 == 1) break;

      iVar2 = *(int *)(*(int *)(param_1 + (iVar1 - (iVar4 >> 0x1f) >> 1) * 4) + 0x54);

    }

  }

  *(int *)(param_1 + iVar1 * 4) = param_2;

  return;

}

/* ========================================================================= */
/* 0x08025CE0: DynEntity_UpdateActiveList */
/* ========================================================================= */
undefined4 DynEntity_UpdateActiveList(int param_1)



{

  int iVar1;
  while (0 < *(int *)(param_1 + 0x200)) {

    iVar1 = DynEntity_SortActiveList(param_1);

    _call_via_r1(iVar1 + *(short *)(*(int *)(iVar1 + 0x24) + 0x28),

                 *(u32 *)(*(int *)(iVar1 + 0x24) + 0x2c));

  }

  return;

}

/* ========================================================================= */
/* 0x08025D0C: DynEntity_ResetManager */
/* ========================================================================= */
undefined4 DynEntity_ResetManager(void)



{  DynEntity_ClearAll();

  return;

}

/* ========================================================================= */
/* 0x08025D24: DynEntity_DispatchCallbacks */
/* ========================================================================= */
undefined4 DynEntity_DispatchCallbacks(int param_1,int param_2,int param_3,undefined4 param_4,char param_5)



{

  int iVar1;

  int *piVar2;
  for (piVar2 = *(int **)(param_1 + (param_2 + -1) * 0x10); piVar2 != (int *)0x0;

      piVar2 = (int *)piVar2[1]) {

    iVar1 = *piVar2;

    if ((param_5 == '\0') || (iVar1 != param_3)) {

      _call_via_r3(iVar1 + *(short *)(*(int *)(iVar1 + 0x24) + 0x60),param_4,param_3,

                   *(u32 *)(*(int *)(iVar1 + 0x24) + 100));

    }

  }

  return;

}

/* ========================================================================= */
/* 0x08025D70: DynEntity_Free */
/* ========================================================================= */
undefined4 DynEntity_Free(int param_1,int param_2,int param_3)



{

  int iVar1;

  int *piVar2;

  int *piVar3;

  int *piVar4;
  iVar1 = (param_3 + -1) * 0x10;

  piVar3 = (int *)(param_1 + iVar1);

  piVar2 = (int *)*piVar3;

  piVar4 = (int *)(param_1 + 4 + iVar1);

  if (*piVar2 == param_2) {

    *piVar3 = piVar2[1];

    OperatorDelete(piVar2);

    *piVar4 = *piVar4 + -1;

  }

  else {

    do {

      piVar3 = (int *)piVar2[1];

      if ((piVar3 != (int *)0x0) && (*piVar3 == param_2)) {

        piVar2[1] = piVar3[1];

        OperatorDelete(piVar3);

        piVar2 = (int *)(param_1 + 4 + (param_3 + -1) * 0x10);

        *piVar2 = *piVar2 + -1;

        return;

      }

      piVar2 = piVar3;

    } while (piVar3 != (int *)0x0);

  }

  return;

}

/* ========================================================================= */
/* 0x08025DD0: DynEntity_Alloc */
/* ========================================================================= */
undefined4 DynEntity_Alloc(int param_1,undefined4 param_2,int param_3)



{

  u32 *puVar1;

  int *piVar2;

  int iVar3;
  puVar1 = (u32 *)OperatorNew(8);

  *puVar1 = param_2;

  iVar3 = (param_3 + -1) * 0x10;

  piVar2 = (int *)(param_1 + iVar3);

  puVar1[1] = *piVar2;

  *piVar2 = (int)puVar1;

  piVar2 = (int *)(param_1 + 4 + iVar3);

  *piVar2 = *piVar2 + 1;

  return;

}

/* ========================================================================= */
/* 0x08025F08: DynEntity_StepPhysicsX */
/* ========================================================================= */
undefined4 DynEntity_StepPhysicsX(int param_1,int param_2,int param_3)



{

  int iVar1;
  while (param_2 < *(int *)(param_1 + 0x3c)) {

    iVar1 = *(int *)(param_1 + 0x3c) + -1;

    *(int *)(param_1 + 0x3c) = iVar1;

    _call_via_r2(param_1 + *(short *)(*(int *)(param_1 + 0x30) + 0x30),iVar1,

                 *(u32 *)(*(int *)(param_1 + 0x30) + 0x34));

  }

  while (*(int *)(param_1 + 0x40) < param_3) {

    iVar1 = *(int *)(param_1 + 0x40) + 1;

    *(int *)(param_1 + 0x40) = iVar1;

    _call_via_r2(param_1 + *(short *)(*(int *)(param_1 + 0x30) + 0x30),iVar1,

                 *(u32 *)(*(int *)(param_1 + 0x30) + 0x34));

  }

  return;

}

/* ========================================================================= */
/* 0x08025F4C: DynEntity_StepPhysicsY */
/* ========================================================================= */
undefined4 DynEntity_StepPhysicsY(int param_1,int param_2,int param_3)



{

  int iVar1;
  while (param_2 < *(int *)(param_1 + 0x44)) {

    iVar1 = *(int *)(param_1 + 0x44) + -1;

    *(int *)(param_1 + 0x44) = iVar1;

    _call_via_r2(param_1 + *(short *)(*(int *)(param_1 + 0x30) + 0x38),iVar1,

                 *(u32 *)(*(int *)(param_1 + 0x30) + 0x3c));

  }

  while (*(int *)(param_1 + 0x48) < param_3) {

    iVar1 = *(int *)(param_1 + 0x48) + 1;

    *(int *)(param_1 + 0x48) = iVar1;

    _call_via_r2(param_1 + *(short *)(*(int *)(param_1 + 0x30) + 0x38),iVar1,

                 *(u32 *)(*(int *)(param_1 + 0x30) + 0x3c));

  }

  return;

}

/* ========================================================================= */
/* 0x0802604C: DynSprite_PrepareRender */
/* ========================================================================= */
void DynSprite_PrepareRender(undefined4 *param_1)



{

  *(short *)(param_1 + 0x15) = (short)*param_1;

  *(short *)((int)param_1 + 0x56) = (short)param_1[1];

  *(u32 *)param_1[0x16] = param_1[0x15];

  return;

}

/* ========================================================================= */
/* 0x08026064: DynSprite_RenderList */
/* ========================================================================= */
undefined4 DynSprite_RenderList(int param_1,int param_2)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  int iVar7;
  u32 local_1c;

  

  iVar1 = Probe_GetScreenTileCoord(*(u32 *)(param_1 + 0x2c),param_2,*(u32 *)(param_1 + 0x3c),

                       &local_1c);

  iVar6 = *(int *)(param_1 + 0x3c);

  iVar2 = iVar6;

  if (iVar6 < 0) {

    iVar2 = iVar6 + 0x1f;

  }

  iVar3 = param_2;

  if (param_2 < 0) {

    iVar3 = param_2 + 0x1f;

  }

  iVar3 = (iVar6 + (iVar2 >> 5) * -0x20) * 0x20 + param_2 + (iVar3 >> 5) * -0x20;

  iVar2 = *(int *)(param_1 + 0x40);

  if (iVar6 <= iVar2) {

    iVar7 = *(int *)(param_1 + 0x4c);

    do {

      *(u16 *)(iVar3 * 2 + iVar7) = *(u16 *)(local_1c * 0x80 + iVar1);

      local_1c = local_1c + 1 & 0x1f;

      iVar5 = iVar3 + 0x20;

      iVar4 = iVar5;

      if (iVar5 < 0) {

        iVar4 = iVar3 + DAT_080260ec;

      }

      iVar3 = iVar5 + (iVar4 >> 10) * -0x400;

      iVar6 = iVar6 + 1;

    } while (iVar6 <= iVar2);

  }

  return;

}

/* ========================================================================= */
/* 0x08026550: DynSprite_Cleanup */
/* ========================================================================= */
undefined4 DynSprite_Cleanup(int param_1,undefined4 param_2)



{  *(u32 *)(param_1 + 0x30) = DAT_08026578;

  if (*(int *)(param_1 + 0x5c) != 0) {

    OperatorDelete();

  }

  *(u32 *)(param_1 + 0x30) = DAT_0802657c;

  Probe_DestroyMapViewport(param_1,param_2);

  return;

}

/* ========================================================================= */
/* 0x080265C8: DynSprite_SortByPriority */
/* ========================================================================= */
undefined4 DynSprite_SortByPriority(int param_1)



{

  int iVar1;

  u16 *puVar2;

  int iVar3;

  int iVar4;

  int *piVar5;

  int iVar6;

  u16 *puVar7;
  *(u32 *)(param_1 + DAT_08026628) = 0x200;

  iVar4 = DAT_0802662c;

  iVar3 = 0;

  piVar5 = (int *)(param_1 + DAT_08026628);

  iVar6 = param_1 + DAT_08026630;

  do {

    iVar1 = *piVar5 + -1;

    *piVar5 = iVar1;

    *(short *)(iVar6 + iVar1 * 2) = (short)iVar3;

    iVar3 = iVar3 + 1;

  } while (iVar3 <= iVar4);

  puVar7 = (u16 *)(param_1 + 8);

  puVar2 = (u16 *)(param_1 + 0x408);

  iVar4 = 0x2000;

  do {

    *puVar2 = 0x200;

    puVar2 = puVar2 + 1;

    iVar4 = iVar4 + -1;

  } while (iVar4 != 0);

  iVar4 = 0x200;

  do {

    *puVar7 = 0;

    puVar7 = puVar7 + 1;

    iVar4 = iVar4 + -1;

  } while (iVar4 != 0);

  return;

}

/* ========================================================================= */
/* 0x080266DC: DynSprite_TickAnimation */
/* ========================================================================= */
undefined4 DynSprite_TickAnimation(int param_1,uint param_2)



{

  u16 uVar1;

  short sVar2;

  short *psVar3;

  int iVar4;

  int iVar5;
  iVar5 = (DAT_0802672c & param_2) * 2;

  uVar1 = *(u16 *)(param_1 + 0x408 + iVar5);

  psVar3 = (short *)(param_1 + 8 + (u32)uVar1 * 2);

  sVar2 = *psVar3 + -1;

  *psVar3 = sVar2;

  if (sVar2 == 0) {

    iVar4 = *(int *)(param_1 + DAT_08026730) + -1;

    *(int *)(param_1 + DAT_08026730) = iVar4;

    *(u16 *)(param_1 + DAT_08026734 + iVar4 * 2) = uVar1;

    *(u16 *)(param_1 + 0x408 + iVar5) = 0x200;

  }

  return;

}

/* ========================================================================= */
/* 0x08026764: Probe_ResolveTerrainContact */
/* ========================================================================= */
undefined8 Probe_ResolveTerrainContact(int param_1,int param_2,int *param_3,undefined4 param_4,int *param_5)



{

  char cVar1;

  int iVar2;

  u32 uVar3;
  u32 uVar4;

  

  uVar3 = 0;

  if (param_2 == 2) {

    if (-1 < *param_3) {

      cVar1 = Probe_CheckFloorContact(param_1,param_3,param_4,param_5,3);

      goto LAB_080267e4;

    }

    *param_5 = 0;

  }

  else {

    if (param_2 < 3) {

      if (param_2 != 1) goto LAB_080267ec;

      iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 0x10);

      if (iVar2 < *param_3) {

        *param_5 = iVar2 << 8;

        goto LAB_080267ea;

      }

      cVar1 = Probe_CheckFloorContact(param_1,param_3,param_4,param_5,1);

    }

    else {

      if (param_2 == 4) {

        uVar4 = 2;

      }

      else {

        if (param_2 != 8) goto LAB_080267ec;

        iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 0x14);

        if (iVar2 < param_3[1]) {

          *param_5 = iVar2 << 8;

          goto LAB_080267ea;

        }

        uVar4 = 0;

      }

      cVar1 = Probe_CheckCeilingContact(param_1,param_3,param_4,param_5,uVar4);

    }

LAB_080267e4:

    if (cVar1 == '\0') goto LAB_080267ec;

  }

LAB_080267ea:

  uVar3 = 1;

LAB_080267ec:

  return uVar3;

}

/* ========================================================================= */
/* 0x08026A18: Probe_CheckGroundContact */
/* ========================================================================= */
undefined4 Probe_CheckGroundContact(int *param_1,int param_2,int param_3)



{

  int iVar1;
  if (param_2 < 0) {

    param_2 = 0;

  }

  if (param_3 < 0) {

    param_3 = 0;

  }

  iVar1 = *param_1;

  if (param_2 >> 8 < *param_1) {

    iVar1 = param_2 >> 8;

  }

  param_1[2] = iVar1;

  iVar1 = param_1[1];

  if (param_3 >> 8 < param_1[1]) {

    iVar1 = param_3 >> 8;

  }

  param_1[3] = iVar1;

  return;

}

/* ========================================================================= */
/* 0x08026A44: DynEntity_RenderManagerPass */
/* ========================================================================= */
undefined4 DynEntity_RenderManagerPass(int param_1)



{

  int iVar1;

  int iVar2;
  DynSprite_PrepareRender(*(u32 *)(param_1 + 0x10));

  iVar2 = 0;

  do {

    iVar1 = *(int *)(param_1 + 0x14 + iVar2 * 4);

    if (*(char *)(iVar1 + 0x28) != '\0') {

      DynSprite_PrepareRender(iVar1);

    }

    iVar2 = iVar2 + 1;

  } while (iVar2 < 3);

  return;

}

/* ========================================================================= */
/* 0x08026B68: Probe_CheckCeilingContact */
/* ========================================================================= */
undefined8 Probe_CheckCeilingContact(int param_1,int *param_2,int param_3,int *param_4,int param_5)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;
  char local_28 [4];

  char *local_24;

  

  iVar5 = 0;

  local_28[0] = '\0';

  iVar4 = param_2[1];

  iVar2 = *param_2 >> 3;

  iVar3 = *param_2 + param_3 + -1 >> 3;

  if (iVar2 == -1) {

    iVar2 = 0;

  }

  if (iVar3 == *(int *)(*(int *)(param_1 + 0x20) + 0x10)) {

    iVar3 = iVar3 + -1;

  }

  local_24 = (char *)(param_1 + 0x2a);

  if (iVar2 <= iVar3) {

    do {

      iVar1 = Probe_RaycastHorizontal(*(u32 *)(param_1 + 0x20),iVar2,iVar4 >> 3,param_5,local_28);

      if (iVar1 != 0) {

        iVar5 = 1;

      }

      iVar2 = iVar2 + 1;

    } while ((iVar2 <= iVar3) && (iVar5 == 0));

  }

  if (iVar5 != 0) {

    if (param_5 == 0) {

      *param_4 = *param_4 + (param_2[1] & 7U) * -0x100;

    }

    else if (param_5 == 2) {

      *param_4 = *param_4 + (8 - (param_2[1] & 7U)) * 0x100;

    }

  }

  if ((*local_24 != '\0') && (local_28[0] != '\0')) {

    *(char *)(param_1 + 0x29) = local_28[0];

  }

  return iVar5;

}

/* ========================================================================= */
/* 0x08026C38: Probe_CheckFloorContact */
/* ========================================================================= */
undefined8 Probe_CheckFloorContact(int param_1,uint *param_2,int param_3,int *param_4,int param_5)



{

  int iVar1;

  int iVar2;

  int iVar3;

  u32 uVar4;

  int iVar5;
  char local_28 [4];

  char *local_24;

  

  iVar5 = 0;

  local_28[0] = '\0';

  uVar4 = *param_2;

  iVar2 = (int)param_2[1] >> 3;

  iVar3 = (int)(param_2[1] + param_3 + -1) >> 3;

  if (iVar2 == -1) {

    iVar2 = 0;

  }

  if (iVar3 == *(int *)(*(int *)(param_1 + 0x20) + 0x14)) {

    iVar3 = iVar3 + -1;

  }

  local_24 = (char *)(param_1 + 0x2a);

  if (iVar2 <= iVar3) {

    do {

      iVar1 = Probe_RaycastHorizontal(*(u32 *)(param_1 + 0x20),(int)uVar4 >> 3,iVar2,param_5,local_28);

      if (iVar1 != 0) {

        iVar5 = 1;

      }

      iVar2 = iVar2 + 1;

    } while ((iVar2 <= iVar3) && (iVar5 == 0));

  }

  if (iVar5 != 0) {

    if (param_5 == 1) {

      *param_4 = *param_4 + -1 + (*param_2 & 7) * -0x100;

    }

    else if (param_5 == 3) {

      *param_4 = *param_4 + 1 + (8 - (*param_2 & 7)) * 0x100;

    }

  }

  if ((*local_24 != '\0') && (local_28[0] != '\0')) {

    *(char *)(param_1 + 0x29) = local_28[0];

  }

  return iVar5;

}

/* ========================================================================= */
/* 0x08026D10: Probe_GetPointElevation */
/* ========================================================================= */
undefined8 Probe_GetPointElevation(int param_1,int param_2,int param_3)



{  u8 local_10 [4];

  u32 local_c;

  

  local_10[0] = 0;

  local_c = 0;

  param_2 = param_2 >> 3;

  param_3 = param_3 >> 3;

  if (param_2 < 0) {

    param_2 = 0;

  }

  if (param_3 < 0) {

    param_3 = 0;

  }

  Probe_GetTileHeightAt(*(u32 *)(param_1 + 0x20),param_2,param_3,local_10,&local_c);

  return (u32)local_10[0];

}

/* ========================================================================= */
/* 0x08026D48: Probe_CheckSlopeHorizontal */
/* ========================================================================= */
undefined8 Probe_CheckSlopeHorizontal(int param_1,uint *param_2,int *param_3)



{

  char cVar1;

  u32 uVar2;

  int iVar3;

  u32 uVar4;
  uVar2 = param_2[1];

  iVar3 = Probe_CheckTileCollisionType(*(u32 *)(param_1 + 0x20),(int)*param_2 >> 3,(int)uVar2 >> 3);

  if (iVar3 == 0) {

    uVar4 = 0;

  }

  else {

    if ((*(char *)(param_1 + 0x2a) != '\0') &&

       (cVar1 = Probe_GetPointElevation(param_1,*param_2,param_2[1]), cVar1 != '\0')) {

      *(char *)(param_1 + 0x29) = cVar1;

    }

    *param_3 = *param_3 +

               ((((int)uVar2 >> 3) * 8 + (int)*(char *)(iVar3 + (*param_2 & 7))) - param_2[1]) *

               0x100;

    uVar4 = 1;

  }

  return uVar4;

}

/* ========================================================================= */
/* 0x08026DBC: Probe_CheckSlopeVertical */
/* ========================================================================= */
undefined8 Probe_CheckSlopeVertical(int param_1,int *param_2,int *param_3)



{

  char cVar1;

  int iVar2;

  int iVar3;

  u32 uVar4;
  u8 local_20 [4];

  

  iVar2 = param_2[1];

  iVar3 = Probe_RaycastVertical(*(u32 *)(param_1 + 0x20),*param_2 >> 3,iVar2 >> 3,0,local_20);

  if (iVar3 * 0x1000000 < 0) {

    uVar4 = 0;

  }

  else {

    if (*(char *)(param_1 + 0x2a) != '\0') {

      cVar1 = Probe_GetPointElevation(param_1,*param_2,param_2[1]);

      if (cVar1 != '\0') {

        *(char *)(param_1 + 0x29) = cVar1;

      }

    }

    *param_3 = *param_3 + (((iVar2 >> 3) * 8 + (int)(char)iVar3) - param_2[1]) * 0x100;

    uVar4 = 1;

  }

  return uVar4;

}

/* ========================================================================= */
/* 0x08026E40: Probe_GetTileAttributes */
/* ========================================================================= */
undefined8 Probe_GetTileAttributes(int param_1,undefined4 param_2,undefined4 param_3)



{

  int iVar1;
  u8 local_10 [4];

  u32 local_c;

  

  local_10[0] = 0;

  local_c = 0;

  iVar1 = Probe_GetTileHeightAt(*(u32 *)(param_1 + 0x20),param_2,param_3,local_10,&local_c);

  return (u32)(0x23 < iVar1);

}

/* ========================================================================= */
/* 0x08026F10: DynEntity_FollowCamera */
/* ========================================================================= */
undefined4 DynEntity_FollowCamera(int *param_1)



{

  int iVar1;

  int iVar2;

  u32 uVar3;

  int iVar4;
  *param_1 = *(int *)param_1[4];

  param_1[1] = ((int *)param_1[4])[1];

  if (param_1[5] != 1) {

    if (param_1[5] != 4) {

      iVar1 = 0;

      param_1[2] = 0;

      goto LAB_08026f5c;

    }

    param_1[2] = 0;

    param_1[3] = DAT_08026f40;

  }

  iVar1 = DAT_08026f50;

  if ((int)((u32)*(u8 *)(param_1[4] + 0x34) * 0x8000000) < 0) {

    iVar1 = DAT_08026f44;

  }

  param_1[2] = iVar1;

  iVar1 = DAT_08026f54;

LAB_08026f5c:

  param_1[3] = iVar1;

  iVar4 = *param_1;

  *param_1 = iVar4 + param_1[2];

  iVar1 = param_1[1] + param_1[3];

  param_1[1] = iVar1;

  uVar3 = param_1[6];

  if (uVar3 != 0) {

    if ((uVar3 & 1) == 0) {

      iVar2 = param_1[7] * -0x100;

    }

    else {

      iVar2 = param_1[7] * 0x100;

    }

    iVar1 = iVar1 + iVar2;

    param_1[6] = uVar3 - 1;

  }

  Probe_CheckGroundContact(*DAT_08026fa8,iVar4 + param_1[2] + DAT_08026fac,iVar1 + DAT_08026fb0);

  return;

}

/* ========================================================================= */
/* 0x08026FB4: DynEntity_UpdatePatrolAI */
/* ========================================================================= */
undefined4 DynEntity_UpdatePatrolAI(int *param_1)



{

  u8 bVar1;

  int *piVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;
  piVar2 = (int *)param_1[4];

  iVar3 = *piVar2;

  iVar4 = piVar2[1];

  bVar1 = *(u8 *)(piVar2 + 0xc);

  if (bVar1 == 0) goto LAB_08027080;

  if (((bVar1 & 4) == 0) || (iVar5 = param_1[3], iVar6 = DAT_08026fe0, iVar5 <= DAT_08026fdc)) {

    if (((bVar1 & 8) != 0) && (iVar5 = param_1[3], iVar5 <= DAT_08027010)) {

      iVar6 = 0x100;

      goto LAB_08026ff8;

    }

  }

  else {

LAB_08026ff8:

    param_1[3] = iVar5 + iVar6;

  }

  if (((bVar1 & 2) == 0) || (iVar5 = param_1[2], iVar6 = DAT_08027018, iVar5 <= DAT_08027014)) {

    if (((bVar1 & 1) != 0) && (iVar5 = param_1[2], iVar5 <= DAT_08027048)) {

      iVar6 = 0x100;

      goto LAB_08027030;

    }

  }

  else {

LAB_08027030:

    param_1[2] = iVar5 + iVar6;

  }

  if ((bVar1 & 3) == 0) {

    iVar5 = param_1[2];

    iVar6 = DAT_0802704c;

    if (iVar5 < 1) {

      if (-1 < iVar5) goto LAB_0802705c;

      iVar6 = 0x100;

    }

    param_1[2] = iVar5 + iVar6;

  }

LAB_0802705c:

  if ((bVar1 & 0xc) == 0) {

    iVar5 = param_1[3];

    iVar6 = DAT_08027070;

    if (iVar5 < 1) {

      if (-1 < iVar5) goto LAB_08027080;

      iVar6 = 0x100;

    }

    param_1[3] = iVar5 + iVar6;

  }

LAB_08027080:

  iVar3 = (iVar3 + param_1[2]) - *param_1;

  if (iVar3 < 0) {

    iVar3 = iVar3 + 3;

  }

  *param_1 = *param_1 + (iVar3 >> 2);

  iVar3 = (iVar4 + param_1[3]) - param_1[1];

  if (iVar3 < 0) {

    iVar3 = iVar3 + 3;

  }

  param_1[1] = param_1[1] + (iVar3 >> 2);

  return;

}

/* ========================================================================= */
/* 0x08027120: DynEntity_SeekTarget */
/* ========================================================================= */
undefined4 DynEntity_SeekTarget(int *param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;
  iVar2 = *(int *)param_1[4];

  iVar3 = ((int *)param_1[4])[1];

  param_1[3] = 0;

  iVar1 = DAT_0802715c;

  param_1[2] = DAT_0802715c;

  iVar1 = (iVar2 + iVar1) - *param_1;

  if (iVar1 < 0) {

    iVar1 = iVar1 + 3;

  }

  *param_1 = *param_1 + (iVar1 >> 2);

  iVar3 = iVar3 - param_1[1];

  if (iVar3 < 0) {

    iVar3 = iVar3 + 3;

  }

  param_1[1] = param_1[1] + (iVar3 >> 2);

  return;

}

/* ========================================================================= */
/* 0x08027160: DynEntity_FleeTarget */
/* ========================================================================= */
undefined4 DynEntity_FleeTarget(int *param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;
  iVar1 = DAT_0802719c;

  iVar2 = *(int *)param_1[4];

  iVar3 = ((int *)param_1[4])[1];

  param_1[3] = DAT_0802719c;

  param_1[2] = 0;

  iVar2 = iVar2 - *param_1;

  if (iVar2 < 0) {

    iVar2 = iVar2 + 3;

  }

  *param_1 = *param_1 + (iVar2 >> 2);

  iVar1 = (iVar3 + iVar1) - param_1[1];

  if (iVar1 < 0) {

    iVar1 = iVar1 + 3;

  }

  param_1[1] = param_1[1] + (iVar1 >> 2);

  return;

}

/* ========================================================================= */
/* 0x080271A0: DynEntity_StepStateMachine */
/* ========================================================================= */
undefined4 DynEntity_StepStateMachine(int *param_1)



{

  u32 uVar1;

  int iVar2;

  int iVar3;

  u32 uVar4;
  if (param_1[5] - 1U < 5) {

                    /* WARNING: Could not recover jumptable at 0x080271b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

    uVar1 = (**(code **)((param_1[5] - 1U) * 4 + DAT_080271b8))();

    return uVar1;

  }

  iVar3 = param_1[1];

  uVar4 = param_1[6];

  if (uVar4 != 0) {

    if ((uVar4 & 1) == 0) {

      iVar2 = param_1[7] * -0x100;

    }

    else {

      iVar2 = param_1[7] * 0x100;

    }

    iVar3 = iVar3 + iVar2;

    param_1[6] = uVar4 - 1;

  }

  Probe_CheckGroundContact(*DAT_08027228,*param_1 + DAT_0802722c,iVar3 + DAT_08027230);

  return 0;

}

/* ========================================================================= */
/* 0x08027234: DynEntity_ApplyGravity */
/* ========================================================================= */
undefined4 DynEntity_ApplyGravity(int *param_1)



{

  int iVar1;

  int iVar2;
  iVar2 = param_1[1];

  if (param_1[6] != 0) {

    if ((param_1[6] & 1U) == 0) {

      iVar1 = param_1[7] * -0x100;

    }

    else {

      iVar1 = param_1[7] * 0x100;

    }

    iVar2 = iVar2 + iVar1;

    param_1[6] = param_1[6] + -1;

  }

  Probe_CheckGroundContact(*DAT_08027274,*param_1 + DAT_08027278,iVar2 + DAT_0802727c);

  return;

}

/* ========================================================================= */
/* 0x08027280: DynEntity_ResolveTerrainCollision */
/* ========================================================================= */
undefined4 DynEntity_ResolveTerrainCollision(int *param_1,undefined4 *param_2)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;
  u32 local_20;

  int local_1c;

  

  local_20 = *param_2;

  local_1c = param_2[1];

  Probe_ScaleBoundingBox(param_1,&local_20);

  Probe_ClampBoundingBox(param_1,&local_20);

  iVar1 = MagmaSphere_GetCameraTarget(*DAT_0802733c);

  local_1c = local_1c - (iVar1 >> 8);

  Probe_TranslateBoundingBox(param_1,&local_20);

  iVar2 = *param_1;

  iVar1 = iVar2;

  if (iVar2 < 0) {

    iVar1 = iVar2 + 7;

  }

  iVar4 = iVar2 + 0xef;

  if (iVar4 < 0) {

    iVar4 = iVar2 + 0xf6;

  }

  iVar3 = param_1[1];

  iVar2 = iVar3;

  if (iVar3 < 0) {

    iVar2 = iVar3 + 7;

  }

  iVar5 = iVar3 + 0x9f;

  if (iVar5 < 0) {

    iVar5 = iVar3 + 0xa6;

  }

  _call_via_r3((int)param_1 + (int)*(short *)(param_1[0xc] + 0x48),iVar2 >> 3,iVar5 >> 3,

               *(u32 *)(param_1[0xc] + 0x4c));

  _call_via_r3((int)param_1 + (int)*(short *)(param_1[0xc] + 0x40),iVar1 >> 3,iVar4 >> 3,

               *(u32 *)(param_1[0xc] + 0x44));

  Probe_UpdateMapScroll(param_1[0xb],param_1);

  DynEntity_StepPhysicsY(param_1,iVar1 >> 3,iVar4 >> 3);

  DynEntity_StepPhysicsX(param_1,iVar2 >> 3,iVar5 >> 3);

  return;

}

/* ========================================================================= */
/* 0x0802744C: DynSprite_GetTableEntry */
/* ========================================================================= */
undefined4 DynSprite_GetTableEntry(int param_1)



{

  return *(u32 *)(param_1 * 4 + *(int *)(*DAT_08027464 * 4 + DAT_08027460));

}

/* ========================================================================= */
/* 0x08027468: DynSprite_HashLookup */
/* ========================================================================= */
undefined4 DynSprite_HashLookup(char *param_1)



{

  u16 uVar1;

  int iVar2;

  int iVar3;

  u16 *puVar4;

  u16 *puVar5;

  u16 *puVar6;

  u16 uVar7;

  int iVar8;

  int iVar9;
  if (*param_1 != '\0') {

    iVar8 = 0;

    iVar2 = *(int *)(param_1 + 0x40);

    if (0 < iVar2) {

      do {

        iVar9 = iVar8 * 4;

        iVar3 = __umodsi3(*DAT_080274e8,*(u32 *)(param_1 + iVar9 + 0x28));

        iVar8 = iVar8 + 1;

        if (iVar3 == 0) {

          iVar3 = *(int *)(param_1 + iVar9 + 0x10);

          puVar5 = *(u16 **)(param_1 + iVar9 + 0x1c);

          if (param_1[0x44] == '\0') {

            iVar9 = *(int *)(param_1 + iVar9 + 0x34) + -1;

            if (-1 < iVar9) {

              puVar6 = puVar5 + iVar9;

              uVar7 = *(u16 *)((u32)*puVar5 * 2 + iVar3);

              do {

                puVar4 = (u16 *)((u32)*puVar6 * 2 + iVar3);

                uVar1 = *puVar4;

                *puVar4 = uVar7;

                puVar6 = puVar6 + -1;

                iVar9 = iVar9 + -1;

                uVar7 = uVar1;

              } while (-1 < iVar9);

            }

          }

          else {

            iVar9 = *(int *)(param_1 + iVar9 + 0x34);

            uVar7 = *(u16 *)((u32)puVar5[iVar9 + -1] * 2 + iVar3);

            if (0 < iVar9) {

              do {

                puVar4 = (u16 *)((u32)*puVar5 * 2 + iVar3);

                uVar1 = *puVar4;

                *puVar4 = uVar7;

                puVar5 = puVar5 + 1;

                iVar9 = iVar9 + -1;

                uVar7 = uVar1;

              } while (iVar9 != 0);

            }

          }

        }

      } while (iVar8 < iVar2);

    }

  }

  return;

}

/* ========================================================================= */
/* 0x08027684: DynSprite_InitTransform */
/* ========================================================================= */
undefined4 DynSprite_InitTransform(int *param_1)



{

  int iVar1;

  int iVar2;

  u32 uVar3;

  u32 uVar4;
  iVar2 = DAT_080276a8[2];

  iVar1 = *param_1;

  uVar3 = *DAT_080276a8;

  uVar4 = DAT_080276a8[1];

  *(u32 *)(iVar1 + 0x84) = uVar3;

  *(u32 *)(iVar1 + 0x74) = uVar3;

  *(u32 *)(iVar1 + 0x78) = uVar4;

  *(int *)(iVar1 + 0x7c) = -iVar2;

  *(int *)(iVar1 + 4) = param_1[4];

  return;

}

/* ========================================================================= */
/* 0x080276AC: DynSprite_AttachToCamera */
/* ========================================================================= */
undefined8 DynSprite_AttachToCamera(int param_1)



{

  u32 *puVar1;
  FUN_0800cdf8();

  *(u32 *)(param_1 + 0xc) = DAT_080276d8;

  puVar1 = DAT_080276dc;

  MagmaSphere_SetCameraTarget(*DAT_080276dc,0);

  *(u32 *)(param_1 + 0x10) = 0;

  MagmaSphere_SetSubState(*puVar1,1);

  return param_1;

}

/* ========================================================================= */
/* 0x080276E0: DynSprite_SetAnimState */
/* ========================================================================= */
void DynSprite_SetAnimState(int param_1,undefined4 param_2)



{

  *(u32 *)(param_1 + 0x60) = param_2;

  return;

}

/* ========================================================================= */
/* 0x080276E4: DynSprite_SyncPalette */
/* ========================================================================= */
void DynSprite_SyncPalette(int param_1)



{

  u32 uVar1;

  u32 uVar2;

  

  if (*(int *)(param_1 + 0x60) < 0) {

    uVar2 = *DAT_08027710;

    uVar1 = FUN_08009584(param_1);

    uVar1 = PaletteCache_GetBuffer(uVar2,uVar1);

    PaletteCache_FindOrAlloc(uVar2,uVar1);

  }

  return;

}

/* ========================================================================= */
/* 0x08027714: DynSprite_SubmitToPipeline */
/* ========================================================================= */
undefined4 DynSprite_SubmitToPipeline(int param_1,undefined4 param_2,int param_3)



{  if (*(int *)(param_1 + 0x44) != -1) {

    FUN_0800971c(param_1,param_2,param_3 + *DAT_0802773c);

  }

  return;

}

/* ========================================================================= */
/* 0x0802792C: DynSprite_InitGroup */
/* ========================================================================= */
undefined4 DynSprite_InitGroup(int param_1,int param_2)



{

  u8 bVar1;

  char cVar2;

  u32 uVar3;

  u8 *pbVar4;

  int iVar5;

  int iVar6;

  int iVar7;
  u8 local_1c [4];

  

  *(bool *)(param_1 + 0x18) = param_2 == 2;

  *(int *)(param_1 + 0x1c) = param_2;

  iVar5 = 0;

  iVar7 = 0x25;

  do {

    DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + iVar5,0xffffffff);

    iVar5 = iVar5 + 100;

    iVar7 = iVar7 + -1;

  } while (-1 < iVar7);

  uVar3 = SpriteObj_GetFrame(*DAT_08027a20,0x1b);

  iVar5 = DAT_08027a24;

  iVar7 = *(int *)(param_1 + 0x68);

  iVar6 = iVar7 + DAT_08027a24;

  *(u32 *)(iVar6 + 0x2c) = uVar3;

  *(char *)(iVar7 + DAT_08027a2c) = (char)*(u32 *)(DAT_08027a28 + 0x34);

  FUN_0800962c(iVar6);

  FUN_08009620(iVar6);

  FUN_0800956c(iVar6,0);

  bVar1 = FUN_08008f70(*(int *)(param_1 + 0x68) + iVar5);

  pbVar4 = (u8 *)(*(int *)(param_1 + 0x68) + DAT_08027a30);

  *pbVar4 = *pbVar4 & 0xf0 | bVar1 & 0xf;

  iVar5 = 0;

  do {

    if (iVar5 == 0x16) {

      cVar2 = MagmaSphere_GetArenaIndex(*DAT_08027a34);

      iVar7 = *(int *)(param_1 + 0x68) + DAT_08027a38;

      *(char *)(*(int *)(param_1 + 0x68) + DAT_08027a38 + 0x40) = cVar2 + '\b';

      FUN_0800962c(iVar7);

      FUN_08009620(iVar7);

      FUN_0800956c(iVar7,0);

    }

    if ((iVar5 == 0x18) && (*(int *)(param_1 + 0x1c) == 2)) {

      cVar2 = FUN_0802e010();

      if (cVar2 == '\0') {

        iVar7 = *(int *)(param_1 + 0x68) + 0x960;

        *(u8 *)(*(int *)(param_1 + 0x68) + 0x9a0) = 0xd;

        FUN_0800962c(iVar7);

        FUN_08009620(iVar7);

        FUN_0800956c(iVar7,0);

      }

      else {

        iVar7 = *(int *)(param_1 + 0x68) + 0x960;

        *(u8 *)(*(int *)(param_1 + 0x68) + 0x9a0) = 8;

        FUN_0800962c(iVar7);

        FUN_08009620(iVar7);

        FUN_0800956c(iVar7,0);

      }

    }

    if (iVar5 - 0x16U < 0x10) {

                    /* WARNING: Could not recover jumptable at 0x08027a74. Too many branches */

                    /* WARNING: Treating indirect jump as call */

      uVar3 = (**(code **)((iVar5 - 0x16U) * 4 + DAT_08027a78))();

      return uVar3;

    }

    bVar1 = FUN_08008f70(*(int *)(param_1 + 0x68) + iVar5 * 100);

    iVar7 = MagmaSphere_GetArenaIndex(*DAT_08027b1c);

    if (((iVar7 == -1) && (*(char *)(param_1 + 0x18) != '\0')) && (iVar5 - 0xeU < 0x12)) {

                    /* WARNING: Could not recover jumptable at 0x08027b18. Too many branches */

                    /* WARNING: Treating indirect jump as call */

      uVar3 = (**(code **)(PTR_PTR_08027b20 + (iVar5 - 0xeU) * 4))();

      return uVar3;

    }

    pbVar4 = (u8 *)(iVar5 * 100 + *(int *)(param_1 + 0x68) + 0x35);

    *pbVar4 = *pbVar4 & 0xf0 | bVar1 & 0xf;

    if (*(int *)(param_1 + 0x1c) == 1) {

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + iVar5 * 100,*(u8 *)(iVar5 + DAT_08027c18));

    }

    else if (*(int *)(param_1 + 0x1c) == 2) {

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + iVar5 * 100,*(u8 *)(iVar5 + DAT_08027c60));

    }

    iVar7 = DAT_08027c64;

    iVar5 = iVar5 + 1;

  } while (iVar5 < 0x26);

  *(u8 **)DAT_08027c64 = local_1c;

  *(int *)(iVar7 + 4) = param_1 + 0x44;

  *(u32 *)(iVar7 + 8) = DAT_08027c68;

  return 0;

}

/* ========================================================================= */
/* 0x08027C6C: DynSprite_UpdateGroup */
/* ========================================================================= */
undefined4 DynSprite_UpdateGroup(int *param_1)



{

  u32 *puVar1;

  u32 *puVar2;

  char cVar3;

  int iVar4;
  puVar1 = DAT_08027ca8;

  *DAT_08027ca8 = 0;

  if ((char)param_1[6] != '\0') {

    FUN_080288a8(param_1);

  }

  FUN_080282a0(param_1);

  puVar2 = DAT_08027cac;

  iVar4 = MagmaSphere_GetArenaIndex(*DAT_08027cac);

  if (iVar4 == -1) {

    cVar3 = MagmaSphere_GetFlagA0(*puVar2);

    if (cVar3 == '\0') {

      cVar3 = MagmaSphere_GetFlagA4(*puVar2);

      if (cVar3 != '\0') {

        *puVar1 = 0;

        FUN_08008e58(param_1[0x1a] + 0xe10);

        DynSprite_SubmitToPipeline(param_1[0x1a] + 0xe10,0,0);

        FUN_08008e58(param_1[0x1a] + 0xe74);

        DynSprite_SubmitToPipeline(param_1[0x1a] + 0xe74,0,0);

        FUN_08008e58(param_1[0x1a] + 0xdac);

        DynSprite_SubmitToPipeline(param_1[0x1a] + 0xdac,0,0);

      }

    }

    else {

      *puVar1 = 0;

      iVar4 = DAT_08027cdc;

      FUN_08008e58(param_1[0x1a] + DAT_08027cdc);

      DynSprite_SubmitToPipeline(param_1[0x1a] + iVar4,0,0);

    }

    if (((*(char *)(*DAT_08027d68 + 0x88) != '\0') && (*param_1 == 0)) && (param_1[2] == 0)) {

      DynSprite_DispatchStateMachine(param_1);

    }

    FUN_080283a0(param_1);

    FUN_08028788(param_1);

  }

  else {

    DynSprite_PostStepGroup(param_1);

  }

  return;

}

/* ========================================================================= */
/* 0x08027D6C: DynSprite_PostStepGroup */
/* ========================================================================= */
undefined4 DynSprite_PostStepGroup(int param_1)



{

  int iVar1;

  u32 uVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int *piVar6;
  *DAT_08027e10 = 0;

  iVar1 = DAT_08027e14;

  iVar4 = *(int *)(param_1 + 0x68);

  piVar6 = (int *)(iVar4 + DAT_08027e18);

  iVar3 = *(int *)(DAT_08027e14 + 0xb4);

  *piVar6 = *(int *)(DAT_08027e14 + 0xb0) << 8;

  piVar6[1] = iVar3 << 8;

  iVar3 = 0;

  if (*(char *)((u32)*(u8 *)(iVar4 + DAT_08027e1c) * 0x1c + *(int *)piVar6[0xb] + 0x16) == '\0')

  {

    iVar3 = -1;

  }

  piVar6[0x11] = iVar3;

  DynSprite_SubmitToPipeline(piVar6,0,0);

  iVar3 = MagmaSphere_GetArenaTimeLimit(*DAT_08027e20);

  if (0 < iVar3) {

    iVar5 = *(int *)(param_1 + 0x68);

    piVar6 = (int *)(iVar5 + DAT_08027e24);

    iVar4 = *(int *)(iVar1 + 0xbc);

    *piVar6 = *(int *)(iVar1 + 0xb8) << 8;

    piVar6[1] = iVar4 << 8;

    iVar3 = iVar3 + -1;

    uVar2 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08027e28) * 0x1c + *(int *)piVar6[0xb] +

                           0x16);

    if ((int)uVar2 <= iVar3) {

      iVar3 = uVar2 - 1;

    }

    piVar6[0x11] = iVar3;

    DynSprite_SubmitToPipeline(piVar6,0,0);

  }

  return;

}

/* ========================================================================= */
/* 0x08027E2C: DynSprite_DispatchStateMachine */
/* ========================================================================= */
undefined4 DynSprite_DispatchStateMachine(int param_1)



{

  u32 *puVar1;

  char cVar2;

  int iVar3;

  int iVar4;

  u32 uVar5;

  u32 uVar6;

  u8 uVar7;
  *DAT_08027ec0 = 0;

  cVar2 = MagmaSphere_CheckStatusFlags(*DAT_08027ec4);

  if (cVar2 == '\0') {

    if (*(int *)(param_1 + 0x1c) == 1) {

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x578,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027fd0,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027fd4,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x708,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 2000,6);

      iVar4 = DAT_08027fd8;

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027fd8,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x640,6);

      iVar3 = *(int *)(param_1 + 0x68) + DAT_08027fdc;

    }

    else {

      if (*(int *)(param_1 + 0x1c) != 2) {

        iVar4 = *(int *)(param_1 + 0x68);

        uVar7 = 1;

        goto LAB_0802806c;

      }

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x578,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08028058,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_0802805c,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x708,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 2000,6);

      iVar4 = DAT_08028060;

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08028060,6);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x640,6);

      iVar3 = *(int *)(param_1 + 0x68) + DAT_08028064;

    }

    DynSprite_SetAnimState(iVar3,6);

    DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + iVar4,6);

  }

  else {

    if (*(int *)(param_1 + 0x1c) == 1) {

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x578,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027ec8,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027ecc,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x708,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 2000,0xd);

      iVar4 = DAT_08027ed0;

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027ed0,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x640,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027ed4,0xd);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + iVar4,0xd);

      goto LAB_080280b6;

    }

    if (*(int *)(param_1 + 0x1c) == 2) {

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x578,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027f50,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027f54,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x708,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 2000,0xc);

      iVar4 = DAT_08027f58;

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027f58,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + 0x640,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + DAT_08027f5c,0xc);

      DynSprite_SetAnimState(*(int *)(param_1 + 0x68) + iVar4,0xc);

      goto LAB_080280b6;

    }

    iVar4 = *(int *)(param_1 + 0x68);

    uVar7 = 4;

LAB_0802806c:

    *(u8 *)(iVar4 + 0x5b8) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + 0x61c) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + 0x6e4) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + 0x748) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + 0x810) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + 0x874) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + 0x680) = uVar7;

    iVar4 = DAT_0802827c;

    *(u8 *)(*(int *)(param_1 + 0x68) + DAT_0802827c) = uVar7;

    *(u8 *)(*(int *)(param_1 + 0x68) + iVar4 + 200) = uVar7;

  }

LAB_080280b6:

  puVar1 = DAT_08028280;

  iVar4 = MagmaSphere_GetSlopeX(*DAT_08028280);

  if (*(int *)(param_1 + 0x30) != iVar4) {

    uVar5 = MagmaSphere_GetSlopeX(*puVar1);

    *(u32 *)(param_1 + 0x30) = uVar5;

    iVar4 = LevelTransition_CalcVolume(uVar5,10);

    iVar3 = *(int *)(param_1 + 0x68);

    uVar6 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + 0x5b8) * 0x1c + **(int **)(iVar3 + 0x5a4) + 0x16

                           );

    if ((int)uVar6 <= iVar4) {

      iVar4 = uVar6 - 1;

    }

    *(int *)(iVar3 + 0x5bc) = iVar4;

    iVar4 = __umodsi3(*(u32 *)(param_1 + 0x30),10);

    uVar6 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + DAT_08028288) * 0x1c +

                            **(int **)(iVar3 + DAT_08028284 + 0x2c) + 0x16);

    if ((int)uVar6 <= iVar4) {

      iVar4 = uVar6 - 1;

    }

    *(int *)(iVar3 + DAT_08028284 + 0x44) = iVar4;

  }

  puVar1 = DAT_08028280;

  iVar4 = MagmaSphere_GetSlopeY(*DAT_08028280);

  if (*(int *)(param_1 + 0x34) != iVar4) {

    uVar5 = MagmaSphere_GetSlopeY(*puVar1);

    *(u32 *)(param_1 + 0x34) = uVar5;

    iVar4 = LevelTransition_CalcVolume(uVar5,10);

    iVar3 = *(int *)(param_1 + 0x68);

    uVar6 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + DAT_08028290) * 0x1c +

                            **(int **)(iVar3 + DAT_0802828c + 0x2c) + 0x16);

    if ((int)uVar6 <= iVar4) {

      iVar4 = uVar6 - 1;

    }

    *(int *)(iVar3 + DAT_0802828c + 0x44) = iVar4;

    iVar4 = __umodsi3(*(u32 *)(param_1 + 0x34),10);

    uVar6 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + 0x748) * 0x1c + **(int **)(iVar3 + 0x734) + 0x16

                           );

    if ((int)uVar6 <= iVar4) {

      iVar4 = uVar6 - 1;

    }

    *(int *)(iVar3 + 0x74c) = iVar4;

  }

  puVar1 = DAT_08028280;

  iVar4 = MagmaSphere_GetSlopeZ(*DAT_08028280);

  if (*(int *)(param_1 + 0x38) != iVar4) {

    iVar4 = MagmaSphere_GetSlopeZ(*puVar1);

    *(int *)(param_1 + 0x38) = iVar4;

    iVar3 = *(int *)(param_1 + 0x68);

    uVar6 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + 0x810) * 0x1c + **(int **)(iVar3 + 0x7fc) + 0x16

                           );

    if ((int)uVar6 <= iVar4) {

      iVar4 = uVar6 - 1;

    }

    *(int *)(iVar3 + 0x814) = iVar4;

    uVar5 = 0;

    if (*(char *)((u32)*(u8 *)(iVar3 + DAT_08028298) * 0x1c +

                  **(int **)(iVar3 + DAT_08028294 + 0x2c) + 0x16) == '\0') {

      uVar5 = 0xffffffff;

    }

    *(u32 *)(iVar3 + DAT_08028294 + 0x44) = uVar5;

  }

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + 0x578,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + DAT_08028284,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + DAT_0802828c,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + 0x708,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + 2000,0,0);

  iVar4 = DAT_08028294;

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + DAT_08028294,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + 0x640,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + DAT_0802829c,0,0);

  DynSprite_SubmitToPipeline(*(int *)(param_1 + 0x68) + iVar4,0,0);

  return;

}

