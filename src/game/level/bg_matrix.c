/*
 * src/game/level/bg_matrix.c
 *
 * Motor de Matrices de Transformación y Cinemática Afín
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1:1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x0800c8fc - 0x0800e62c (24 funciones).
 */

#include "core.h"
#include "engine/util/math_util.h"
#include "game/level/bg_affine.h"

/* Tipos y macros de compatibilidad de Ghidra */
#ifndef CONCAT44
#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
#endif

typedef u8  u8;
typedef u16 u16;
typedef u32 u32;
typedef u64 u64;
typedef u8  u8;
typedef u32 u32;

/* Declaraciones de funciones del motor y baserom.gba */
extern void GetSpriteBodyBox(void *box, void *sprite);
extern u32  AabbOverlaps(void *boxA, void *boxB);
extern void Sprite_ResetStepTimer(void *sprite);
extern void Sprite_ResetFrame(void *sprite);
extern void Sprite_SetAnimDone(void *sprite, u32 done);
extern void OperatorDelete(void *ptr);
extern void BrightnessFade_IsActive(void *fadeMgr, u32 mode, u32 alpha);
extern void DynEntity_DispatchCallbacks(void *mgr, s32 entityId, void *entity, s32 param, u8 flag);
extern u8   Probe_GetTileAttributes(void *probeMgr, s32 tileX, s32 tileY);
extern void *FUN_0801b528(void *mgr, s32 tileX, s32 tileY);

/* Literales de datos y tablas globales de baserom.gba */
static const void *const DAT_0800cdf4 = (const void *)0x087f885c;
static const void *const DAT_0800ce04 = (const void *)0x087f885c;
static void **const DAT_0800d40c = (void **)0x02000e6c;
static void **const DAT_0800d4f0 = (void **)0x02000ed0;
static void **const DAT_0800d4f4 = (void **)0x02000e88;
static const void *const DAT_0800d570 = (const void *)0x081ce4a4;
static const void *const DAT_0800d650 = (const void *)0x081ce4a4;
static void **const DAT_0800d7a0 = (void **)0x020001c8;
static void **const DAT_0800d814 = (void **)0x020001c8;
static s32 *const DAT_0800d818 = (s32 *)0x020001cc;
static void **const DAT_0800e0ec = (void **)0x02000ea4;
static void **const DAT_0800e140 = (void **)0x02000ea4;
static void ***const DAT_0800e240 = (void ***)0x02000e88;
static const s16 *const DAT_0800e2b4 = (const s16 *)0x081cd704;
static u32 *const DAT_0800e2b8 = (u32 *)0x020001cc;
static void **const DAT_0800e310 = (void **)0x020001c8;
static const void *const DAT_0800e648 = (const void *)0x087f88d4;

/* =========================================================================
 * 0x0800c8fc -> BgMatrix_ResetVelocity
 * ========================================================================= */


void BgMatrix_ResetVelocity(int param_1)



{
  if (0 < *(int *)(param_1 + 0x84)) {

    *(int *)(param_1 + 0x84) = 0;

  }

  if (0 < *(int *)(param_1 + 0x74)) {

    *(u32 *)(param_1 + 0x74) = 0;

  }

  if (0 < *(int *)(param_1 + 0x78)) {

    *(u32 *)(param_1 + 0x78) = 0;

  }

  return;

}





/* =========================================================================
 * 0x0800c95c -> BgMatrix_CheckBodyBoxOverlap
 * ========================================================================= */


u32 BgMatrix_CheckBodyBoxOverlap(u32 param_1,u32 param_2)



{

  u32 uVar1;
  u8 auStack_1c [8];

  int local_14;

  

  uVar1 = 0;

  GetSpriteBodyBox(auStack_1c,param_1);

  if (0 < local_14) {

    uVar1 = AabbOverlaps(auStack_1c,param_2);

    uVar1 = uVar1 & 0xff;

  }

  return uVar1;

}





/* =========================================================================
 * 0x0800c9ec -> BgMatrix_SetTargetVelocity
 * ========================================================================= */


void BgMatrix_SetTargetVelocity(int param_1,u32 param_2,u32 param_3,u32 param_4)



{
  if (*(char *)(param_1 + 0xdc) == '\0') {

    *(u32 *)(param_1 + 0x80) = param_2;

  }

  *(u32 *)(param_1 + 0x68) = param_2;

  *(u32 *)(param_1 + 0x6c) = param_3;

  *(u32 *)(param_1 + 0x70) = param_4;

  return;

}





/* =========================================================================
 * 0x0800ca14 -> BgMatrix_DecrementTimer
 * ========================================================================= */


void BgMatrix_DecrementTimer(int param_1)



{

  char cVar1;
  cVar1 = *(char *)(param_1 + 0xb1);

  if (cVar1 != '\0') {

    *(char *)(param_1 + 0xb1) = cVar1 + -1;

  }

  return;

}





/* =========================================================================
 * 0x0800caa8 -> BgMatrix_IncrementCounter
 * ========================================================================= */


void BgMatrix_IncrementCounter(int param_1)



{
  if (*(char *)(param_1 + 0xa8) == '\0') {

    *(char *)(param_1 + 0xb4) = *(char *)(param_1 + 0xb4) + '\x01';

  }

  return;

}





/* =========================================================================
 * 0x0800cb50 -> BgMatrix_GetElement
 * ========================================================================= */


u32 BgMatrix_GetElement(int param_1,int param_2)



{

  u32 uVar1;
  if ((*(char *)(param_1 + 0xa8) == '\0') &&

     ((param_2 < 5 || (param_2 < (int)(u32)*(u8 *)(param_1 + 0xb4))))) {

    uVar1 = *(u32 *)(param_1 + 0xb8 + param_2 * 4);

  }

  else {

    uVar1 = 0;

  }

  return uVar1;

}





/* =========================================================================
 * 0x0800cba4 -> BgMatrix_Stub
 * ========================================================================= */


void BgMatrix_Stub(void)



{

  return;

}





/* =========================================================================
 * 0x0800cba8 -> BgMatrix_SetState
 * ========================================================================= */


void BgMatrix_SetState(int param_1,u32 param_2)



{

  *(u32 *)(param_1 + 8) = param_2;

  return;

}





/* =========================================================================
 * 0x0800cbb0 -> BgMatrix_ApplyOrientation
 * ========================================================================= */


void BgMatrix_ApplyOrientation(u32 param_1,int param_2,int *param_3)



{

  int iVar1;

  int iVar2;
  if ((int)((u32)*(u8 *)(param_2 + 0x34) * 0x4000000) < 0) {

    iVar1 = param_3[2];

    iVar2 = param_3[1];

    *(int *)(param_2 + 0x74) = -*param_3;

    *(int *)(param_2 + 0x78) = iVar2;

    *(int *)(param_2 + 0x7c) = -iVar1;

  }

  else {

    iVar1 = param_3[1];

    iVar2 = param_3[2];

    *(int *)(param_2 + 0x74) = *param_3;

    *(int *)(param_2 + 0x78) = iVar1;

    *(int *)(param_2 + 0x7c) = iVar2;

  }

  return;

}





/* =========================================================================
 * 0x0800cd9c -> BgMatrix_SetSpriteAnim
 * ========================================================================= */


u32 BgMatrix_SetSpriteAnim(u32 param_1,int param_2,u32 param_3)



{
  bool bVar1;

  

  bVar1 = *(u8 *)(param_2 + 0x40) != param_3;

  if (bVar1) {

    *(u8 *)(param_2 + 0x40) = (u8)param_3;

    Sprite_ResetStepTimer(param_2);

    Sprite_ResetFrame(param_2);

    Sprite_SetAnimDone(param_2,0);

    *(u8 *)(param_2 + 0x18) = *(u8 *)(param_2 + 0x18) & 0xf7;

  }

  return (u32)bVar1;

}





/* =========================================================================
 * 0x0800cdd8 -> BgMatrix_Destroy
 * ========================================================================= */


void BgMatrix_Destroy(int param_1,u32 param_2)



{
  *(u32 *)(param_1 + 0xc) = DAT_0800cdf4;

  if ((param_2 & 1) != 0) {

    OperatorDelete(param_1);

  }

  return;

}





/* =========================================================================
 * 0x0800cdf8 -> BgMatrix_Init
 * ========================================================================= */


void BgMatrix_Init(int param_1)



{

  *(u32 *)(param_1 + 0xc) = DAT_0800ce04;

  *(u32 *)(param_1 + 8) = 0;

  return;

}





/* =========================================================================
 * 0x0800ce10 -> BgMatrix_PopState
 * ========================================================================= */


void BgMatrix_PopState(int param_1)



{

  int iVar1;

  int *piVar2;
  piVar2 = (int *)(param_1 + 400);

  if (0 < *piVar2) {

    iVar1 = *piVar2 + -1;

    *piVar2 = iVar1;

    iVar1 = iVar1 * 0xc;

    *(u32 *)(param_1 + 0x1d0) = *(u32 *)(param_1 + 0x10 + iVar1);

    iVar1 = *(int *)(param_1 + 0x14 + iVar1);

    if (iVar1 != 0) {

      *(int *)(param_1 + 0x1cc) = iVar1;

    }

    *(u32 *)(param_1 + 8) = *(u32 *)(param_1 + 0x18 + *piVar2 * 0xc);

  }

  return;

}





/* =========================================================================
 * 0x0800d274 -> BgMatrix_StepTransform
 * ========================================================================= */


void BgMatrix_StepTransform(int *param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int *piVar4;
  *(u8 *)(*param_1 + 0x18) = *(u8 *)(*param_1 + 0x18) | 0x80;

  BgMatrix_ProcessCommand(param_1,0);

  if (param_1[0x66] != 0) {

    iVar3 = *param_1;

    if ((int)((u32)*(u8 *)(iVar3 + 0x34) * 0x8000000) < 0) {

      iVar2 = param_1[0x6a];

      iVar1 = param_1[0x69];

      *(int *)(iVar3 + 0x68) = -param_1[0x68];

      *(int *)(iVar3 + 0x6c) = iVar1;

      *(int *)(iVar3 + 0x70) = -iVar2;

    }

    else {

      iVar2 = param_1[0x69];

      iVar1 = param_1[0x6a];

      *(int *)(iVar3 + 0x68) = param_1[0x68];

      *(int *)(iVar3 + 0x6c) = iVar2;

      *(int *)(iVar3 + 0x70) = iVar1;

    }

  }

  piVar4 = (int *)*param_1;

  if (param_1[0x67] != 0) {

    iVar1 = param_1[0x6c];

    iVar3 = param_1[0x6d];

    piVar4[0x1d] = param_1[0x6b];

    piVar4[0x1e] = iVar1;

    piVar4[0x1f] = iVar3;

  }

  param_1[0x71] = *piVar4;

  param_1[0x72] = piVar4[1];

  return;

}





/* =========================================================================
 * 0x0800d328 -> BgMatrix_ProcessCommand
 * ========================================================================= */


void BgMatrix_ProcessCommand(int *param_1,int param_2)



{

  u8 bVar1;

  int iVar2;

  u32 uVar3;

  int iVar4;

  u32 uVar5;

  int *piVar6;

  int iVar7;

  int *piVar8;

  int iVar9;

  int *piVar10;
  bool bVar11;

  

  piVar8 = param_1 + 0x74;

  piVar6 = (int *)(param_2 * 0x24 + *piVar8);

  iVar2 = *piVar6;

  if (iVar2 == 0xc) {

    iVar2 = param_1[2];

    uVar3 = *(u32 *)(iVar2 * 0x24 + *piVar8 + 0x18);

    iVar9 = piVar6[2];

    iVar7 = piVar6[1];

    piVar6 = param_1 + 100;

    iVar4 = *piVar6;

    piVar8 = param_1 + 0x74;

    param_1[iVar4 * 3 + 4] = *piVar8;

    param_1[iVar4 * 3 + 5] = param_1[0x73];

    param_1[iVar4 * 3 + 6] = *(int *)(iVar2 * 0x24 + *piVar8 + 0x1c);

    *piVar6 = *piVar6 + 1;

    *piVar8 = iVar7;

    if (iVar9 != 0) {

      param_1[0x73] = iVar9;

    }

    BgMatrix_ProcessCommand(param_1,uVar3);

    return;

  }

  if (iVar2 == 0xd) {

    BgMatrix_PopState(param_1);

    BgMatrix_ProcessCommand(param_1,param_1[2]);

  }

  else {

    if (iVar2 == 0xf) {

      iVar2 = piVar6[2];

      param_1[0x74] = piVar6[1];

      param_1[0x73] = iVar2;

      BgMatrix_ProcessCommand(param_1,0);

      return;

    }

    if (iVar2 == 0xe) {

      BrightnessFade_IsActive(*DAT_0800d40c,piVar6[1],0x100);

      iVar2 = *piVar8;

    }

    else {

      if (iVar2 != 0x10) goto LAB_0800d43e;

      iVar2 = *(int *)(*param_1 + 0x10);

      if (iVar2 != 0) {

        DynEntity_DispatchCallbacks

                  (*DAT_0800d4f0,iVar2,*param_1,piVar6[1],

                   (u8)((u8)((u32)-piVar6[2] >> 0x18) | (u8)((u32)piVar6[2] >> 0x18)) >> 7);

      }

      iVar2 = *piVar8;

    }

    param_2 = *(int *)(param_2 * 0x24 + iVar2 + 0x18);

  }

LAB_0800d43e:

  param_1[2] = param_2;

  if ((*(u32 *)(param_2 * 0x24 + param_1[0x74] + 0x20) & 0x20) != 0) {

    *(u8 *)(*param_1 + 0x34) = *(u8 *)(*param_1 + 0x34) & 0xef;

  }

  if ((*(u32 *)(param_1[2] * 0x24 + param_1[0x74] + 0x20) & 1) != 0) {

    piVar8 = (int *)*param_1;

    if (((*(int *)*DAT_0800d4f4 < *piVar8) &&

        (-1 < (int)((u32)*(u8 *)(piVar8 + 0xd) * 0x8000000))) ||

       ((*piVar8 < *(int *)*DAT_0800d4f4 && ((int)((u32)*(u8 *)(piVar8 + 0xd) * 0x8000000) < 0)))

       ) {

      bVar1 = *(u8 *)(*param_1 + 0x34);

      *(u8 *)(*param_1 + 0x34) = bVar1 & 0xef | (-1 < (int)((u32)bVar1 * 0x8000000)) << 4;

    }

  }

  if ((*(u32 *)(param_1[2] * 0x24 + param_1[0x74] + 0x20) & 0x40) == 0) {

    *(u8 *)(*param_1 + 0x18) = *(u8 *)(*param_1 + 0x18) | 4;

  }

  else {

    *(u8 *)(*param_1 + 0x18) = *(u8 *)(*param_1 + 0x18) & 0xfb;

  }

  piVar8 = param_1 + 0x74;

  iVar2 = *(int *)(param_1[2] * 0x24 + *piVar8 + 8);

  if (iVar2 != -1) {

    piVar10 = param_1 + 0x68;

    piVar6 = (int *)(iVar2 * 0xc + DAT_0800d570);

    iVar2 = piVar6[1];

    iVar4 = piVar6[2];

    *piVar10 = *piVar6;

    param_1[0x69] = iVar2;

    param_1[0x6a] = iVar4;

    iVar2 = *param_1;

    if ((int)((u32)*(u8 *)(iVar2 + 0x34) * 0x8000000) < 0) {

      if ((*(u32 *)(param_1[2] * 0x24 + *piVar8 + 0x20) & 2) == 0) {

        iVar7 = param_1[0x6a];

        iVar4 = param_1[0x69];

        *(int *)(iVar2 + 0x68) = -*piVar10;

        *(int *)(iVar2 + 0x6c) = iVar4;

        *(int *)(iVar2 + 0x70) = -iVar7;

      }

      else {

        iVar4 = -*piVar10;

        iVar7 = -param_1[0x6a];

        iVar9 = param_1[0x69];

LAB_0800d5ba:

        *(int *)(iVar2 + 0x80) = iVar4;

        *(int *)(iVar2 + 0x68) = iVar4;

        *(int *)(iVar2 + 0x6c) = iVar9;

        *(int *)(iVar2 + 0x70) = iVar7;

      }

    }

    else {

      if ((*(u32 *)(param_1[2] * 0x24 + *piVar8 + 0x20) & 2) != 0) {

        iVar4 = *piVar10;

        iVar9 = param_1[0x69];

        iVar7 = param_1[0x6a];

        goto LAB_0800d5ba;

      }

      iVar7 = param_1[0x69];

      iVar4 = param_1[0x6a];

      *(int *)(iVar2 + 0x68) = *piVar10;

      *(int *)(iVar2 + 0x6c) = iVar7;

      *(int *)(iVar2 + 0x70) = iVar4;

    }

  }

  piVar8 = param_1 + 0x74;

  iVar2 = *(int *)(param_1[2] * 0x24 + *piVar8 + 0xc);

  if (iVar2 != -1) {

    piVar10 = param_1 + 0x6b;

    piVar6 = (int *)(iVar2 * 0xc + DAT_0800d650);

    iVar2 = piVar6[1];

    iVar4 = piVar6[2];

    *piVar10 = *piVar6;

    param_1[0x6c] = iVar2;

    param_1[0x6d] = iVar4;

    iVar2 = *param_1;

    if ((int)((u32)*(u8 *)(iVar2 + 0x34) * 0x4000000) < 0) {

      if ((*(u32 *)(param_1[2] * 0x24 + *piVar8 + 0x20) & 2) == 0) {

        iVar7 = param_1[0x6d];

        iVar4 = param_1[0x6c];

        *(int *)(iVar2 + 0x74) = -*piVar10;

        *(int *)(iVar2 + 0x78) = iVar4;

        *(int *)(iVar2 + 0x7c) = -iVar7;

      }

      else {

        iVar4 = -*piVar10;

        iVar7 = -param_1[0x6d];

        iVar9 = param_1[0x6c];

LAB_0800d69a:

        *(int *)(iVar2 + 0x84) = iVar4;

        *(int *)(iVar2 + 0x74) = iVar4;

        *(int *)(iVar2 + 0x78) = iVar9;

        *(int *)(iVar2 + 0x7c) = iVar7;

      }

    }

    else {

      if ((*(u32 *)(param_1[2] * 0x24 + *piVar8 + 0x20) & 2) != 0) {

        iVar4 = *piVar10;

        iVar9 = param_1[0x6c];

        iVar7 = param_1[0x6d];

        goto LAB_0800d69a;

      }

      iVar7 = param_1[0x6c];

      iVar4 = param_1[0x6d];

      *(int *)(iVar2 + 0x74) = *piVar10;

      *(int *)(iVar2 + 0x78) = iVar7;

      *(int *)(iVar2 + 0x7c) = iVar4;

    }

  }

  bVar11 = (*(u32 *)(param_1[2] * 0x24 + param_1[0x74] + 0x20) & 8) == 0;

  if (bVar11) {

    iVar2 = *param_1;

  }

  else {

    iVar2 = *param_1;

  }

  *(bool *)(iVar2 + 0x38) = bVar11;

  iVar2 = *(int *)(param_1[2] * 0x24 + param_1[0x74] + 4);

  if (iVar2 + 2U < 2) {

    if (iVar2 == -2) {

      *(u8 *)(*param_1 + 0x38) = 0;

      iVar2 = *param_1;

      bVar1 = *(u8 *)(iVar2 + 0x19) | 4;

      goto LAB_0800d75c;

    }

  }

  else {

    iVar4 = *param_1;

    *(char *)(iVar4 + 0x40) = (char)iVar2;

    Sprite_ResetStepTimer(iVar4);

    Sprite_ResetFrame(iVar4);

    Sprite_SetAnimDone(iVar4,0);

    param_1[0x7c] = *(int *)(param_1[2] * 0x24 + param_1[0x74] + 4);

  }

  iVar2 = *param_1;

  bVar1 = *(u8 *)(iVar2 + 0x19) & 0xfb;

LAB_0800d75c:

  *(u8 *)(iVar2 + 0x19) = bVar1;

  if (*(int *)(param_1[2] * 0x24 + param_1[0x74]) == 8) {

    piVar8 = param_1 + 0x80;

    if (*piVar8 + 1 < (int)(u32)*(u8 *)(*DAT_0800d7a0 + 0x3c0 + param_1[0x7f])) {

      *piVar8 = *piVar8 + 1;

    }

    else {

      *piVar8 = 0;

    }

  }

  if (*(int *)(param_1[2] * 0x24 + param_1[0x74]) == 9) {

    uVar5 = param_1[0x80];

    if ((int)uVar5 < 1) {

      uVar5 = (u32)*(u8 *)(*DAT_0800d814 + 0x3c0 + param_1[0x7f]);

    }

    param_1[0x80] = uVar5 - 1;

  }

  *(u8 *)(param_1 + 0x76) = 0;

  param_1[0x75] = *DAT_0800d818;

  param_1[0x7e] = 0;

  return;

}





/* =========================================================================
 * 0x0800dec4 -> BgMatrix_InterpolatePosition
 * ========================================================================= */


void BgMatrix_InterpolatePosition(int *param_1,int *param_2)



{

  int iVar1;

  int iVar2;

  int *piVar3;
  if (*(int *)(param_1[2] * 0x24 + param_1[0x74] + 8) != 0) {

    piVar3 = (int *)*param_1;

    iVar1 = *piVar3;

    iVar2 = *param_2;

    if (iVar1 < iVar2) {

      if (iVar1 + piVar3[0x20] < iVar2) {

        iVar2 = param_1[0x69];

        iVar1 = param_1[0x6a];

        piVar3[0x1a] = param_1[0x68];

        piVar3[0x1b] = iVar2;

        piVar3[0x1c] = iVar1;

      }

      else {

LAB_0800df2a:

        piVar3[0x20] = 0;

        piVar3[0x1a] = 0;

        piVar3[0x1b] = 0;

        piVar3[0x1c] = 0;

        *piVar3 = *param_2;

      }

    }

    else if (iVar2 < iVar1) {

      if (iVar1 - piVar3[0x20] <= iVar2) goto LAB_0800df2a;

      iVar2 = param_1[0x6a];

      iVar1 = param_1[0x69];

      piVar3[0x1a] = -param_1[0x68];

      piVar3[0x1b] = iVar1;

      piVar3[0x1c] = -iVar2;

    }

  }

  piVar3 = (int *)*param_1;

  if (*(int *)(param_1[2] * 0x24 + param_1[0x74] + 0xc) == 0) goto LAB_0800dff0;

  iVar1 = piVar3[1];

  iVar2 = param_2[1];

  if (iVar1 < iVar2) {

    if (iVar1 + piVar3[0x21] < iVar2) {

      iVar2 = param_1[0x6c];

      iVar1 = param_1[0x6d];

      piVar3[0x1d] = param_1[0x6b];

      piVar3[0x1e] = iVar2;

      piVar3[0x1f] = iVar1;

      goto LAB_0800dff0;

    }

  }

  else {

    if (iVar1 <= iVar2) goto LAB_0800dff0;

    if (iVar2 < iVar1 - piVar3[0x21]) {

      iVar2 = param_1[0x6d];

      iVar1 = param_1[0x6c];

      piVar3[0x1d] = -param_1[0x6b];

      piVar3[0x1e] = iVar1;

      piVar3[0x1f] = -iVar2;

      goto LAB_0800dff0;

    }

  }

  piVar3[0x21] = 0;

  piVar3[0x1d] = 0;

  piVar3[0x1e] = 0;

  piVar3[0x1f] = 0;

  piVar3[1] = param_2[1];

LAB_0800dff0:

  if (((*piVar3 == *param_2) || (*(int *)(param_1[2] * 0x24 + param_1[0x74] + 8) == 0)) &&

     ((piVar3[1] == param_2[1] || (*(int *)(param_1[2] * 0x24 + param_1[0x74] + 0xc) == 0)))) {

    *(u8 *)(param_1 + 0x76) = 1;

    iVar1 = *param_1;

    *(u32 *)(iVar1 + 0x80) = 0;

    *(u32 *)(iVar1 + 0x68) = 0;

    *(u32 *)(iVar1 + 0x6c) = 0;

    *(u32 *)(iVar1 + 0x70) = 0;

    *(u32 *)(iVar1 + 0x84) = 0;

    *(u32 *)(iVar1 + 0x74) = 0;

    *(u32 *)(iVar1 + 0x78) = 0;

    *(u32 *)(iVar1 + 0x7c) = 0;

  }

  return;

}





/* =========================================================================
 * 0x0800e06c -> BgMatrix_RaycastProbe
 * ========================================================================= */


u32 BgMatrix_RaycastProbe(u32 param_1,int param_2,int param_3,int param_4,int param_5)



{

  char cVar1;

  u32 uVar2;

  u32 uVar3;

  u32 uVar4;

  int iVar5;

  int iVar6;

  int iVar7;

  int iVar8;
  int local_2c;

  int local_28;

  

  uVar4 = param_4 - param_2;

  uVar3 = param_5 - param_3;

  local_2c = 1;

  if ((int)uVar4 < 0) {

    local_2c = -1;

  }

  iVar8 = (uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f);

  local_28 = 1;

  if ((int)uVar3 < 0) {

    local_28 = -1;

  }

  iVar6 = (uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f);

  if (iVar8 < iVar6) {

    if (iVar8 <= iVar6) {

      iVar5 = -iVar6;

      iVar7 = 0;

      if (0 < iVar6) {

        do {

          iVar5 = iVar8 * 2 + iVar5;

          cVar1 = Probe_GetTileAttributes(*DAT_0800e140,param_2,param_3);

          if (cVar1 != '\0') goto LAB_0800e144;

          if (0 < iVar5) {

            param_2 = param_2 + local_2c;

            iVar5 = iVar5 + iVar6 * -2;

          }

          param_3 = param_3 + local_28;

          iVar7 = iVar7 + 1;

        } while (iVar7 < iVar6);

      }

    }

  }

  else {

    iVar5 = -iVar8;

    iVar7 = 0;

    if (0 < iVar8) {

      do {

        iVar5 = iVar6 * 2 + iVar5;

        cVar1 = Probe_GetTileAttributes(*DAT_0800e0ec,param_2,param_3);

        if (cVar1 != '\0') goto LAB_0800e144;

        if (0 < iVar5) {

          param_3 = param_3 + local_28;

          iVar5 = iVar5 + iVar8 * -2;

        }

        param_2 = param_2 + local_2c;

        iVar7 = iVar7 + 1;

      } while (iVar7 < iVar8);

    }

  }

  cVar1 = Probe_GetTileAttributes(*DAT_0800e140,param_2,param_3);

  if (cVar1 == '\0') {

    uVar2 = 1;

  }

  else {

LAB_0800e144:

    uVar2 = 0;

  }

  return uVar2;

}





/* =========================================================================
 * 0x0800e224 -> BgMatrix_InterpolateToTarget
 * ========================================================================= */


void BgMatrix_InterpolateToTarget(struct bg_matrix_controller *ctrl)
{
    s32 targetPos[2];
    targetPos[0] = (**(s32 ***)DAT_0800e240)[0];
    targetPos[1] = (**(s32 ***)DAT_0800e240)[1];
    BgMatrix_InterpolatePosition(ctrl, targetPos);
}





/* =========================================================================
 * 0x0800e248 -> BgMatrix_ApplyRotationTrig
 * ========================================================================= */


void BgMatrix_ApplyRotationTrig(int *param_1)



{

  int *piVar1;

  int iVar2;

  int iVar3;
  piVar1 = (int *)*param_1;

  iVar2 = *piVar1;

  iVar3 = piVar1[1];

  if (param_1[0x66] != 0) {

    iVar2 = param_1[0x71] +

            (param_1[0x66] >> 8) *

            (int)*(short *)((*(int *)DAT_0800e2b8 + 0x40U & 0xff) * 2 + DAT_0800e2b4);

  }

  if (param_1[0x67] != 0) {

    iVar3 = param_1[0x72] +

            (param_1[0x67] >> 8) * (int)*(short *)((u32)*DAT_0800e2b8 * 2 + DAT_0800e2b4);

  }

  *piVar1 = iVar2;

  piVar1[1] = iVar3;

  return;

}





/* =========================================================================
 * 0x0800e2c0 -> BgMatrix_CheckTerrainCondition
 * ========================================================================= */


u32 BgMatrix_CheckTerrainCondition(int param_1)



{

  int iVar1;

  u32 uVar2;
  if ((*(char *)(param_1 + 0x1d8) == '\0') ||

     (1 < *(int *)(*(int *)(param_1 + 8) * 0x24 + *(int *)(param_1 + 0x1d0)) - 8U)) {

    uVar2 = 0;

  }

  else {

    iVar1 = FUN_0801b528(*DAT_0800e310,*(u32 *)(param_1 + 0x1fc),

                         *(u32 *)(param_1 + 0x200));

    uVar2 = (u32)(*(char *)(iVar1 + 8) == '\x02');

  }

  return uVar2;

}





/* =========================================================================
 * 0x0800e404 -> BgMatrix_CheckYThreshold
 * ========================================================================= */


u32 BgMatrix_CheckYThreshold(int *param_1)



{

  int iVar1;

  u32 uVar2;
  iVar1 = *param_1;

  if (*(int *)(iVar1 + 0x7c) < 1) {

    uVar2 = 0;

    if (param_1[0x72] - param_1[0x67] <= *(int *)(iVar1 + 4)) goto LAB_0800e448;

  }

  else {

    uVar2 = 0;

    if (*(int *)(iVar1 + 4) <= param_1[0x72] + param_1[0x67]) goto LAB_0800e448;

  }

  uVar2 = 1;

LAB_0800e448:

  return uVar2;

}





/* =========================================================================
 * 0x0800e564 -> BgMatrix_PushState
 * ========================================================================= */


void BgMatrix_PushState(int param_1)



{

  int iVar1;

  int *piVar2;
  piVar2 = (int *)(param_1 + 400);

  iVar1 = *piVar2 * 0xc;

  *(int *)(param_1 + 0x10 + iVar1) = *(int *)(param_1 + 0x1d0);

  *(u32 *)(param_1 + 0x14 + iVar1) = *(u32 *)(param_1 + 0x1cc);

  *(u32 *)(param_1 + 0x18 + iVar1) =

       *(u32 *)(*(int *)(param_1 + 8) * 0x24 + *(int *)(param_1 + 0x1d0) + 0x1c);

  *piVar2 = *piVar2 + 1;

  return;

}





/* =========================================================================
 * 0x0800e5bc -> BgMatrix_ResetState
 * ========================================================================= */


void BgMatrix_ResetState(u32 *param_1)



{
  *param_1 = 0;

  param_1[0x65] = 0;

  param_1[0x71] = 0;

  param_1[0x72] = 0;

  param_1[0x70] = 0x2000;

  param_1[0x6f] = 0;

  param_1[0x6e] = 0;

  param_1[100] = 0;

  param_1[0x7c] = 0;

  param_1[0x7d] = 0;

  param_1[0x7f] = 0;

  param_1[0x80] = 0;

  return;

}





/* =========================================================================
 * 0x0800e62c -> BgMatrix_Construct
 * ========================================================================= */


void *BgMatrix_Construct(int param_1)



{
  BgMatrix_Init();

  *(u32 *)(param_1 + 0xc) = DAT_0800e648;

  BgMatrix_ResetState(param_1);

  return (void *)param_1;

}






