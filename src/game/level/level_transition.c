/*
 * src/game/level/level_transition.c
 *
 * Controlador de Secuencias de Transición de Nivel, Audio y Sincronización
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado de Ghidra.
 * Rango ROM: 0x080444a0 - 0x08047000.
 */

#include "core.h"
#include "game/level/bonus_round.h"
#include "game/level/level_state.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern void CpuSet(const void *src, void *dst, u32 control);
extern void FrameLimiter_WaitForVBlank(void);
extern s32  __divsi3(s32 a, s32 b);
extern void FUN_0805afa8(void *p1, void *p2, u32 p3);
extern u32  FUN_08047a38(u32 p1, u32 p2);
extern u32  FUN_08047b0c(u32 p1, u32 p2);
extern void FUN_08047378(void *p1);
extern void FUN_080473d0(void *p1);
extern void FUN_0804796c(void *p1);
extern u32  FUN_080470a8(u32 p1);

/* Literales y punteros de datos de baserom.gba */
extern u32 DAT_080444d0[];
extern u32 DAT_08044588[];
extern u32 DAT_0804458c[];
extern u32 DAT_08044590[];
extern u32 DAT_080445b4[];
extern u32 DAT_080445e0[];
extern u32 DAT_080445e4[];
extern u32 DAT_08044704[];
extern u32 DAT_08044728[];
extern u32 DAT_08044758[];
extern u32 DAT_0804475c[];
extern u32 DAT_08044874[];
extern u32 DAT_080449e4[];
extern u32 DAT_080449e8[];
extern u32 DAT_080449ec[];
extern u32 DAT_08044c2c[];
extern u32 DAT_08044c30[];
extern u32 DAT_08044cb8[];
extern u32 DAT_08044d08[];
extern u32 DAT_08044d0c[];
extern u32 DAT_08044d10[];
extern u32 DAT_08044d14[];
extern u32 DAT_08044d18[];
extern u32 DAT_08044d1c[];
extern u32 DAT_08044d58[];
extern u32 DAT_08044d5c[];
extern u32 DAT_08044d60[];
extern u32 DAT_08044d64[];
extern u32 DAT_08044d68[];
extern u32 DAT_08044da4[];
extern u32 DAT_08044da8[];
extern u32 DAT_08044dac[];
extern u32 DAT_08044db0[];
extern u32 DAT_08044db4[];
extern u32 DAT_08044f7c[];
extern u32 DAT_08044f80[];
extern u32 DAT_08044f84[];
extern u32 DAT_08044ff8[];
extern u32 DAT_08044ffc[];
extern u32 DAT_08045000[];
extern u32 DAT_08045004[];
extern u32 DAT_08045008[];
extern u32 DAT_0804500c[];
extern u32 DAT_08045010[];
extern u32 DAT_08045014[];
extern u32 DAT_0804506c[];
extern u32 DAT_08045070[];
extern u32 DAT_08045074[];
extern u32 DAT_08045078[];
extern u32 DAT_0804507c[];
extern u32 DAT_08045080[];
extern u32 DAT_0804511c[];
extern u32 DAT_0804516c[];
extern u32 DAT_08045170[];
extern u32 DAT_08045174[];
extern u32 DAT_08045314[];
extern u32 DAT_08045318[];
extern u32 DAT_0804531c[];
extern u32 DAT_08045320[];
extern u32 DAT_08045480[];
extern u32 DAT_08045484[];
extern u32 DAT_08045488[];
extern u32 DAT_0804548c[];
extern u32 DAT_08045490[];
extern u32 DAT_080455c0[];
extern u32 DAT_080455c4[];
extern u32 DAT_080455c8[];
extern u32 DAT_080455cc[];
extern u32 DAT_080457dc[];
extern u32 DAT_080457e0[];
extern u32 DAT_080457e4[];
extern u32 DAT_080458f8[];
extern u32 DAT_080458fc[];
extern u32 DAT_08045900[];
extern u32 DAT_08045904[];
extern u32 DAT_08045908[];
extern u32 DAT_0804590c[];
extern u32 DAT_08045910[];
extern u32 DAT_080459dc[];
extern u32 DAT_080459e0[];
extern u32 DAT_080459e4[];
extern u32 DAT_080459e8[];
extern u32 DAT_080459ec[];
extern u32 DAT_080459f0[];
extern u32 DAT_080459f4[];
extern u32 DAT_08045a14[];
extern u32 DAT_08045d88[];
extern u32 DAT_08045e14[];
extern u32 DAT_08045f34[];
extern u32 DAT_08045f80[];
extern u32 DAT_08046350[];
extern u32 DAT_08046354[];
extern u32 DAT_08046358[];
extern u32 DAT_0804635c[];
extern u32 DAT_08046360[];
extern u32 DAT_08046364[];
extern u32 DAT_08046368[];
extern u32 DAT_0804636c[];
extern u32 DAT_08046370[];
extern u32 DAT_08046374[];
extern u32 DAT_08046378[];
extern u32 DAT_0804637c[];
extern u32 DAT_08046380[];
extern u32 DAT_08046388[];
extern u32 DAT_0804638c[];
extern u32 DAT_08046390[];
extern u32 DAT_08046394[];
extern u32 DAT_08046460[];
extern u32 DAT_08046464[];
extern u32 DAT_08046468[];
extern u32 DAT_080464ac[];
extern u32 DAT_080464b0[];
extern u32 DAT_080464b4[];
extern u32 DAT_080464b8[];
extern u32 DAT_080464bc[];
extern u32 DAT_080464f0[];
extern u32 DAT_080464f4[];
extern u32 DAT_080464f8[];
extern u32 DAT_080464fc[];
extern u32 DAT_08046520[];
extern u32 DAT_08046524[];
extern u32 DAT_08046630[];
extern u32 DAT_08046658[];
extern u32 DAT_080466bc[];
extern u32 DAT_080466c0[];
extern u32 DAT_080466c4[];
extern u32 DAT_080466c8[];
extern u32 DAT_080466cc[];
extern u32 DAT_080466d0[];
extern u32 DAT_08046700[];
extern u32 DAT_08046704[];
extern u32 DAT_0804695c[];
extern u32 DAT_080469b8[];
extern u32 DAT_08046a20[];
extern u32 DAT_08046a24[];
extern u32 DAT_08046a28[];
extern u32 DAT_08046a2c[];
extern u32 DAT_08046bc8[];
extern u32 DAT_08046c48[];
extern u32 DAT_08046c4c[];
extern u32 DAT_08046d24[];
extern u32 DAT_08046dd8[];
extern u32 DAT_08046f20[];
extern u32 DAT_08046fe4[];
extern u32 puRam08045214[];
extern u32 uRam08045210[];
extern u32 uRam08045218[];
extern u32 uRam0804521c[];

/* =========================================================================
 * Direccion ROM: 0x080444a0 -> LevelTransition_SetupTrack
 * ========================================================================= */

u64 LevelTransition_SetupTrack(u32 param_1,u32 param_2,u32 param_3,u32 param_4)

{
  int iVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  u32 uVar10;
  u32 local_3c;
  
  if (param_4 == 0) {
    if (param_3 <= param_2) {
      if (param_3 == 0) {
        param_3 = LevelTransition_CalcVolume(1,0);
      }
      if (DAT_080445b4 < param_3) {
        iVar4 = 0x18;
        if (param_3 <= DAT_080445e0) {
          iVar4 = 0x10;
        }
      }
      else {
        iVar4 = 0;
        if (0xff < param_3) {
          iVar4 = 8;
        }
      }
      uVar5 = 0x20 - ((u32)*(u8 *)((param_3 >> iVar4) + DAT_080445e4) + iVar4);
      if (uVar5 == 0) {
        iVar4 = param_2 - param_3;
        local_3c = 1;
      }
      else {
        param_3 = param_3 << (uVar5 & 0xff);
        uVar9 = param_2 >> (0x20 - uVar5 & 0xff);
        uVar3 = param_2 << (uVar5 & 0xff) | param_1 >> (0x20 - uVar5 & 0xff);
        param_1 = param_1 << (uVar5 & 0xff);
        uVar5 = param_3 >> 0x10;
        uVar8 = DAT_08044704 & param_3;
        iVar4 = FUN_08047b0c(uVar9,uVar5);
        iVar2 = LevelTransition_CalcVolume(uVar9,uVar5);
        uVar9 = uVar8 * iVar2;
        uVar6 = iVar4 << 0x10 | uVar3 >> 0x10;
        iVar4 = iVar2;
        if (uVar6 < uVar9) {
          iVar4 = iVar2 + -1;
          uVar6 = uVar6 + param_3;
          if ((param_3 <= uVar6) && (uVar6 < uVar9)) {
            iVar4 = iVar2 + -2;
            uVar6 = uVar6 + param_3;
          }
        }
        iVar2 = FUN_08047b0c(uVar6 - uVar9,uVar5);
        uVar5 = LevelTransition_CalcVolume(uVar6 - uVar9,uVar5);
        uVar8 = uVar8 * uVar5;
        uVar9 = iVar2 << 0x10 | uVar3 & DAT_08044704;
        local_3c = uVar5;
        if (uVar9 < uVar8) {
          local_3c = uVar5 - 1;
          uVar9 = uVar9 + param_3;
          if ((param_3 <= uVar9) && (uVar9 < uVar8)) {
            local_3c = uVar5 - 2;
            uVar9 = uVar9 + param_3;
          }
        }
        local_3c = iVar4 << 0x10 | local_3c;
        iVar4 = uVar9 - uVar8;
      }
      uVar8 = param_3 >> 0x10;
      uVar5 = DAT_08044704 & param_3;
      iVar2 = FUN_08047b0c(iVar4,uVar8);
      iVar1 = LevelTransition_CalcVolume(iVar4,uVar8);
      uVar9 = uVar5 * iVar1;
      uVar3 = iVar2 << 0x10 | param_1 >> 0x10;
      iVar4 = iVar1;
      if (uVar3 < uVar9) {
        iVar4 = iVar1 + -1;
        uVar3 = uVar3 + param_3;
        if ((param_3 <= uVar3) && (uVar3 < uVar9)) {
          iVar4 = iVar1 + -2;
          uVar3 = uVar3 + param_3;
        }
      }
      iVar2 = FUN_08047b0c(uVar3 - uVar9,uVar8);
      uVar8 = LevelTransition_CalcVolume(uVar3 - uVar9,uVar8);
      uVar5 = uVar5 * uVar8;
      uVar3 = iVar2 << 0x10 | param_1 & DAT_08044704;
      uVar9 = uVar8;
      if (uVar3 < uVar5) {
        uVar9 = uVar8 - 1;
        uVar3 = uVar3 + param_3;
        if ((param_3 <= uVar3) && (uVar3 < uVar5)) {
          uVar9 = uVar8 - 2;
        }
      }
      uVar9 = iVar4 << 0x10 | uVar9;
      goto LAB_0804485e;
    }
    if (DAT_080444d0 < param_3) {
      iVar4 = 0x18;
      if (param_3 <= DAT_08044588) {
        iVar4 = 0x10;
      }
    }
    else {
      iVar4 = 0;
      if (0xff < param_3) {
        iVar4 = 8;
      }
    }
    uVar5 = 0x20 - ((u32)*(u8 *)((param_3 >> iVar4) + DAT_0804458c) + iVar4);
    if (uVar5 != 0) {
      param_3 = param_3 << (uVar5 & 0xff);
      param_2 = param_2 << (uVar5 & 0xff) | param_1 >> (0x20 - uVar5 & 0xff);
      param_1 = param_1 << (uVar5 & 0xff);
    }
    uVar8 = param_3 >> 0x10;
    uVar5 = DAT_08044590 & param_3;
    iVar4 = FUN_08047b0c(param_2,uVar8);
    iVar2 = LevelTransition_CalcVolume(param_2,uVar8);
    uVar9 = uVar5 * iVar2;
    uVar3 = iVar4 << 0x10 | param_1 >> 0x10;
    iVar4 = iVar2;
    if (uVar3 < uVar9) {
      iVar4 = iVar2 + -1;
      uVar3 = uVar3 + param_3;
      if ((param_3 <= uVar3) && (uVar3 < uVar9)) {
        iVar4 = iVar2 + -2;
        uVar3 = uVar3 + param_3;
      }
    }
    iVar2 = FUN_08047b0c(uVar3 - uVar9,uVar8);
    uVar8 = LevelTransition_CalcVolume(uVar3 - uVar9,uVar8);
    uVar5 = uVar5 * uVar8;
    uVar3 = iVar2 << 0x10 | param_1 & DAT_08044590;
    uVar9 = uVar8;
    if (uVar3 < uVar5) {
      uVar9 = uVar8 - 1;
      uVar3 = uVar3 + param_3;
      if ((param_3 <= uVar3) && (uVar3 < uVar5)) {
        uVar9 = uVar8 - 2;
      }
    }
    uVar9 = iVar4 << 0x10 | uVar9;
  }
  else {
    if (param_4 <= param_2) {
      if (DAT_08044728 < param_4) {
        iVar4 = 0x18;
        if (param_4 <= DAT_08044758) {
          iVar4 = 0x10;
        }
      }
      else {
        iVar4 = 0;
        if (0xff < param_4) {
          iVar4 = 8;
        }
      }
      uVar5 = 0x20 - ((u32)*(u8 *)((param_4 >> iVar4) + DAT_0804475c) + iVar4);
      if (uVar5 == 0) {
        if ((param_4 < param_2) || (param_3 <= param_1)) {
          uVar9 = 1;
        }
        else {
          uVar9 = 0;
        }
      }
      else {
        uVar9 = 0x20 - uVar5;
        uVar10 = param_4 << (uVar5 & 0xff) | param_3 >> (uVar9 & 0xff);
        param_3 = param_3 << (uVar5 & 0xff);
        uVar8 = param_2 >> (uVar9 & 0xff);
        uVar6 = param_2 << (uVar5 & 0xff) | param_1 >> (uVar9 & 0xff);
        uVar9 = uVar10 >> 0x10;
        uVar3 = DAT_08044874 & uVar10;
        iVar4 = FUN_08047b0c(uVar8,uVar9);
        iVar2 = LevelTransition_CalcVolume(uVar8,uVar9);
        uVar8 = uVar3 * iVar2;
        uVar7 = iVar4 << 0x10 | uVar6 >> 0x10;
        iVar4 = iVar2;
        if (uVar7 < uVar8) {
          iVar4 = iVar2 + -1;
          uVar7 = uVar7 + uVar10;
          if ((uVar10 <= uVar7) && (uVar7 < uVar8)) {
            iVar4 = iVar2 + -2;
            uVar7 = uVar7 + uVar10;
          }
        }
        iVar2 = FUN_08047b0c(uVar7 - uVar8,uVar9);
        uVar8 = LevelTransition_CalcVolume(uVar7 - uVar8,uVar9);
        uVar3 = uVar3 * uVar8;
        uVar6 = iVar2 << 0x10 | uVar6 & DAT_08044874;
        uVar9 = uVar8;
        if (uVar6 < uVar3) {
          uVar9 = uVar8 - 1;
          uVar6 = uVar6 + uVar10;
          if ((uVar10 <= uVar6) && (uVar6 < uVar3)) {
            uVar9 = uVar8 - 2;
            uVar6 = uVar6 + uVar10;
          }
        }
        uVar9 = iVar4 << 0x10 | uVar9;
        uVar8 = param_3 & DAT_08044874;
        param_3 = param_3 >> 0x10;
        uVar10 = uVar8 * (uVar9 & DAT_08044874);
        uVar8 = uVar8 * (uVar9 >> 0x10);
        iVar4 = param_3 * (uVar9 >> 0x10);
        uVar7 = param_3 * (uVar9 & DAT_08044874) + (uVar10 >> 0x10) + uVar8;
        if (uVar7 < uVar8) {
          iVar4 = iVar4 + 0x10000;
        }
        uVar8 = iVar4 + (uVar7 >> 0x10);
        if ((uVar6 - uVar3 < uVar8) ||
           ((uVar8 == uVar6 - uVar3 &&
            (param_1 << (uVar5 & 0xff) < (uVar7 & DAT_08044874) * 0x10000 + (uVar10 & DAT_08044874))
            ))) {
          uVar9 = uVar9 - 1;
        }
      }
      local_3c = 0;
      goto LAB_0804485e;
    }
    uVar9 = 0;
  }
  local_3c = 0;
LAB_0804485e:
  return (((u64)(local_3c) << 32) | (u32)(uVar9));
}



/* =========================================================================
 * Direccion ROM: 0x08044878 -> LevelTransition_CalcVolume
 * ========================================================================= */

u32 LevelTransition_CalcVolume(u32 param_1,u32 param_2)

{
  u32 uVar1;
  u32 uVar2;
  
  if (param_2 == 0) {
    FUN_08047a38();
    return 0;
  }
  uVar2 = 1;
  uVar1 = 0;
  if (param_2 <= param_1) {
    for (; (param_2 < 0x10000000 && (param_2 < param_1)); param_2 = param_2 << 4) {
      uVar2 = uVar2 << 4;
    }
    for (; (param_2 < 0x80000000 && (param_2 < param_1)); param_2 = param_2 << 1) {
      uVar2 = uVar2 << 1;
    }
    while( true ) {
      if (param_2 <= param_1) {
        param_1 = param_1 - param_2;
        uVar1 = uVar1 | uVar2;
      }
      if (param_2 >> 1 <= param_1) {
        param_1 = param_1 - (param_2 >> 1);
        uVar1 = uVar1 | uVar2 >> 1;
      }
      if (param_2 >> 2 <= param_1) {
        param_1 = param_1 - (param_2 >> 2);
        uVar1 = uVar1 | uVar2 >> 2;
      }
      if (param_2 >> 3 <= param_1) {
        param_1 = param_1 - (param_2 >> 3);
        uVar1 = uVar1 | uVar2 >> 3;
      }
      if ((param_1 == 0) || (uVar2 = uVar2 >> 4, uVar2 == 0)) break;
      param_2 = param_2 >> 4;
    }
  }
  return uVar1;
}



/* =========================================================================
 * Direccion ROM: 0x08044960 -> LevelTransition_ClearBuffer
 * ========================================================================= */

u64 LevelTransition_ClearBuffer(int param_1,int param_2)

{
  u32 uVar1;
  int *piVar2;
  u32 uVar3;
  int *piVar4;
  u32 *puVar5;
  int iVar6;
  u32 uVar7;
  
  piVar4 = DAT_080449e4;
  uVar7 = param_2 - param_1;
  iVar6 = *DAT_080449e4;
  puVar5 = (u32 *)(iVar6 + 0x80);
  uVar3 = *puVar5;
  if ((uVar3 & 3) != 0) {
    uVar1 = uVar3 + 4 & 0xfffffffc;
    *puVar5 = uVar1;
    piVar2 = (int *)(iVar6 + 0x84);
    *piVar2 = *piVar2 - (uVar1 - uVar3);
  }
  if ((*(char *)(*(int *)(*piVar4 + 4) + 0x38) != '\0') && (*(u32 *)(*piVar4 + 0x84) < uVar7)) {
    LevelTransition_HandleInterrupt(DAT_080449e8,DAT_080449ec);
  }
  iVar6 = *DAT_080449e4;
  piVar4 = (int *)(iVar6 + 0x84);
  *piVar4 = *piVar4 - uVar7;
  piVar4 = (int *)(iVar6 + 0x80);
  iVar6 = *piVar4;
  *piVar4 = iVar6 + uVar7;
  if ((int)uVar7 < 0) {
    uVar7 = uVar7 + 3;
  }
  CpuSet(param_1,iVar6,(uVar7 & 0x7fffff) >> 2 | 0x4000000);
  return (iVar6);
}



/* =========================================================================
 * Direccion ROM: 0x08044c14 -> LevelTransition_InitChannels
 * ========================================================================= */

u32 LevelTransition_InitChannels(u8 *param_1)

{
  int iVar1;
  u32 uVar2;
  u8 *puVar3;
  u32 uVar4;
  u32 uVar5;
  u32 local_1c;
  
  if (param_1 == (u8 *)0x0) {
    LevelTransition_HandleInterrupt(DAT_08044c2c,DAT_08044c30);
  }
  else {
    uVar5 = 0x3c;
    for (puVar3 = param_1; ((u32)puVar3 & 3) != 0; puVar3 = puVar3 + 1) {
      *puVar3 = 0;
      uVar5 = uVar5 - 1;
    }
    local_1c = 0;
    uVar4 = uVar5 & 0xffffffe0;
    uVar2 = uVar4;
    if ((int)uVar4 < 0) {
      uVar2 = uVar4 + 3;
    }
    FUN_0805afa8(&local_1c,puVar3,(uVar2 & 0x7fffff) >> 2 | 0x1000000);
    puVar3 = puVar3 + uVar4;
    iVar1 = uVar5 - uVar4;
    if (0 < iVar1) {
      do {
        *puVar3 = 0;
        puVar3 = puVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    *(short *)(param_1 + 8) = (short)DAT_08044cb8;
    *(u16 *)(param_1 + 10) = 0xffff;
    *(u16 *)(param_1 + 0xc) = 0;
    *(u16 *)(param_1 + 0x10) = 0xffff;
    *(u16 *)(param_1 + 0x12) = 0xffff;
    param_1[0x38] = 1;
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08044cbc -> LevelTransition_StopAll
 * ========================================================================= */

u32 LevelTransition_StopAll(void)

{
  u16 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  u16 uVar6;
  
  piVar2 = DAT_08044d08;
  iVar4 = *DAT_08044d08;
  uVar1 = *(u16 *)(*(int *)(*(int *)(iVar4 + 0x18 + *(int *)(iVar4 + 0x20) * 4) + 0x24) + 8);
  if (uVar1 < 0x201) {
    if (uVar1 < 0x101) {
      *(u8 *)(iVar4 + 0x58) = 0;
      iVar5 = DAT_08044da4 - DAT_08044da8;
      iVar3 = *(int *)(*piVar2 + 0x60);
      iVar4 = DAT_08044da4 - DAT_08044dac;
      uVar6 = (u16)DAT_08044db0;
      *(u16 *)(iVar3 - iVar4) = uVar6;
      *(u16 *)(iVar3 - iVar5) = uVar6;
      iVar5 = *(int *)(*piVar2 + 0x60) - iVar5;
      iVar4 = *(int *)(*piVar2 + 0x60) - iVar4;
      uVar6 = (u16)DAT_08044db4;
    }
    else {
      *(u8 *)(iVar4 + 0x58) = 1;
      iVar5 = DAT_08044d58 - DAT_08044d5c;
      iVar3 = *(int *)(*piVar2 + 0x60);
      iVar4 = DAT_08044d58 - DAT_08044d60;
      uVar6 = (u16)DAT_08044d64;
      *(u16 *)(iVar3 - iVar4) = uVar6;
      *(u16 *)(iVar3 - iVar5) = uVar6;
      iVar5 = *(int *)(*piVar2 + 0x60) - iVar5;
      iVar4 = *(int *)(*piVar2 + 0x60) - iVar4;
      uVar6 = (u16)DAT_08044d68;
    }
  }
  else {
    *(u8 *)(iVar4 + 0x58) = 2;
    iVar5 = DAT_08044d0c - DAT_08044d10;
    iVar3 = *(int *)(*piVar2 + 0x60);
    iVar4 = DAT_08044d0c - DAT_08044d14;
    uVar6 = (u16)DAT_08044d18;
    *(u16 *)(iVar3 - iVar4) = uVar6;
    *(u16 *)(iVar3 - iVar5) = uVar6;
    iVar5 = *(int *)(*piVar2 + 0x60) - iVar5;
    iVar4 = *(int *)(*piVar2 + 0x60) - iVar4;
    uVar6 = (u16)DAT_08044d1c;
  }
  *(u16 *)(iVar4 + 4) = uVar6;
  *(u16 *)(iVar5 + 4) = uVar6;return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08044db8 -> LevelTransition_PlaySfxInternal
 * ========================================================================= */

u32 LevelTransition_PlaySfxInternal(u8 *param_1)

{
  int *piVar1;
  u32 uVar2;
  u32 uVar3;
  int iVar4;
  int *piVar5;
  u32 uVar6;
  int iVar7;
  u32 *puVar8;
  u8 *pbVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  u32 uVar13;
  u8 *pbVar14;
  
  piVar1 = DAT_08044f7c;
  uVar2 = (u32)*param_1;
  iVar10 = *DAT_08044f7c;
  puVar8 = (u32 *)(iVar10 + 0x80);
  uVar6 = *puVar8;
  if ((uVar6 & 3) != 0) {
    uVar3 = uVar6 + 4 & 0xfffffffc;
    *puVar8 = uVar3;
    piVar5 = (int *)(iVar10 + 0x84);
    *piVar5 = *piVar5 - (uVar3 - uVar6);
  }
  if ((*(char *)(*(int *)(*piVar1 + 4) + 0x38) != '\0') && (*(u32 *)(*piVar1 + 0x84) < 0x4c)) {
    LevelTransition_HandleInterrupt(DAT_08044f80,DAT_08044f84);
  }
  piVar1 = DAT_08044f7c;
  iVar7 = *DAT_08044f7c;
  piVar5 = (int *)(iVar7 + 0x84);
  iVar10 = *piVar5;
  *piVar5 = iVar10 + -0x4c;
  puVar8 = (u32 *)(iVar7 + 0x80);
  uVar6 = *puVar8;
  uVar3 = uVar6 + 0x4c;
  *puVar8 = uVar3;
  *(u32 *)(iVar7 + 0x18 + *(int *)(iVar7 + 0x20) * 4) = uVar6;
  uVar13 = uVar2 * 0x48;
  if ((uVar3 & 3) != 0) {
    uVar6 = uVar6 + 0x50 & 0xfffffffc;
    *puVar8 = uVar6;
    *piVar5 = (iVar10 + -0x4c) - (uVar6 - uVar3);
  }
  if ((*(char *)(*(int *)(*piVar1 + 4) + 0x38) != '\0') &&
     (uVar6 = *(u32 *)(*piVar1 + 0x84), uVar6 <= uVar13 && uVar13 - uVar6 != 0)) {
    LevelTransition_HandleInterrupt(DAT_08044f80,DAT_08044f84);
  }
  piVar1 = DAT_08044f7c;
  iVar10 = *DAT_08044f7c;
  *(int *)(iVar10 + 0x84) = *(int *)(iVar10 + 0x84) + uVar2 * -0x48;
  iVar7 = *(int *)(iVar10 + 0x80);
  *(int *)(iVar10 + 0x80) = iVar7 + uVar13;
  iVar10 = *(int *)(iVar10 + 0x18 + *(int *)(iVar10 + 0x20) * 4);
  *(int *)(iVar10 + 0x20) = iVar7;
  *(u8 **)(iVar10 + 0x24) = param_1;
  iVar10 = 0;
  if (uVar2 != 0) {
    iVar7 = 0;
    do {
      *(char *)(iVar7 + *(int *)(*(int *)(*piVar1 + 0x18 + *(int *)(*piVar1 + 0x20) * 4) + 0x20) +
               0xd) = (char)iVar10;
      iVar7 = iVar7 + 0x48;
      iVar10 = iVar10 + 1;
    } while (iVar10 < (int)uVar2);
  }
  iVar10 = *piVar1;
  if (*(char *)(iVar10 + 0x5c) != '\0') {
    iVar7 = 0;
    *(u32 *)(*(int *)(iVar10 + 0x18 + *(int *)(iVar10 + 0x20) * 4) + 0x28) =
         *(u32 *)(param_1 + 0xa0);
    iVar10 = 0;
    pbVar9 = param_1 + 0xb0;
    pbVar14 = param_1 + 0xa4;
    do {
      iVar12 = *piVar1;
      iVar11 = *(int *)(iVar12 + 0x18 + *(int *)(iVar12 + 0x20) * 4);
      iVar4 = LevelTransition_CalcVolume((u32)*(u16 *)(*(int *)(iVar12 + 0x24) + 2) * *(int *)pbVar14,1000);
      *(int *)(iVar11 + 0x2c + iVar10 * 4) = iVar4 << 1;
      *(u32 *)(*(int *)(iVar12 + 0x18 + *(int *)(iVar12 + 0x20) * 4) + 0x38 + iVar10 * 4) =
           *(u32 *)pbVar9;
      iVar4 = *(int *)pbVar9;
      pbVar9 = pbVar9 + 4;
      iVar7 = iVar7 + iVar4;
      iVar10 = iVar10 + 1;
      pbVar14 = pbVar14 + 4;
    } while (iVar10 < 3);
    *(int *)(*(int *)(*piVar1 + 0x18 + *(int *)(*piVar1 + 0x20) * 4) + 0x44) = iVar7;
  }
  LevelTransition_StopAll();return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08044f88 -> LevelTransition_Reset
 * ========================================================================= */

u32 LevelTransition_Reset(void)

{
  u16 uVar1;
  int *piVar2;
  u16 *puVar3;
  u16 *puVar4;
  u32 *puVar5;
  u8 *puVar6;
  int iVar7;
  
  puVar4 = DAT_0804506c;
  puVar3 = DAT_08044ffc;
  piVar2 = DAT_08044ff8;
  if (*(int *)(*DAT_08044ff8 + 0x28) == 0) {
    *DAT_0804506c = (short)DAT_08045070;
    *puVar4 = 0x640;
    *(u32 *)(puVar4 + -1) = 4;
    *DAT_08045074 = 0;
    puVar4[-0x22] = (short)DAT_08045078;
    puVar3 = DAT_0804507c;
    iVar7 = 7;
    do {
      *puVar3 = 0;
      iVar7 = iVar7 + -1;
    } while (-1 < iVar7);
  }
  else {
    uVar1 = (u16)DAT_08045000;
    *DAT_08044ffc = uVar1;
    *puVar3 = 0x640;
    puVar3[6] = uVar1;
    puVar3[6] = 0x640;
    *(u32 *)(puVar3 + -1) = 4;
    *(u32 *)(puVar3 + 5) = 4;
    puVar3 = DAT_08045004;
    *DAT_08045004 = 0;
    puVar3[-1] = (short)DAT_08045008;
    puVar4 = DAT_08045010;
    puVar3 = DAT_0804500c;
    iVar7 = 7;
    do {
      *puVar3 = 0;
      *puVar4 = 0;
      puVar5 = DAT_08045014;
      iVar7 = iVar7 + -1;
    } while (-1 < iVar7);
    *DAT_08045014 = DAT_08045010;
    puVar5[-1] = *(u32 *)(*piVar2 + 0x34);
  }
  puVar6 = DAT_08045080;
  *DAT_08045080 = 0x42;
  *(u16 **)(puVar6 + 0x37) = DAT_0804507c;
  *(u32 *)(puVar6 + 0x33) = *(u32 *)(*piVar2 + 0x30);return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08045084 -> LevelTransition_Tick
 * ========================================================================= */

u32 LevelTransition_Tick(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  u32 *puVar4;
  u8 *pbVar5;
  int iVar6;
  
  piVar1 = DAT_0804511c;
  LevelTransition_SetTrackLoop(*(u32 *)(*DAT_0804511c + 0x18 + *(int *)(*DAT_0804511c + 0x20) * 4));
  iVar2 = *piVar1;
  *(u32 *)(iVar2 + 0x2c) = *(u32 *)(iVar2 + 0x24);
  iVar6 = 0;
  if (**(char **)(*(int *)(iVar2 + 0x18 + *(int *)(iVar2 + 0x20) * 4) + 0x24) != '\0') {
    iVar2 = 0;
    do {
      LevelTransition_StepSequence(*(int *)(*(int *)(*piVar1 + 0x18 + *(int *)(*piVar1 + 0x20) * 4) + 0x20) + iVar2)
      ;
      iVar3 = *(int *)(*piVar1 + 0x18 + *(int *)(*piVar1 + 0x20) * 4);
      pbVar5 = *(u8 **)(iVar3 + 0x24);
      *(u32 *)(iVar2 + *(int *)(iVar3 + 0x20) + 0x34) =
           *(u32 *)(pbVar5 + iVar6 * 4 + 0x20);
      iVar2 = iVar2 + 0x48;
      iVar6 = iVar6 + 1;
    } while (iVar6 < (int)(u32)*pbVar5);
  }
  piVar1 = DAT_0804511c;
  LevelTransition_StopTrack(*(u32 *)(*DAT_0804511c + 0x18 + *(int *)(*DAT_0804511c + 0x20) * 4));
  puVar4 = *(u32 **)(*piVar1 + 0x18 + *(int *)(*piVar1 + 0x20) * 4);
  *puVar4 = puVar4[9];return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08045120 -> LevelTransition_InitDriver
 * ========================================================================= */

void LevelTransition_InitDriver(int *param_1)

{
  u16 *puVar1;
  short sVar2;
  u16 uVar3;
  u16 uVar4;
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  u32 uVar8;
  int *piVar9;
  u16 *puVar10;
  char *pcVar11;
  int *piVar12;
  u8 *puVar13;
  int iVar14;
  u32 *puVar15;
  u32 *puVar16;
  int iVar17;
  u32 uVar18;
  u32 unaff_r8;
  code *UNRECOVERED_JUMPTABLE;
  int iVar19;
  u32 local_24;
  
  piVar12 = DAT_0804516c;
  *DAT_0804516c = *param_1;
  iVar19 = DAT_08045170;
  if (param_1[0xc] == 0) {
    param_1[0xc] = DAT_08045170;
  }
  iVar17 = param_1[0xb];
  if (iVar17 == 0) {
    *(u16 *)(param_1 + 4) = 0;
  }
  uVar8 = DAT_08045174;
  iVar14 = param_1[0xc];
  if (*(u16 *)(param_1 + 2) == DAT_08045174) {
    *(u16 *)(param_1 + 2) = *(u16 *)(iVar14 + 0x18);
  }
  if ((*(u16 *)((int)param_1 + 10) == uVar8) && (iVar17 != 0)) {
    sVar2 = *(short *)(iVar14 + 0x1a);
    if (sVar2 == 0) {
      sVar2 = (short)param_1[2];
    }
    *(short *)((int)param_1 + 10) = sVar2;
  }
  uVar8 = uRam08045210;
  if (*(u16 *)(param_1 + 4) == uRam08045210) {
    *(u16 *)(param_1 + 4) = (u16)*(u8 *)(iVar14 + 0x1c);
  }
  if (*(u16 *)((int)param_1 + 0x12) == uVar8) {
    *(u16 *)((int)param_1 + 0x12) = 0xff;
  }
  puVar1 = puRam08045214;
  uVar8 = 0;
  puVar10 = puRam08045214;
  do {
    if (*(u16 *)(param_1 + 2) <= *puVar10) goto LAB_080451b2;
    puVar10 = puVar10 + 2;
    uVar8 = uVar8 + 1;
  } while (uVar8 < 0xd);
  uVar8 = 0xc;
LAB_080451b2:
  uVar3 = puRam08045214[uVar8 * 2];
  *(u16 *)(param_1 + 2) = uVar3;
  if (iVar17 != 0) {
    uVar8 = 0;
    puVar10 = puVar1;
    do {
      if (*(u16 *)((int)param_1 + 10) <= *puVar10) goto LAB_080451d4;
      puVar10 = puVar10 + 2;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 0xd);
    uVar8 = 0xc;
LAB_080451d4:
    uVar3 = puVar1[uVar8 * 2];
  }
  *(u16 *)((int)param_1 + 10) = uVar3;
  if (iVar14 == iVar19) {
    *(short *)(param_1 + 2) = *(short *)((int)param_1 + 10);
  }
  if ((*(short *)((int)param_1 + 10) != (short)param_1[2]) &&
     ((*(u16 *)((int)param_1 + 0xe) & 0x22) != 0)) {
    if ((char)param_1[0xe] != '\0') {
      LevelTransition_HandleInterrupt(uRam08045218,uRam0804521c);
    }
    iVar19 = 0x8045211;
    LevelTransition_DispatchCommand(0);
    (*(code *)(iVar19 + 0xffe))();
    param_1 = (int *)(*(int *)(*(int *)(iVar17 + 0xc) + 0xc) + 0xc);
  }
  puVar16 = (u32 *)*piVar12;
  puVar16[0x20] = *param_1 + (*(u16 *)(param_1 + 4) + 4 & 0xfffffffc) + 0x8c;
  puVar16[0x21] = (param_1[1] + -0x8c) - (*(u16 *)(param_1 + 4) + 4 & 0xfffffffc);
  *puVar16 = DAT_08045314;
  puVar16[1] = param_1;
  puVar16[0x15] = 0;
  puVar16[8] = 0;
  *(u8 *)(puVar16 + 0x17) = 0;
  *(u8 *)(*piVar12 + 0x5a) = 0;
  *(u8 *)(*piVar12 + 0x5b) = 0;
  *(u8 *)(*piVar12 + 0x5d) = 1;
  iVar19 = *piVar12;
  *(u32 *)(iVar19 + 0x44) = 0;
  *(u32 *)(iVar19 + 0x40) = 0;
  uVar8 = 0;
  if ((short)param_1[4] != 0) {
    do {
      *(u8 *)(*piVar12 + 0x88 + uVar8) = 0;
      uVar8 = uVar8 + 1;
    } while (uVar8 < *(u16 *)(param_1 + 4));
  }
  piVar9 = DAT_08045318;
  if (param_1[0xb] == 0) {
    iVar19 = *piVar12;
    *(u32 *)(iVar19 + 8) = 0;
    *(u32 *)(iVar19 + 0xc) = 0;
    *(u32 *)(iVar19 + 0x10) = 0;
  }
  else {
    iVar19 = *DAT_08045318;
    *(int *)(iVar19 + 8) = param_1[0xb];
    uVar3 = *(u16 *)(param_1 + 4);
    uVar18 = (u32)uVar3 * 0x50;
    uVar8 = *(u32 *)(iVar19 + 0x80);
    if ((uVar8 & 3) != 0) {
      uVar5 = uVar8 + 4 & 0xfffffffc;
      *(u32 *)(iVar19 + 0x80) = uVar5;
      *(int *)(iVar19 + 0x84) = *(int *)(iVar19 + 0x84) - (uVar5 - uVar8);
    }
    if ((*(char *)(*(int *)(*piVar9 + 4) + 0x38) != '\0') &&
       (uVar8 = *(u32 *)(*piVar9 + 0x84), uVar8 <= uVar18 && uVar18 - uVar8 != 0)) {
      LevelTransition_HandleInterrupt(DAT_0804531c,DAT_08045320);
    }
    piVar12 = DAT_08045318;
    iVar17 = *DAT_08045318;
    *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) + (u32)uVar3 * -0x50;
    iVar19 = *(int *)(iVar17 + 0x80);
    *(int *)(iVar17 + 0x80) = iVar19 + uVar18;
    *(int *)(iVar17 + 0xc) = iVar19;
    *(u32 *)(iVar17 + 0x10) = (u32)*(u16 *)(param_1 + 4);
  }
  *(u8 *)(*piVar12 + 0x59) = 0;
  if (((*(u16 *)((int)param_1 + 0xe) & 0x40) != 0) && (param_1[0xb] != 0)) {
    iVar19 = *piVar12;
    puVar15 = (u32 *)(iVar19 + 0x80);
    uVar8 = *puVar15;
    if ((uVar8 & 3) != 0) {
      uVar18 = uVar8 + 4 & 0xfffffffc;
      *puVar15 = uVar18;
      piVar9 = (int *)(iVar19 + 0x84);
      *piVar9 = *piVar9 - (uVar18 - uVar8);
    }
    if ((*(char *)(*(int *)(*piVar12 + 4) + 0x38) != '\0') &&
       (*(u32 *)(*piVar12 + 0x84) < DAT_08045480)) {
      LevelTransition_HandleInterrupt(DAT_08045484,DAT_08045488);
    }
    iVar17 = *DAT_0804548c;
    *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) + DAT_08045490;
    iVar19 = *(int *)(iVar17 + 0x80);
    *(int *)(iVar17 + 0x80) = iVar19 + DAT_08045480;
    *(int *)(iVar17 + 0x14) = iVar19;
  }
  piVar12 = DAT_0804548c;
  iVar19 = *DAT_0804548c;
  puVar15 = (u32 *)(iVar19 + 0x80);
  uVar8 = *puVar15;
  if ((uVar8 & 3) != 0) {
    uVar18 = uVar8 + 4 & 0xfffffffc;
    *puVar15 = uVar18;
    piVar9 = (int *)(iVar19 + 0x84);
    *piVar9 = *piVar9 - (uVar18 - uVar8);
  }
  if ((*(char *)(*(int *)(*piVar12 + 4) + 0x38) != '\0') && (*(u32 *)(*piVar12 + 0x84) < 8)) {
    LevelTransition_HandleInterrupt(DAT_08045484,DAT_08045488);
  }
  piVar12 = DAT_0804548c;
  iVar17 = *DAT_0804548c;
  piVar9 = (int *)(iVar17 + 0x84);
  iVar19 = *piVar9;
  *piVar9 = iVar19 + -8;
  puVar15 = (u32 *)(iVar17 + 0x80);
  uVar8 = *puVar15;
  uVar18 = uVar8 + 8;
  *puVar15 = uVar18;
  *(u32 *)(iVar17 + 0x24) = uVar8;
  if ((*(int *)(iVar17 + 8) == 0) || (*(short *)((int)param_1 + 10) == (short)param_1[2])) {
    *(u32 *)(*piVar12 + 0x28) = 0;
  }
  else {
    if ((uVar18 & 3) != 0) {
      uVar8 = uVar8 + 0xc & 0xfffffffc;
      *puVar15 = uVar8;
      *piVar9 = (iVar19 + -8) - (uVar8 - uVar18);
    }
    if ((*(char *)(*(int *)(*piVar12 + 4) + 0x38) != '\0') && (*(u32 *)(*piVar12 + 0x84) < 8)) {
      LevelTransition_HandleInterrupt(DAT_08045484,DAT_08045488);
    }
    piVar12 = DAT_0804548c;
    iVar17 = *DAT_0804548c;
    *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) + -8;
    iVar19 = *(int *)(iVar17 + 0x80);
    *(int *)(iVar17 + 0x80) = iVar19 + 8;
    *(int *)(iVar17 + 0x28) = iVar19;
  }
  *(u8 *)((int)param_1 + 0x3b) =
       (u8)((u8)((u32)-*(int *)(*piVar12 + 0x28) >> 0x18) |
             (u8)((u32)*(int *)(*piVar12 + 0x28) >> 0x18)) >> 7;
  puVar16 = DAT_080455c4;
  puVar1 = DAT_080455c0;
  uVar8 = 0;
  puVar10 = DAT_080455c0;
  do {
    if (*(u16 *)(param_1 + 2) <= *puVar10) goto LAB_080454ca;
    puVar10 = puVar10 + 2;
    uVar8 = uVar8 + 1;
  } while (uVar8 < 0xd);
  uVar8 = 0xc;
LAB_080454ca:
  **(u8 **)(*piVar12 + 0x24) = 8;
  *(u8 *)(*(int *)(*piVar12 + 0x24) + 1) = 1;
  iVar19 = *piVar12;
  *(u16 *)(*(int *)(iVar19 + 0x24) + 2) = puVar1[uVar8 * 2];
  iVar17 = *(int *)(iVar19 + 0x24);
  uVar4 = __divsi3((u32)*(u16 *)(iVar17 + 2) * 1000,DAT_080455c8);
  *(u16 *)(iVar17 + 4) = uVar4;
  *(u16 *)(iVar19 + 0x3c) = (puVar1 + uVar8 * 2)[1];
  if (*(int *)(iVar19 + 0x28) != 0) {
    uVar8 = 0;
    puVar10 = puVar1;
    do {
      if (*(u16 *)((int)param_1 + 10) <= *puVar10) goto LAB_08045520;
      puVar10 = puVar10 + 2;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 0xd);
    uVar8 = 0xc;
LAB_08045520:
    **(u8 **)(*piVar12 + 0x28) = 8;
    *(u8 *)(*(int *)(*piVar12 + 0x28) + 1) = 1;
    iVar19 = *piVar12;
    *(u16 *)(*(int *)(iVar19 + 0x28) + 2) = puVar1[uVar8 * 2];
    iVar17 = *(int *)(iVar19 + 0x28);
    uVar4 = __divsi3((u32)*(u16 *)(iVar17 + 2) * 1000,DAT_080455c8);
    *(u16 *)(iVar17 + 4) = uVar4;
    *(u16 *)(iVar19 + 0x3e) = (puVar1 + uVar8 * 2)[1];
  }
  pcVar11 = (char *)*puVar16;
  if (((pcVar11[2] != 'X') || (pcVar11[1] != 'A')) || (*pcVar11 != 'G')) {
    *(short *)(*piVar12 + 0x3c) = *(short *)(*piVar12 + 0x3c) << 1;
  }
  piVar9 = DAT_080455cc;
  iVar17 = *piVar12;
  iVar19 = *(int *)(iVar17 + 0x28);
  if (iVar19 == 0) {
    uVar8 = (u32)*(u16 *)(*(int *)(iVar17 + 0x24) + 4) * 2 + 8;
    uVar18 = *(u32 *)(iVar17 + 0x80);
    if ((uVar18 & 3) != 0) {
      uVar5 = uVar18 + 4 & 0xfffffffc;
      *(u32 *)(iVar17 + 0x80) = uVar5;
      *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) - (uVar5 - uVar18);
    }
    iVar19 = *piVar12;
  }
  else {
    uVar8 = (u32)*(u16 *)(*(int *)(iVar17 + 0x24) + 4);
    if (uVar8 <= *(u16 *)(iVar19 + 4)) {
      uVar8 = (u32)*(u16 *)(iVar19 + 4);
    }
    uVar8 = (uVar8 + 4) * 2;
    iVar19 = *DAT_080455cc;
    puVar15 = (u32 *)(iVar19 + 0x80);
    uVar18 = *puVar15;
    if ((uVar18 & 3) != 0) {
      uVar5 = uVar18 + 4 & 0xfffffffc;
      *puVar15 = uVar5;
      piVar12 = (int *)(iVar19 + 0x84);
      *piVar12 = *piVar12 - (uVar5 - uVar18);
    }
    iVar19 = *piVar9;
  }
  if ((*(char *)(*(int *)(iVar19 + 4) + 0x38) != '\0') && (*(u32 *)(iVar19 + 0x84) < uVar8)) {
    LevelTransition_HandleInterrupt(DAT_080457dc,DAT_080457e0);
  }
  iVar17 = *DAT_080457e4;
  *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) - uVar8;
  iVar19 = *(int *)(iVar17 + 0x80);
  *(int *)(iVar17 + 0x80) = iVar19 + uVar8;
  *(int *)(iVar17 + 0x38) = iVar19;
  piVar12 = DAT_080457e4;
  iVar19 = *DAT_080457e4;
  *(u32 *)(iVar19 + 0x48) = 0;
  uVar8 = (u32)*(u16 *)(*(int *)(iVar19 + 0x24) + 4);
  uVar5 = uVar8 * 2;
  uVar18 = *(u32 *)(iVar19 + 0x80);
  if ((uVar18 & 3) != 0) {
    uVar6 = uVar18 + 4 & 0xfffffffc;
    *(u32 *)(iVar19 + 0x80) = uVar6;
    *(int *)(iVar19 + 0x84) = *(int *)(iVar19 + 0x84) - (uVar6 - uVar18);
  }
  if ((*(char *)(*(int *)(*piVar12 + 4) + 0x38) != '\0') &&
     (uVar18 = *(u32 *)(*piVar12 + 0x84), uVar18 <= uVar5 && uVar5 - uVar18 != 0)) {
    LevelTransition_HandleInterrupt(DAT_080457dc,DAT_080457e0);
  }
  iVar19 = *DAT_080457e4;
  *(int *)(iVar19 + 0x84) = *(int *)(iVar19 + 0x84) + uVar8 * -2;
  puVar13 = *(u8 **)(iVar19 + 0x80);
  *(u8 **)(iVar19 + 0x80) = puVar13 + uVar5;
  *(u8 **)(iVar19 + 0x30) = puVar13;
  uVar8 = (u32)*(u16 *)(*(int *)(iVar19 + 0x24) + 4) << 1;
  for (; ((u32)puVar13 & 3) != 0; puVar13 = puVar13 + 1) {
    *puVar13 = 0;
    uVar8 = uVar8 - 1;
  }
  local_24 = 0;
  uVar5 = uVar8 & 0xffffffe0;
  uVar18 = uVar5;
  if ((int)uVar5 < 0) {
    uVar18 = uVar5 + 3;
  }
  FUN_0805afa8(&local_24,puVar13,(uVar18 & 0x7fffff) >> 2 | 0x1000000);
  puVar13 = puVar13 + uVar5;
  iVar19 = uVar8 - uVar5;
  if (0 < iVar19) {
    do {
      *puVar13 = 0;
      puVar13 = puVar13 + 1;
      iVar19 = iVar19 + -1;
    } while (iVar19 != 0);
  }
  piVar12 = DAT_080457e4;
  iVar19 = *DAT_080457e4;
  if (*(int *)(iVar19 + 0x28) != 0) {
    uVar8 = (u32)*(u16 *)(*(int *)(iVar19 + 0x28) + 4);
    uVar5 = uVar8 * 2;
    uVar18 = *(u32 *)(iVar19 + 0x80);
    if ((uVar18 & 3) != 0) {
      uVar6 = uVar18 + 4 & 0xfffffffc;
      *(u32 *)(iVar19 + 0x80) = uVar6;
      *(int *)(iVar19 + 0x84) = *(int *)(iVar19 + 0x84) - (uVar6 - uVar18);
    }
    if ((*(char *)(*(int *)(*piVar12 + 4) + 0x38) != '\0') &&
       (uVar18 = *(u32 *)(*piVar12 + 0x84), uVar18 <= uVar5 && uVar5 - uVar18 != 0)) {
      LevelTransition_HandleInterrupt(DAT_080457dc,DAT_080457e0);
    }
    iVar19 = *DAT_080457e4;
    *(int *)(iVar19 + 0x84) = *(int *)(iVar19 + 0x84) + uVar8 * -2;
    puVar13 = *(u8 **)(iVar19 + 0x80);
    *(u8 **)(iVar19 + 0x80) = puVar13 + uVar5;
    *(u8 **)(iVar19 + 0x34) = puVar13;
    uVar8 = (u32)*(u16 *)(*(int *)(iVar19 + 0x28) + 4) << 1;
    for (; ((u32)puVar13 & 3) != 0; puVar13 = puVar13 + 1) {
      *puVar13 = 0;
      uVar8 = uVar8 - 1;
    }
    local_24 = 0;
    uVar5 = uVar8 & 0xffffffe0;
    uVar18 = uVar5;
    if ((int)uVar5 < 0) {
      uVar18 = uVar5 + 3;
    }
    FUN_0805afa8(&local_24,puVar13,(uVar18 & 0x7fffff) >> 2 | 0x1000000);
    puVar13 = puVar13 + uVar5;
    iVar19 = uVar8 - uVar5;
    if (0 < iVar19) {
      do {
        *puVar13 = 0;
        puVar13 = puVar13 + 1;
        iVar19 = iVar19 + -1;
      } while (iVar19 != 0);
    }
  }
  piVar12 = DAT_080458f8;
  iVar19 = param_1[0xc];
  if (((*(u16 *)((int)param_1 + 0xe) & 0x10) == 0) && (*(int *)(iVar19 + 0xc4) != 0)) {
    piVar9 = (int *)(iVar19 + 0xbc);
  }
  else {
    piVar9 = (int *)(iVar19 + 0xc0);
  }
  iVar19 = *piVar9;
  if (iVar19 != 0) {
    *(u8 *)(*DAT_080458f8 + 0x5c) = 1;
    iVar17 = *piVar12;
    iVar19 = LevelTransition_CalcVolume(iVar19 * (u32)*(u16 *)(*(int *)(iVar17 + 0x24) + 2),1000);
    uVar18 = iVar19 * 2;
    uVar8 = *(u32 *)(iVar17 + 0x80);
    if ((uVar8 & 3) != 0) {
      uVar5 = uVar8 + 4 & 0xfffffffc;
      *(u32 *)(iVar17 + 0x80) = uVar5;
      *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) - (uVar5 - uVar8);
    }
    iVar17 = *piVar12;
    if ((*(char *)(*(int *)(iVar17 + 4) + 0x38) != '\0') &&
       (uVar8 = *(u32 *)(iVar17 + 0x84), uVar8 <= uVar18 && uVar18 - uVar8 != 0)) {
      LevelTransition_HandleInterrupt(DAT_080458fc,DAT_08045900);
    }
    iVar17 = *DAT_080458f8;
    *(int *)(iVar17 + 0x84) = *(int *)(iVar17 + 0x84) + iVar19 * -2;
    puVar13 = *(u8 **)(iVar17 + 0x80);
    *(u8 **)(iVar17 + 0x80) = puVar13 + uVar18;
    *(u8 **)(iVar17 + 0x4c) = puVar13;
    uVar8 = iVar19 * 2;
    *(u32 *)(iVar17 + 0x50) = uVar8;
    for (; ((u32)puVar13 & 3) != 0; puVar13 = puVar13 + 1) {
      *puVar13 = 0;
      uVar8 = uVar8 - 1;
    }
    local_24 = 0;
    uVar5 = uVar8 & 0xffffffe0;
    uVar18 = uVar5;
    if ((int)uVar5 < 0) {
      uVar18 = uVar5 + 3;
    }
    FUN_0805afa8(&local_24,puVar13,(uVar18 & 0x7fffff) >> 2 | 0x1000000);
    puVar13 = puVar13 + uVar5;
    iVar19 = uVar8 - uVar5;
    if (0 < iVar19) {
      do {
        *puVar13 = 0;
        puVar13 = puVar13 + 1;
        iVar19 = iVar19 + -1;
      } while (iVar19 != 0);
    }
    uVar7 = LevelTransition_ClearBuffer(DAT_08045904,DAT_08045908);
    *(u32 *)(*DAT_080458f8 + 0x6c) = uVar7;
  }
  if ((*(u16 *)((int)param_1 + 0xe) & 4) == 0) {
    *(u32 *)(*DAT_080459dc + 0x70) = *(u16 *)((int)param_1 + 0xe) & 4;
  }
  else {
    uVar7 = LevelTransition_ClearBuffer(DAT_0804590c,DAT_08045910);
    *(u32 *)(*DAT_080458f8 + 0x70) = uVar7;
  }
  uVar7 = LevelTransition_ClearBuffer(DAT_080459e0,DAT_080459e4);
  piVar12 = DAT_080459dc;
  *(u32 *)(*DAT_080459dc + 0x68) = uVar7;
  uVar7 = LevelTransition_ClearBuffer(DAT_080459e8,DAT_080459ec);
  *(u32 *)(*piVar12 + 0x60) = uVar7;
  uVar7 = LevelTransition_ClearBuffer(DAT_080459f0,DAT_080459f4);
  iVar19 = *piVar12;
  *(u32 *)(iVar19 + 100) = uVar7;
  *(u16 *)(iVar19 + 0x74) = 0;
  LevelTransition_PlaySfxInternal(param_1[0xc]);
  iVar19 = *piVar12;
  *(u32 *)(iVar19 + 0x78) = *(u32 *)(iVar19 + 0x80);
  *(u32 *)(iVar19 + 0x7c) = *(u32 *)(iVar19 + 0x84);
  LevelTransition_Tick();
  iVar19 = *(int *)(*piVar12 + 0x28);
  if (iVar19 != 0) {
    *(int *)(*piVar12 + 0x2c) = iVar19;
  }
  uVar8 = 0;
  if (*(int *)(*piVar12 + 0x10) != 0) {
    iVar19 = 0;
    do {
      FUN_08047378(*(int *)(*piVar12 + 0xc) + iVar19);
      iVar19 = iVar19 + 0x50;
      uVar8 = uVar8 + 1;
    } while (uVar8 < *(u32 *)(*piVar12 + 0x10));
  }
  LevelTransition_Reset();
  piVar12 = DAT_080459dc;
  iVar19 = *DAT_080459dc;
  *(u32 *)(iVar19 + 0x54) = 1;
  *(u8 *)(*(int *)(iVar19 + 0x18 + *(int *)(iVar19 + 0x20) * 4) + 0x18) =
       (u8)(*(u16 *)((int)param_1 + 0xe) >> 3) & 1;
  *(u8 *)(*(int *)(*piVar12 + 4) + 0x39) = 0;
  *(u8 *)(*(int *)(*piVar12 + 4) + 0x3a) = 0;
  if (((*(u16 *)((int)param_1 + 0xe) & 2) == 0) || (*(int *)(param_1[0xc] + 0xa0) == 0)) {
    *(u8 *)(*DAT_08045a14 + 0x59) = 0;
  }
  else {
    *(u8 *)(*piVar12 + 0x59) = 1;
  }
                    (*UNRECOVERED_JUMPTABLE)(1,UNRECOVERED_JUMPTABLE,0,unaff_r8);
  return;
}



/* =========================================================================
 * Direccion ROM: 0x08045a04 -> LevelTransition_DispatchCommand
 * ========================================================================= */

void LevelTransition_DispatchCommand(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    (*UNRECOVERED_JUMPTABLE)();
  return;
}



/* =========================================================================
 * Direccion ROM: 0x08045c64 -> LevelTransition_VBlankHandler
 * ========================================================================= */

u32 LevelTransition_VBlankHandler(void)

{
  int *piVar1;
  u8 *puVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u32 uVar6;
  u32 uVar7;
  u32 local_14;
  
  if (*(int *)(*DAT_08045d88 + 0x54) != 0) {
    puVar2 = *(u8 **)(*(int *)(*DAT_08045d88 + 4) + 0x34);
    if (puVar2 != (u8 *)0x0) {
      uVar7 = 0x40;
      for (; ((u32)puVar2 & 3) != 0; puVar2 = puVar2 + 1) {
        *puVar2 = 0;
        uVar7 = uVar7 - 1;
      }
      local_14 = 0;
      uVar6 = uVar7 & 0xffffffe0;
      uVar4 = uVar6;
      if ((int)uVar6 < 0) {
        uVar4 = uVar6 + 3;
      }
      FUN_0805afa8(&local_14,puVar2,(uVar4 & 0x7fffff) >> 2 | 0x1000000);
      puVar2 = puVar2 + uVar6;
      iVar3 = uVar7 - uVar6;
      if (0 < iVar3) {
        do {
          *puVar2 = 0;
          puVar2 = puVar2 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
    }
    piVar1 = DAT_08045d88;
    if (0xff < *(u16 *)(*(int *)(*DAT_08045d88 + 4) + 0x12)) {
      *(u16 *)(*(int *)(*DAT_08045d88 + 4) + 0x12) = 0xff;
    }
    iVar3 = *piVar1;
    *(char *)(*(int *)(iVar3 + 0x18 + *(int *)(iVar3 + 0x20) * 4) + 0x17) =
         (char)*(u16 *)(*(int *)(iVar3 + 4) + 0x12);
    iVar3 = *piVar1;
    *(u16 *)(iVar3 + 0x74) = *(u16 *)(*(int *)(iVar3 + 4) + 0xc);
    *(u8 *)(*(int *)(iVar3 + 0x18 + *(int *)(iVar3 + 0x20) * 4) + 0x12) = 1;
    iVar3 = *piVar1;
    if (*(char *)(iVar3 + 0x5a) == '\0') {
      iVar3 = *(int *)(iVar3 + 0x18 + *(int *)(iVar3 + 0x20) * 4);
      LevelTransition_ParseSongHeader(iVar3,*(u32 *)(iVar3 + 0x48));
    }
    iVar3 = *piVar1;
    if (*(int *)(iVar3 + 0x28) == 0) {
      *(u8 *)(iVar3 + 0x5e) = 0;
      iVar3 = *piVar1;
      *(int *)(iVar3 + 0x2c) = *(int *)(iVar3 + 0x24);
      LevelTransition_StartSong(*(u32 *)(iVar3 + 0x18 + *(int *)(iVar3 + 0x20) * 4),
                   *(int *)(iVar3 + 0x30) +
                   *(int *)(iVar3 + 0x48) * (u32)*(u16 *)(*(int *)(iVar3 + 0x24) + 4));
    }
    else {
      *(u8 *)(iVar3 + 0x5e) = 1;
      iVar3 = *piVar1;
      *(int *)(iVar3 + 0x2c) = *(int *)(iVar3 + 0x24);
      LevelTransition_StartSong(*(u32 *)(iVar3 + 0x18 + *(int *)(iVar3 + 0x20) * 4),
                   *(int *)(iVar3 + 0x30) +
                   *(int *)(iVar3 + 0x48) * (u32)*(u16 *)(*(int *)(iVar3 + 0x24) + 4));
      *(u8 *)(*piVar1 + 0x5e) = 2;
      iVar3 = *piVar1;
      *(int *)(iVar3 + 0x2c) = *(int *)(iVar3 + 0x28);
      LevelTransition_StartSong(*(u32 *)(iVar3 + 0x18 + *(int *)(iVar3 + 0x20) * 4),
                   *(int *)(iVar3 + 0x34) +
                   *(int *)(iVar3 + 0x48) * (u32)*(u16 *)(*(int *)(iVar3 + 0x28) + 4));
    }
    piVar1 = DAT_08045e14;
    iVar5 = *DAT_08045e14;
    iVar3 = *(int *)(iVar5 + 0x18 + *(int *)(iVar5 + 0x20) * 4);
    *(int *)(iVar3 + 0x48) = *(int *)(iVar3 + 0x48) + 1;
    *(u32 *)(iVar5 + 0x48) = *(u32 *)(iVar5 + 0x48) ^ 1;
    *(u8 *)(*(int *)(iVar5 + 4) + 0x39) =
         *(u8 *)(*(int *)(iVar5 + 0x18 + *(int *)(iVar5 + 0x20) * 4) + 0x19);
    iVar3 = *piVar1;
    if ((*(int *)(iVar3 + 0x20) == 1) && (*(char *)(*(int *)(iVar3 + 4) + 0x39) != '\0')) {
      *(u32 *)(iVar3 + 0x20) = 0;
      *(u8 *)(*(int *)(iVar3 + 4) + 0x3a) = 1;
      LevelTransition_StopAll();
    }
    *(u8 *)(*DAT_08045e14 + 0x5d) = 1;
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08045ef8 -> LevelTransition_SetMasterVolume
 * ========================================================================= */

u64 LevelTransition_SetMasterVolume(u8 param_1,u32 param_2,int param_3,u32 param_4)

{
  int iVar1;
  char cVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  int *piVar8;
  
  uVar7 = 0xffffffff;
  if (param_2 == 0xffffffff) {
    uVar5 = 0;
    uVar6 = *(u32 *)(*DAT_08045f34 + 0x10);
    piVar8 = DAT_08045f34;
    if (uVar6 != 0) {
      iVar1 = *(int *)(*DAT_08045f34 + 0xc);
      iVar4 = param_3;
      do {
        if (*(int *)(iVar1 + 0x40) <= iVar4) {
          iVar4 = *(int *)(iVar1 + 0x40);
          uVar7 = uVar5;
        }
        iVar1 = iVar1 + 0x50;
        uVar5 = uVar5 + 1;
      } while (uVar5 < uVar6);
    }
  }
  else {
    uVar7 = param_2;
    if (*(u32 *)(*DAT_08045f80 + 0x10) <= param_2) {
      uVar7 = 0xffffffff;
    }
    if (uVar7 == 0xffffffff) goto LAB_08045ff0;
    piVar8 = DAT_08045f80;
    if (param_3 < *(int *)(uVar7 * 0x50 + *(int *)(*DAT_08045f80 + 0xc) + 0x40)) {
      uVar7 = 0xffffffff;
      piVar8 = DAT_08045f80;
    }
  }
  if (uVar7 != 0xffffffff) {
    if (param_4 == 0xffffffff) {
      cVar2 = '\b';
    }
    else {
      cVar2 = (char)((int)param_4 >> 5) + '\x02';
    }
    *(char *)(uVar7 * 0x50 + *(int *)(*piVar8 + 0xc) + 0x4b) = cVar2;
    if (param_4 == 0xffffffff) {
      bVar3 = 0;
    }
    else {
      bVar3 = (u8)param_4 & 0x1f;
    }
    *(u8 *)(uVar7 * 0x50 + *(int *)(*piVar8 + 0xc) + 0x49) = bVar3;
    iVar4 = uVar7 * 0x50;
    *(u8 *)(iVar4 + *(int *)(*piVar8 + 0xc) + 0x4a) =
         (u8)((u8)(-~param_4 >> 0x18) | (u8)(~param_4 >> 0x18)) >> 7;
    *(u8 *)(iVar4 + *(int *)(*piVar8 + 0xc) + 0x4c) = param_1;
    iVar4 = iVar4 + *(int *)(*piVar8 + 0xc);
    *(int *)(iVar4 + 0x40) = param_3;
    *(u8 *)(iVar4 + 0x48) = 0xff;
    *(u8 *)(*piVar8 + 0x88 + uVar7) = param_1;
  }
LAB_08045ff0:
  return (uVar7);
}



/* =========================================================================
 * Direccion ROM: 0x08046180 -> LevelTransition_CopySamples
 * ========================================================================= */

u32 LevelTransition_CopySamples(int param_1,int param_2,u8 *param_3)

{
  u8 bVar1;
  u32 uVar2;
  u16 *puVar3;
  int iVar4;
  u16 uVar5;
  
  puVar3 = (u16 *)(param_1 * 2 + 0x6000000 + param_2 * 0x40);
  bVar1 = *param_3;
  do {
    if (bVar1 == 0) {return 0;
    }
    iVar4 = 0;
    uVar2 = ((u32)puVar3 & 0x3f) >> 1;
    uVar5 = (u16)*param_3;
    if (uVar2 < 0x20) {
      while( true ) {
        if (((bVar1 == 0) || (bVar1 == 0x20)) || (bVar1 == 10)) goto LAB_080461d4;
        if (0x1d < (int)uVar2) break;
        uVar2 = uVar2 + 1;
        iVar4 = iVar4 + 1;
        if (0x1f < (int)uVar2) goto LAB_080461d4;
        bVar1 = param_3[iVar4];
      }
      puVar3 = (u16 *)(((u32)puVar3 & 0xffffffc0) + 0x40);
    }
LAB_080461d4:
    if (uVar5 == 0x5f) {
      uVar5 = 0x5d;
    }
    if (uVar5 == 0x3a) {
      uVar5 = 0x5c;
    }
    if (uVar5 == 0x2e) {
      uVar5 = 0x5b;
    }
    if (uVar5 == 10) {
      puVar3 = (u16 *)(((u32)puVar3 & 0xffffffc0) + 0x3f);
    }
    if (uVar5 == 0x20) {
      uVar5 = 0;
    }
    else {
      if (uVar5 < 0x41) {
        uVar5 = uVar5 - 0x2f;
      }
      else if (uVar5 < 0x61) {
        if (uVar5 < 0x41) goto LAB_0804621e;
        uVar5 = uVar5 - 0x36;
      }
      else {
        uVar5 = uVar5 - 0x56;
      }
      uVar5 = uVar5 & 0xff;
    }
LAB_0804621e:
    *puVar3 = uVar5;
    puVar3 = puVar3 + 1;
    bVar1 = param_3[1];
    param_3 = param_3 + 1;
  } while( true );
}



/* =========================================================================
 * Direccion ROM: 0x0804620e -> LevelTransition_ProcessEvents
 * ========================================================================= */

u32 LevelTransition_ProcessEvents(u16 param_1,u32 param_2,u32 param_3,u16 *param_4)

{
  u8 bVar1;
  u32 uVar2;
  int iVar3;
  u8 *unaff_r5;
  u8 *pbVar4;
  u32 in_r12;
  u32 in_stack_00000010;
  
code_r0x0804620e:
  param_1 = param_1 - 0x56;
LAB_0804621a:
  do {
    param_1 = param_1 & 0xff;
    pbVar4 = unaff_r5;
LAB_0804621e:
    do {
      *param_4 = param_1;
      param_4 = param_4 + 1;
      bVar1 = *pbVar4;
      if (bVar1 == 0) {
        return in_stack_00000010;
      }
      iVar3 = 0;
      uVar2 = ((u32)param_4 & 0x3f) >> 1;
      param_1 = (u16)*pbVar4;
      unaff_r5 = pbVar4 + 1;
      if (uVar2 < 0x20) {
        while( true ) {
          if (((bVar1 == 0) || (bVar1 == 0x20)) || (bVar1 == 10)) goto LAB_080461d4;
          if (0x1d < (int)uVar2) break;
          uVar2 = uVar2 + 1;
          iVar3 = iVar3 + 1;
          if (0x1f < (int)uVar2) goto LAB_080461d4;
          bVar1 = pbVar4[iVar3];
        }
        param_4 = (u16 *)((in_r12 & (u32)param_4) + 0x40);
      }
LAB_080461d4:
      if (param_1 == 0x5f) {
        param_1 = 0x5d;
      }
      if (param_1 == 0x3a) {
        param_1 = 0x5c;
      }
      if (param_1 == 0x2e) {
        param_1 = 0x5b;
      }
      if (param_1 == 10) {
        param_4 = (u16 *)((in_r12 & (u32)param_4) + 0x3f);
      }
      pbVar4 = unaff_r5;
      if (param_1 == 0x20) {
        param_1 = 0;
        goto LAB_0804621e;
      }
      if (param_1 < 0x41) {
        param_1 = param_1 - 0x2f;
        goto LAB_0804621a;
      }
      if (0x60 < param_1) goto code_r0x0804620e;
    } while (param_1 < 0x41);
    param_1 = param_1 - 0x36;
  } while( true );
}



/* =========================================================================
 * Direccion ROM: 0x08046230 -> LevelTransition_HandleInterrupt
 * ========================================================================= */

void LevelTransition_HandleInterrupt(u32 param_1,u32 param_2)

{
  u32 uVar1;
  u16 uVar2;
  u32 *puVar3;
  u32 *puVar4;
  u16 *puVar5;
  int iVar6;
  u32 uVar7;
  u32 uVar8;
  u32 local_20;
  u32 local_1c;
  u16 *local_18;
  
  *DAT_08046350 = 0;
  puVar5 = DAT_08046354;
  uVar2 = (u16)DAT_08046358;
  *DAT_08046354 = uVar2;
  *puVar5 = 0x640;
  puVar5[6] = uVar2;
  puVar5[6] = 0x640;
  puVar5[0xc] = uVar2;
  puVar5[0xc] = 0x640;
  puVar5[0x12] = uVar2;
  puVar5[0x12] = 0x640;
  local_20 = 0;
  FUN_0805afa8(&local_20,0x6000000,DAT_0804635c,0x640);
  puVar3 = DAT_08046368;
  local_1c = DAT_08046360;
  local_18 = DAT_08046364;
  /* SWI 0x13 */;
  iVar6 = 0xf;
  puVar5 = DAT_08046364;
  do {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
    iVar6 = iVar6 + -1;
  } while (-1 < iVar6);
  *DAT_0804636c = 0x1000;
  puVar4 = DAT_08046370;
  *DAT_08046370 = 0x10000;
  puVar4[3] = 0x10000;
  *DAT_08046374 = DAT_08046378;
  LevelTransition_CopySamples(0,0,*puVar3);
  LevelTransition_CopySamples(0,5,DAT_0804637c);
  LevelTransition_CopySamples(0xf,5,param_1);
  LevelTransition_CopySamples(0,7,param_2);
  *DAT_08046380 = 0;
  *DAT_08046388 = 4;
  DAT_08046388[-4] = 0x100;
  *DAT_0804638c = 0;
  DAT_0804638c[1] = 0;
  DAT_0804638c[2] = 0;
  DAT_0804638c[-0x20] = 0;
  DAT_0804638c[-0x1f] = 0;
  uVar8 = 0;
  do {
    do {
      uVar7 = DAT_08046394 ^ *DAT_08046390;
      uVar1 = ~uVar8;
      uVar8 = uVar7;
    } while ((uVar7 & uVar1 & 8) == 0);
    /* SWI 0 */;
  } while( true );
}



/* =========================================================================
 * Direccion ROM: 0x08046398 -> LevelTransition_MuteChannel
 * ========================================================================= */

u32 LevelTransition_MuteChannel(u8 *param_1,u32 param_2)

{
  int iVar1;
  u32 uVar2;
  u32 uVar3;
  u32 local_14;
  
  for (; ((u32)param_1 & 3) != 0; param_1 = param_1 + 1) {
    *param_1 = 0;
    param_2 = param_2 - 1;
  }
  local_14 = 0;
  uVar3 = param_2 & 0xffffffe0;
  uVar2 = uVar3;
  if ((int)uVar3 < 0) {
    uVar2 = uVar3 + 3;
  }
  FUN_0805afa8(&local_14,param_1,(uVar2 & 0x7fffff) >> 2 | 0x1000000);
  param_1 = param_1 + uVar3;
  iVar1 = param_2 - uVar3;
  if (0 < iVar1) {
    do {
      *param_1 = 0;
      param_1 = param_1 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08046440 -> LevelTransition_PauseAudio
 * ========================================================================= */

u32 LevelTransition_PauseAudio(void)

{
  u16 uVar1;
  u16 uVar2;
  int *piVar3;
  u16 *puVar4;
  u16 uVar5;
  int iVar6;
  u16 *puVar7;
  
  piVar3 = DAT_08046460;
  iVar6 = *DAT_08046460;
  if (*(int *)(iVar6 + 0x54) != 0) {
    *(u32 *)(iVar6 + 0x54) = 0;
    if (*(int *)(iVar6 + 0x28) == 0) {
      uVar1 = *DAT_080464ac;
      uVar5 = (u16)DAT_080464b0;
      puVar7 = DAT_080464ac;
    }
    else {
      uVar1 = *DAT_08046464;
      uVar5 = (u16)DAT_08046468;
      puVar7 = DAT_08046464;
    }
    *puVar7 = uVar5 & uVar1;
    puVar4 = DAT_080464b4;
    uVar2 = (u16)DAT_080464b8;
    *DAT_080464b4 = uVar2;
    *puVar4 = 0x640;
    puVar4 = DAT_080464bc;
    if (*(int *)(*piVar3 + 0x28) != 0) {
      *DAT_080464bc = uVar2;
      *puVar4 = 0x640;
    }
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x080464c0 -> LevelTransition_ResumeAudio
 * ========================================================================= */

void LevelTransition_ResumeAudio(void)

{
  u16 uVar1;
  u16 *puVar2;
  u16 *puVar3;
  u16 *puVar4;
  u16 *puVar5;
  int iVar6;
  u16 uVar7;
  
  iVar6 = *DAT_080464f0;
  if (*(int *)(iVar6 + 0x54) == 0) {
    *(u32 *)(iVar6 + 0x54) = 1;
    puVar4 = DAT_08046520;
    puVar3 = DAT_080464f8;
    puVar2 = DAT_080464f4;
    if (*(int *)(iVar6 + 0x28) == 0) {
      iVar6 = 7;
      do {
        *puVar4 = 0;
        iVar6 = iVar6 + -1;
      } while (-1 < iVar6);
      uVar1 = *DAT_08046524;
      uVar7 = 0x300;
      puVar5 = DAT_08046524;
    }
    else {
      iVar6 = 7;
      do {
        *puVar2 = 0;
        *puVar3 = 0;
        iVar6 = iVar6 + -1;
      } while (-1 < iVar6);
      uVar1 = *DAT_080464fc;
      uVar7 = 0x3300;
      puVar5 = DAT_080464fc;
    }
    *puVar5 = uVar1 | uVar7;
  }
  return;
}



/* =========================================================================
 * Direccion ROM: 0x080465f4 -> LevelTransition_FadeMusic
 * ========================================================================= */

u32 LevelTransition_FadeMusic(u32 param_1,u32 param_2)

{
  int *piVar1;
  u32 uVar2;
  int iVar3;
  
  piVar1 = DAT_08046630;
  if (0xff < param_2) {
    param_2 = 0xff;
  }
  if (param_1 == 0xffffffff) {
    uVar2 = 0;
    if (*(int *)(*DAT_08046630 + 0x10) != 0) {
      iVar3 = 0;
      do {
        *(char *)(iVar3 + *(int *)(*piVar1 + 0xc) + 0xc) = (char)param_2;
        iVar3 = iVar3 + 0x50;
        uVar2 = uVar2 + 1;
      } while (uVar2 < *(u32 *)(*piVar1 + 0x10));
    }
  }
  else if ((-2 < (int)param_1) && (param_1 < *(u32 *)(*DAT_08046658 + 0x10))) {
    *(char *)(param_1 * 0x50 + *(int *)(*DAT_08046658 + 0xc) + 0xc) = (char)param_2;
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x0804665c -> LevelTransition_GetMasterVolume
 * ========================================================================= */

u32 LevelTransition_GetMasterVolume(void)

{
  u16 uVar1;
  int *piVar2;
  u16 *puVar3;
  int iVar4;
  
  piVar2 = DAT_080466bc;
  *(u8 *)(*(int *)(*DAT_080466bc + 0x18 + *(int *)(*DAT_080466bc + 0x20) * 4) + 0x12) = 0;
  iVar4 = *piVar2;
  *(u32 *)(iVar4 + 0x54) = 0;
  puVar3 = DAT_080466c0;
  *DAT_080466c0 = 0;
  uVar1 = (u16)DAT_080466c4;
  puVar3[0x21] = uVar1;
  puVar3[0x21] = 0x640;
  puVar3 = DAT_080466c8;
  if (*(int *)(iVar4 + 0x28) != 0) {
    *DAT_080466c8 = uVar1;
    *puVar3 = 0x640;
  }
  *DAT_080466cc = 0;
  if (*(int *)(*piVar2 + 0x28) != 0) {
    *DAT_080466d0 = 0;
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x080466d4 -> LevelTransition_StopTrack
 * ========================================================================= */

void LevelTransition_StopTrack(int param_1)

{
  *(u32 *)(param_1 + 8) = 0;
  *(u32 *)(param_1 + 4) = 0;
  *(u8 *)(param_1 + 0x12) = 0;
  *(u8 *)(param_1 + 0x13) = 0;
  *(u8 *)(param_1 + 0x18) = 0;
  *(u8 *)(param_1 + 0x19) = 0;
  *(short *)(param_1 + 0xc) = (short)DAT_08046700;
  *(short *)(param_1 + 0xe) = (short)DAT_08046704;
  *(u8 *)(param_1 + 0x14) = 0;
  *(u16 *)(param_1 + 0x10) = 6;
  *(u8 *)(param_1 + 0x17) = 0xff;
  *(u8 *)(param_1 + 0x15) = 0;
  *(u8 *)(param_1 + 0x16) = 0;
  *(u8 *)(param_1 + 0x1a) = 0;
  *(u16 *)(param_1 + 0x1c) = 0;
  return;
}



/* =========================================================================
 * Direccion ROM: 0x08046708 -> LevelTransition_ParseSongHeader
 * ========================================================================= */

s64 LevelTransition_ParseSongHeader(int *param_1,int param_2)

{
  u8 bVar1;
  int iVar2;
  u16 uVar3;
  
  if ((param_1[1] != param_2) && (*(char *)((int)param_1 + 0x12) != '\0')) {
    uVar3 = *(u16 *)(param_1 + 4);
    bVar1 = *(u8 *)(param_1 + 5);
    if (((char)param_1[4] == '\0') ||
       (*(u8 *)((int)param_1 + 0x19) = 0, bVar1 != 0 && -1 < (int)((u32)bVar1 * 0x1000000))
       ) {
      *(u8 *)(param_1 + 5) = bVar1 - 1;
      *(u8 *)((int)param_1 + 0x15) = 0;
    }
    else {
      if (*(char *)((int)param_1 + 0x1a) == '\0') {
        *(short *)((int)param_1 + 0xe) = *(short *)((int)param_1 + 0xe) + 1;
        iVar2 = *param_1;
      }
      else {
        *(u8 *)((int)param_1 + 0x1a) = 0;
        iVar2 = *param_1;
        *(u16 *)((int)param_1 + 0xe) = *(u16 *)(iVar2 + 2);
      }
      uVar3 = *(u16 *)(param_1 + 4) >> 8;
      if (uVar3 != 0) {
        *(u16 *)(param_1 + 4) = uVar3 | *(u16 *)(param_1 + 4) << 8;
      }
      uVar3 = *(u16 *)(param_1 + 4);
      *(char *)(param_1 + 5) = (char)uVar3 + -1;
      if ((int)*(short *)((int)param_1 + 0xe) < (int)(u32)*(u16 *)(iVar2 + 2)) {
        *(u8 *)((int)param_1 + 0x16) = 0;
      }
      else {
        *(u16 *)((int)param_1 + 0xe) = 0;
        *(u16 *)(param_1 + 7) = 0;
        *(u8 *)((int)param_1 + 0x16) = 1;
        *(short *)(param_1 + 3) = (short)param_1[3] + 1;
        if ((int)(u32)*(u16 *)(iVar2 + 4) <= (int)(short)param_1[3]) {
          if ((char)param_1[6] != '\0') {
            *(u8 *)((int)param_1 + 0x12) = 0;
            *(u16 *)(param_1 + 4) = 0;
          }
          *(u8 *)((int)param_1 + 0x19) = 1;
          *(u16 *)(param_1 + 3) = *(u16 *)(iVar2 + 6);
          uVar3 = *(u16 *)(param_1 + 4);
        }
      }
      *(u8 *)((int)param_1 + 0x15) = 1;
    }
    if ((uVar3 & 0xff) == 0) {
      *(u8 *)((int)param_1 + 0x19) = 1;
    }
    param_1[1] = param_2;
    if (param_1[2] == 0) {
      param_1[2] = param_2;
    }
    if (*(char *)((int)param_1 + 0x13) != '\0') {
      *(char *)((int)param_1 + 0x13) = *(char *)((int)param_1 + 0x13) + -1;
    }
  }
  return (u64)in_lr << 0x20;
}



/* =========================================================================
 * Direccion ROM: 0x080467d4 -> LevelTransition_ProcessTrackPattern
 * ========================================================================= */

u64 LevelTransition_ProcessTrackPattern(int param_1)

{
  int *piVar1;
  u32 uVar2;
  u16 *puVar3;
  u32 uVar4;
  int iVar5;
  int iVar6;
  u32 uVar7;
  int local_34;
  u32 local_30;
  u32 local_2c;
  u32 local_28;
  int local_24;
  u32 local_20;
  u32 local_1c;
  int *local_18;
  
  uVar7 = 0;
  if (((*(u8 *)(*DAT_0804695c + 0x5e) < 2) && (*(char *)(*DAT_0804695c + 0x5a) == '\0')) &&
     (uVar4 = 0, *(int *)(*(int *)(param_1 + 0x24) + 0xa0) != 0)) {
    iVar5 = 0;
    do {
      uVar2 = LevelTransition_DecodePattern(*(int *)(param_1 + 0x20) + iVar5,param_1);
      uVar7 = uVar7 | uVar2 & 0xff;
      iVar5 = iVar5 + 0x48;
      uVar4 = uVar4 + 1;
    } while (uVar4 < *(u32 *)(*(int *)(param_1 + 0x24) + 0xa0));
  }
  if ((*(char *)(*DAT_0804695c + 0x59) != '\0') && (uVar4 = 0, *(int *)(*DAT_0804695c + 0x10) != 0))
  {
    iVar5 = 0;
    local_18 = DAT_0804695c;
    do {
      uVar2 = FUN_080473d0(*(int *)(*local_18 + 0xc) + iVar5,param_1);
      uVar7 = uVar7 | uVar2 & 0xff;
      iVar5 = iVar5 + 0x50;
      uVar4 = uVar4 + 1;
    } while (uVar4 < *(u32 *)(*local_18 + 0x10));
  }
  piVar1 = DAT_0804695c;
  iVar5 = *DAT_0804695c;
  if (*(u8 *)(iVar5 + 0x5e) < 2) {
    if (*(int *)(*(int *)(param_1 + 0x24) + 0xa0) != 0) {
      local_34 = (u32)*(u16 *)(*(int *)(iVar5 + 0x2c) + 4) *
                 (u32)*(u8 *)(*(int *)(iVar5 + 0x2c) + 1) * 2;
      local_30 = *(u32 *)(iVar5 + 0x38);
      local_2c = *(u32 *)(iVar5 + 0x4c);
      local_28 = *(u32 *)(iVar5 + 0x50);
      local_24 = param_1 + 0x28;
      puVar3 = (u16 *)(iVar5 + 0x76);
      local_20 = (u32)*puVar3;
      *puVar3 = *puVar3 + 0x100;
      local_1c = (u32)*puVar3;
      FUN_0804796c(&local_34,*(u32 *)(iVar5 + 0x6c));
    }
    if (((*(u8 *)(*piVar1 + 0x5e) < 2) && (*(char *)(*piVar1 + 0x5a) == '\0')) &&
       (iVar5 = *(int *)(*(u8 **)(param_1 + 0x24) + 0xa0),
       iVar5 < (int)(u32)**(u8 **)(param_1 + 0x24))) {
      iVar6 = iVar5 * 0x48;
      do {
        uVar4 = LevelTransition_DecodePattern(*(int *)(param_1 + 0x20) + iVar6,param_1);
        uVar7 = uVar7 | uVar4 & 0xff;
        iVar6 = iVar6 + 0x48;
        iVar5 = iVar5 + 1;
      } while (iVar5 < (int)(u32)**(u8 **)(param_1 + 0x24));
    }
  }
  iVar5 = *DAT_0804695c;
  if ((*(char *)(iVar5 + 0x59) == '\0') &&
     (((*(char *)(iVar5 + 0x5e) == '\0' || (*(char *)(iVar5 + 0x5e) == '\x02')) &&
      (uVar4 = 0, *(int *)(iVar5 + 0x10) != 0)))) {
    iVar5 = 0;
    local_18 = DAT_0804695c;
    do {
      uVar2 = FUN_080473d0(*(int *)(*local_18 + 0xc) + iVar5,param_1);
      uVar7 = uVar7 | uVar2 & 0xff;
      iVar5 = iVar5 + 0x50;
      uVar4 = uVar4 + 1;
    } while (uVar4 < *(u32 *)(*local_18 + 0x10));
  }
  if (*(char *)(*DAT_0804695c + 0x5a) == '\x01') {
    *(char *)(*DAT_0804695c + 0x5a) = '\0';
  }
  return (uVar7);
}



/* =========================================================================
 * Direccion ROM: 0x08046960 -> LevelTransition_SetTrackLoop
 * ========================================================================= */

void LevelTransition_SetTrackLoop(int param_1)

{
  *(u32 *)(param_1 + 0x48) = 1;
  return;
}



/* =========================================================================
 * Direccion ROM: 0x08046968 -> LevelTransition_StartSong
 * ========================================================================= */

u32 LevelTransition_StartSong(u32 param_1,u32 param_2)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  u32 local_24;
  u32 local_20;
  int local_1c;
  u32 local_18;
  
  piVar1 = DAT_080469b8;
  iVar3 = *DAT_080469b8;
  iVar4 = (u32)*(u8 *)(*(int *)(iVar3 + 0x2c) + 1) *
          (u32)*(u16 *)(*(int *)(iVar3 + 0x2c) + 4);
  *(u16 *)(iVar3 + 0x76) = 0;
  LevelTransition_MuteChannel(*(u32 *)(iVar3 + 0x38),iVar4 * 2);
  cVar2 = LevelTransition_ProcessTrackPattern(param_1);
  if (cVar2 == '\0') {
    LevelTransition_MuteChannel(param_2,iVar4);
  }
  else {
    iVar3 = *piVar1;
    local_24 = *(u32 *)(iVar3 + 0x38);
    local_18 = (u32)*(u16 *)(iVar3 + 0x76);
    local_20 = param_2;
    local_1c = iVar4;
    FUN_0804796c(&local_24,*(u32 *)(iVar3 + 0x68));
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x080469cc -> LevelTransition_StepSequence
 * ========================================================================= */

u32 LevelTransition_StepSequence(u8 *param_1)

{
  u32 uVar1;
  int iVar2;
  
  *(u32 *)(param_1 + 0x38) = 0;
  param_1[4] = 0;
  *(u32 *)(param_1 + 0x2c) = 0;
  *(short *)(param_1 + 0xe) = (short)DAT_08046a20;
  param_1[5] = 1;
  param_1[0x14] = 0xff;
  param_1[0xc] = 0xff;
  *param_1 = 0;
  param_1[6] = 0;
  param_1[3] = 0;
  param_1[2] = 0;
  *(u16 *)(param_1 + 0x24) = 0;
  *(u16 *)(param_1 + 0x22) = 0;
  *(u16 *)(param_1 + 0x20) = 0;
  *(u32 *)(param_1 + 0x40) = 0x80000000;
  param_1[1] = 0;
  iVar2 = *DAT_08046a24;
  if (*(int *)(iVar2 + 0x40) == 0) {
    uVar1 = LevelTransition_SetupTrack(DAT_08046a28,DAT_08046a2c,*(u16 *)(*(int *)(iVar2 + 0x2c) + 2),0);
    *(u32 *)(iVar2 + 0x40) = uVar1;
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08046a30 -> LevelTransition_DecodePattern
 * ========================================================================= */

u64 LevelTransition_DecodePattern(char *param_1,u32 *param_2)

{
  char cVar1;
  short sVar2;
  u32 uVar3;
  
  if (*(char *)((int)param_2 + 0x13) != '\0') {
    param_1[0x2c] = '\0';
    param_1[0x2d] = '\0';
    param_1[0x2e] = '\0';
    param_1[0x2f] = '\0';
  }
  if (*(char *)((int)param_2 + 0x12) != '\0') {
    sVar2 = *(short *)(param_1 + 0x24);
    if ((*(short *)(param_1 + 0x24) != 0) &&
       (*(short *)(param_1 + 0x24) = sVar2 + -1, (short)(sVar2 + -1) == 0)) {
      LevelTransition_ProcessNote(param_1,param_2,1);
    }
    if ((*(short *)(param_2 + 4) != 0) && (*(char *)((int)param_2 + 0x15) != '\0')) {
      LevelTransition_ProcessNote(param_1,param_2,0);
    }
  }
  cVar1 = param_1[0x15];
  if ((*(int *)(param_1 + 0x2c) != 0) && (cVar1 == '\0')) {
    if (param_1[0x12] == '\0') goto LAB_08046a9c;
    LevelTransition_ProcessEffect(param_1);
    cVar1 = param_1[0x12];
  }
  param_1[0x15] = cVar1 + -1;
LAB_08046a9c:
  LevelTransition_ReadCommand(param_1);
  if (*param_1 == '\0') {
    uVar3 = FUN_080470a8(param_1,param_2,*param_2,0);
    uVar3 = uVar3 & 0xff;
  }
  else {
    uVar3 = 0;
  }
  return (uVar3);
}



/* =========================================================================
 * Direccion ROM: 0x08046ac4 -> LevelTransition_ProcessNote
 * ========================================================================= */

u32 LevelTransition_ProcessNote(int param_1,int *param_2,char param_3)

{
  u8 bVar1;
  u8 *puVar2;
  u32 uVar3;
  u8 *pbVar4;
  int iVar5;
  char *pcVar6;
  u32 uVar7;
  u32 uVar8;
  u16 uVar9;
  u32 uVar10;
  
  *(u16 *)(param_1 + 0x18) = 0;
  *(u16 *)(param_1 + 0x1a) = 0;
  *(u16 *)(param_1 + 0x24) = 0;
  if (param_3 == '\0') {
    if (*(char *)((int)param_2 + 0x16) != '\0') {
      puVar2 = (u8 *)
               (*(int *)(*param_2 + 0xc) +
               (u32)*(u16 *)((short)param_2[3] * 4 + *(int *)(param_1 + 0x34)));
      *(u8 **)(param_1 + 0x30) = puVar2;
      *(u8 *)(param_1 + 3) = 0;
      *(u8 *)(param_1 + 2) = *puVar2;
      *(u8 **)(param_1 + 0x30) = puVar2 + 1;
    }
    if (*(char *)(param_1 + 2) != '\0') {return 0;
    }
    if (*(char *)(param_1 + 3) != '\0') {
      *(char *)(param_1 + 3) = *(char *)(param_1 + 3) + -1;return 0;
    }
    pbVar4 = *(u8 **)(param_1 + 0x30);
    bVar1 = *pbVar4;
    if (bVar1 == 0xff) {
      *(u8 *)(param_1 + 3) = pbVar4[1] - 1;
      *(u8 **)(param_1 + 0x30) = pbVar4 + 2;return 0;
    }
    if ((bVar1 & 0x80) == 0) {
      uVar9 = (u16)*pbVar4;
      uVar8 = (u32)pbVar4[1];
      uVar10 = (u32)pbVar4[2];
      uVar7 = (u32)pbVar4[3];
      pbVar4 = pbVar4 + 4;
    }
    else {
      uVar9 = bVar1 & 0x7f;
      if ((bVar1 & 0x7f) == 0) {
        *(u8 **)(param_1 + 0x30) = pbVar4 + 1;return 0;
      }
      if (uVar9 < 0x7a) {
        uVar8 = (u32)pbVar4[1];
        uVar7 = 0;
        uVar10 = 0;
        pbVar4 = pbVar4 + 2;
      }
      else {
        uVar9 = 0;
        uVar8 = 0;
        uVar10 = (u32)pbVar4[1];
        uVar7 = (u32)pbVar4[2];
        pbVar4 = pbVar4 + 3;
      }
    }
    *(u8 **)(param_1 + 0x30) = pbVar4;
    if ((uVar10 == 0xe) && (uVar7 >> 4 == 0xd)) {
      *(u16 *)(param_1 + 0x24) = (u16)uVar7 & 0xf;
      *(char *)(param_1 + 0x46) = (char)uVar9;
      *(char *)(param_1 + 0x47) = (char)uVar8;return 0;
    }
  }
  else {
    uVar9 = (u16)*(u8 *)(param_1 + 0x46);
    uVar8 = (u32)*(u8 *)(param_1 + 0x47);
    uVar10 = 0;
  }
  if (uVar10 != 3) {
    if (uVar9 == 1) {
      if ((*(int *)(param_1 + 0x2c) != 0) &&
         (*(char *)(*(int *)(*(int *)(param_1 + 0x2c) + 0xc) + 1) == -1)) {
        *(short *)(param_1 + 0xe) = (short)DAT_08046bc8;
        *(u16 *)(param_1 + 0x1e) = 0;
        *(u32 *)(param_1 + 0x40) = 0x80000000;
        *(u32 *)(param_1 + 0x2c) = 0;
      }
      *(u8 *)(param_1 + 0x17) = 1;
    }
    else if (1 < uVar9) {
      *(u16 *)(param_1 + 0x44) = (uVar9 - 2) * 0x20;
      *(u8 *)(param_1 + 0x17) = 0;
    }
  }
  if (uVar8 != 0) {
    pcVar6 = *(char **)(uVar8 * 4 + *(int *)(*param_2 + 0x10));
    *(char **)(param_1 + 0x2c) = pcVar6;
    *(u16 *)(param_1 + 0x28) = 0;
    *(u16 *)(param_1 + 0x2a) = 0;
    *(char *)(param_1 + 9) = pcVar6[8];
    *(u16 *)(param_1 + 0x26) = 0;
    *(u8 *)(param_1 + 0x15) = 0;
    *(u8 *)(param_1 + 0x16) = 0;
    *(u8 *)(param_1 + 0x14) = 0xff;
    *(u8 *)(param_1 + 0x17) = 0;
    *(u16 *)(param_1 + 0x22) = 0;
    *(u16 *)(param_1 + 0x20) = 0;
    *(char *)(param_1 + 0x12) = pcVar6[0x10];
    if (*pcVar6 == '\0') {
      iVar5 = *(int *)(*(int *)(*DAT_08046c48 + 4) + 0x34);
      if ((iVar5 != 0) && (-1 < *(char *)(param_1 + 0xd))) {
        *(char *)(*(char *)(param_1 + 0xd) * 4 + iVar5) = (char)uVar8;
      }
    }
    else {
      *(u32 *)(param_1 + 0x2c) = 0;
    }
  }
  if (0xe < uVar10 - 1) {return 0;
  }
                    uVar3 = (**(code **)((uVar10 - 1) * 4 + DAT_08046c4c))();
  return uVar3;
}



/* =========================================================================
 * Direccion ROM: 0x08046cfc -> LevelTransition_ProcessEffect
 * ========================================================================= */

u32 LevelTransition_ProcessEffect(int param_1)

{
  u32 uVar1;
  code *UNRECOVERED_JUMPTABLE;
  u32 uVar2;
  int iVar3;
  int iVar4;
  u32 uVar5;
  u8 *pbVar6;
  
  iVar4 = *(int *)(param_1 + 0x2c);
  if (*(u16 *)(param_1 + 0x26) < (u16)*(u8 *)(iVar4 + 0x11)) {
    pbVar6 = (u8 *)(*(int *)(iVar4 + 0x14) + (u32)*(u16 *)(param_1 + 0x26) * 8);
    *(u16 *)(param_1 + 0x26) = *(u16 *)(param_1 + 0x26) + 1;
    if (*pbVar6 != 0) {
      *(u16 *)(param_1 + 0xe) = (*pbVar6 - 2) * 0x20;
      *(u8 *)(param_1 + 0x13) = pbVar6[1];
      if (pbVar6[2] != 0) {
        *(u8 *)(param_1 + 4) = pbVar6[2] - 1;
        iVar4 = iVar4 + (u32)*(u8 *)(param_1 + 4) * 0x18 + 0x18;
        *(u32 *)(param_1 + 0x38) = 0;
        *(u8 *)(param_1 + 5) = 1;
        *(u8 *)(param_1 + 0xb) = 0xff;
        *(u8 *)(param_1 + 6) = 0;
        if ((((*(char *)(iVar4 + 2) == '\0') || (*(int *)(iVar4 + 0xc) <= *(int *)(iVar4 + 8))) ||
            (*(int *)(iVar4 + 0x10) < 1)) ||
           ((*(short *)(iVar4 + 0x16) == 0 || (*(short *)(iVar4 + 0x14) == 0)))) {
          *(int *)(param_1 + 0x38) = *(int *)(iVar4 + 4) << 0xb;
        }
        else {
          *(u8 *)(param_1 + 6) = 1;
          iVar3 = *(int *)(iVar4 + 4);
          *(int *)(param_1 + 0x3c) = iVar3;
          *(int *)(param_1 + 0x38) = iVar3 << 0xb;
          *(char *)(param_1 + 8) = (char)*(u16 *)(iVar4 + 0x16);
          *(u8 *)(param_1 + 7) = 1;
          if (*(int *)(iVar4 + 0xc) < iVar3 + *(int *)(iVar4 + 0x10)) {
            *(u8 *)(param_1 + 7) = 0xff;
          }
        }
      }
    }
    *(u16 *)(param_1 + 0x1c) = 0;
    *(u16 *)(param_1 + 0x1e) = 0;
    uVar5 = 0;
    do {
      uVar1 = (u32)(*(u16 *)(pbVar6 + uVar5 * 2 + 4) >> 8);
      if (uVar1 != 0) {
        uVar1 = uVar1 - 1;
        if (uVar1 < 0xf) {
          UNRECOVERED_JUMPTABLE = *(code **)(uVar1 * 4 + DAT_08046dd8);
                    uVar2 = (*UNRECOVERED_JUMPTABLE)
                            (UNRECOVERED_JUMPTABLE,DAT_08046dd8,
                             *(u16 *)(pbVar6 + uVar5 * 2 + 4) & 0xff);
          return uVar2;
        }
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < 2);
  }
  else {
    *(u8 *)(param_1 + 0x12) = 0;
    if (*(short *)(param_1 + 0xe) == DAT_08046d24) {
      *(u32 *)(param_1 + 0x40) = 0x80000000;
    }
  }return 0;
}



/* =========================================================================
 * Direccion ROM: 0x08046e68 -> LevelTransition_ReadVarLen
 * ========================================================================= */

u64 LevelTransition_ReadVarLen(int param_1,u8 *param_2,u16 *param_3)

{
  u16 uVar1;
  u8 *pbVar2;
  int iVar3;
  u32 uVar4;
  
  uVar1 = *param_3;
  *param_3 = uVar1 + 1;
  uVar4 = (u32)uVar1;
  if (((param_2[1] != 0xff) && (*(char *)(param_1 + 0x17) == '\0')) &&
     (uVar4 == *(u16 *)(param_2 + (u32)param_2[1] * 8 + 4))) {
    *param_3 = uVar1;
  }
  iVar3 = *param_2 - 1;
  if (*(u16 *)(param_2 + iVar3 * 8 + 4) <= uVar4) {
    if ((param_2[iVar3 * 8 + 8] == 0) && ((param_2[3] == 0xff || ((int)(u32)param_2[3] < iVar3))))
    {
      *(short *)(param_1 + 0xe) = (short)DAT_08046f20;
      *(u16 *)(param_1 + 0x1e) = 0;
      *(u32 *)(param_1 + 0x40) = 0x80000000;
    }
    *param_3 = uVar1;
  }
  if (((*(char *)(param_1 + 0x17) == '\0') && (param_2[2] != 0xff)) &&
     ((param_2[3] != 0xff && (uVar4 == *(u16 *)(param_2 + (u32)param_2[3] * 8 + 4))))) {
    *param_3 = *(u16 *)(param_2 + (u32)param_2[2] * 8 + 4);
  }
  iVar3 = 0;
  uVar1 = *(u16 *)(param_2 + 4);
  pbVar2 = param_2;
  while (uVar1 < uVar4) {
    iVar3 = iVar3 + 1;
    uVar1 = *(u16 *)(pbVar2 + 0xc);
    pbVar2 = pbVar2 + 8;
  }
  if (uVar4 == *(u16 *)(param_2 + iVar3 * 8 + 4)) {
    uVar4 = (u32)param_2[iVar3 * 8 + 8];
  }
  else {
    uVar4 = ((int)((int)*(short *)(param_2 + iVar3 * 8 + 6) *
                  (uVar4 - *(u16 *)(param_2 + (iVar3 + -1) * 8 + 4))) >> 8) +
            (u32)param_2[(iVar3 + -1) * 8 + 8] & 0xff;
  }
  return (uVar4);
}



/* =========================================================================
 * Direccion ROM: 0x08046f2c -> LevelTransition_ReadCommand
 * ========================================================================= */

u32 LevelTransition_ReadCommand(int param_1)

{
  u8 bVar1;
  short sVar2;
  u8 uVar3;
  u16 uVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  int iVar8;
  short *psVar9;
  int iVar10;
  
  if (*(int *)(param_1 + 0x2c) == 0) goto LAB_08047026;
  uVar3 = LevelTransition_ReadVarLen(param_1,*(u32 *)(*(int *)(param_1 + 0x2c) + 0xc),param_1 + 0x28);
  *(u8 *)(param_1 + 10) = uVar3;
  bVar1 = *(u8 *)(*(int *)(param_1 + 0x2c) + 9);
  uVar4 = (u16)bVar1;
  if (bVar1 != 0) {
    if (*(char *)(param_1 + 9) < '\x01') {
      *(u16 *)(param_1 + 0x2a) =
           *(short *)(param_1 + 0x2a) + (u16)*(u8 *)(*(int *)(param_1 + 0x2c) + 10) & 0x3f;
    }
    else {
      *(char *)(param_1 + 9) = *(char *)(param_1 + 9) + -1;
    }
    uVar4 = (u16)((int)*(char *)((u32)*(u16 *)(param_1 + 0x2a) + DAT_08046fe4) *
                     (u32)*(u8 *)(*(int *)(param_1 + 0x2c) + 9) >> 8);
  }
  *(u16 *)(param_1 + 0x10) = uVar4;
  if ((*(char *)(param_1 + 6) == '\0') ||
     (iVar5 = *(u8 *)(param_1 + 8) - 1, *(char *)(param_1 + 8) = (char)iVar5,
     0 < iVar5 * 0x1000000)) goto LAB_08047026;
  iVar10 = *(int *)(param_1 + 0x3c);
  iVar5 = *(int *)(param_1 + 0x2c);
  uVar6 = (u32)*(u8 *)(param_1 + 4);
  *(char *)(param_1 + 8) = (char)*(u16 *)(iVar5 + uVar6 * 0x18 + 0x2e);
  if (*(char *)(param_1 + 7) < '\x01') {
    iVar8 = iVar10 - (u32)*(u16 *)(iVar5 + uVar6 * 0x18 + 0x2c);
    *(int *)(param_1 + 0x3c) = iVar8;
    iVar7 = (u32)*(u8 *)(param_1 + 4) * 0x18;
    if (iVar8 < *(int *)(iVar5 + 0x20 + iVar7)) {
      *(u32 *)(param_1 + 0x3c) = iVar8 + (u32)*(u16 *)(iVar5 + iVar7 + 0x2c) * 2;
      uVar3 = 1;
      goto LAB_08047016;
    }
  }
  else {
    iVar8 = iVar10 + (u32)*(u16 *)(iVar5 + uVar6 * 0x18 + 0x2c);
    *(int *)(param_1 + 0x3c) = iVar8;
    iVar7 = uVar6 * 0x18;
    if (*(int *)(iVar5 + 0x24 + iVar7) < iVar8 + *(int *)(iVar5 + 0x28 + iVar7)) {
      *(u32 *)(param_1 + 0x3c) = iVar8 + (u32)*(u16 *)(iVar5 + iVar7 + 0x2c) * -2;
      uVar3 = 0xff;
LAB_08047016:
      *(u8 *)(param_1 + 7) = uVar3;
    }
  }
  *(int *)(param_1 + 0x38) =
       *(int *)(param_1 + 0x38) + iVar10 * -0x800 + *(int *)(param_1 + 0x3c) * 0x800;
LAB_08047026:
  iVar5 = (int)*(short *)(param_1 + 0x18) + (u32)*(u8 *)(param_1 + 0x14);
  if (0xff < iVar5) {
    iVar5 = 0xff;
  }
  if (iVar5 < 0) {
    iVar5 = 0;
  }
  *(char *)(param_1 + 0x14) = (char)iVar5;
  iVar5 = (int)*(short *)(param_1 + 0x1c) + (u32)*(u8 *)(param_1 + 0xb);
  if (0xff < iVar5) {
    iVar5 = 0xff;
  }
  if (iVar5 < 0) {
    iVar5 = 0;
  }
  *(char *)(param_1 + 0xb) = (char)iVar5;
  psVar9 = (short *)(param_1 + 0x44);
  *psVar9 = *(short *)(param_1 + 0x1a) + *psVar9;
  *(short *)(param_1 + 0xe) = *(short *)(param_1 + 0x1e) + *(short *)(param_1 + 0xe);
  if ((*(short *)(param_1 + 0x22) != 0) &&
     (sVar2 = *psVar9, *psVar9 = *(short *)(param_1 + 0x22) + *psVar9,
     ((int)*(short *)(param_1 + 0x20) - (int)sVar2 & 0x80000000U) !=
     ((int)*(short *)(param_1 + 0x20) - (int)*psVar9 & 0x80000000U))) {
    *(u16 *)(param_1 + 0x22) = 0;
    *psVar9 = *(short *)(param_1 + 0x20);
    *(u16 *)(param_1 + 0x20) = 0;
  }return 0;
}


