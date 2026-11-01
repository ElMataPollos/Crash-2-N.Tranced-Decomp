/*
 * src/game/ui/intro_cutscenes.c
 *
 * Cinematicas de Apertura (Aku Aku y Uka Uka), sincronizacion de dialogos,
 * entidades flotantes y emisores de efectos afines.
 * Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Rango ROM: 0x0801cee8 - 0x0801ff2c (36 funciones).
 */

#include "game/ui/intro.h"
#include "gba/io_reg.h"

/* Declaraciones de simbolos y punteros externos */
extern void *gLevelState;
extern void *gSoundContext;
extern void *gSpritePackage;
extern void *gPlayerEntity;
extern void *gEntityContext;
extern void *gAnimQueue;

/* Literales de datos en ROM */
extern void *DAT_0801cff8[];
extern void *DAT_0801cffc[];
extern void *DAT_0801d000[];
extern void *DAT_0801d004[];
extern void *DAT_0801d008[];
extern void *DAT_0801d044[];
extern void *DAT_0801d1e0[];
extern void *DAT_0801d1e4[];
extern void *DAT_0801d1e8[];
extern void *DAT_0801d68c[];
extern void *DAT_0801d690[];
extern void *DAT_0801d694[];
extern void *DAT_0801d698[];
extern void *DAT_0801d69c[];
extern void *DAT_0801d7bc[];
extern void *DAT_0801d7c0[];
extern void *DAT_0801d7c4[];
extern void *DAT_0801d7c8[];
extern void *DAT_0801d7cc[];
extern void *DAT_0801d8b8[];
extern void *DAT_0801d8bc[];
extern void *DAT_0801d8c0[];
extern void *DAT_0801d8c4[];
extern void *DAT_0801d8c8[];
extern void *DAT_0801d9b4[];
extern void *DAT_0801d9b8[];
extern void *DAT_0801d9bc[];
extern void *DAT_0801d9c0[];
extern void *DAT_0801d9c4[];
extern void *DAT_0801dadc[];
extern void *DAT_0801dae0[];
extern void *DAT_0801dae4[];
extern void *DAT_0801dae8[];
extern void *DAT_0801daec[];
extern void *DAT_0801dc40[];
extern void *DAT_0801dc44[];
extern void *DAT_0801dc48[];
extern void *DAT_0801dc4c[];
extern void *DAT_0801dc50[];
extern void *DAT_0801df9c[];
extern void *DAT_0801dfa0[];
extern void *DAT_0801dfa4[];
extern void *DAT_0801dfa8[];
extern void *DAT_0801dfac[];
extern void *DAT_0801dfb0[];
extern void *DAT_0801e0b4[];
extern void *DAT_0801e0b8[];
extern void *DAT_0801e0bc[];
extern void *DAT_0801e0c0[];
extern void *DAT_0801e0c4[];
extern void *DAT_0801e198[];
extern void *DAT_0801e19c[];
extern void *DAT_0801e1a0[];
extern void *DAT_0801e1a4[];
extern void *DAT_0801e1a8[];
extern void *DAT_0801e2e0[];
extern void *DAT_0801e2e4[];
extern void *DAT_0801e2e8[];
extern void *DAT_0801e2ec[];
extern void *DAT_0801e2f0[];
extern void *DAT_0801e3f4[];
extern void *DAT_0801e3f8[];
extern void *DAT_0801e3fc[];
extern void *DAT_0801e400[];
extern void *DAT_0801e404[];
extern void *DAT_0801e4e8[];
extern void *DAT_0801e4ec[];
extern void *DAT_0801e4f0[];
extern void *DAT_0801e4f4[];
extern void *DAT_0801e4f8[];
extern void *DAT_0801e758[];
extern void *DAT_0801e75c[];
extern void *DAT_0801e760[];
extern void *DAT_0801e764[];
extern void *DAT_0801e768[];
extern void *DAT_0801e76c[];
extern void *DAT_0801e770[];
extern void *DAT_0801e774[];
extern void *DAT_0801e7bc[];
extern void *DAT_0801e7c0[];
extern void *DAT_0801e8cc[];
extern void *DAT_0801e8d0[];
extern void *DAT_0801e8d4[];
extern void *DAT_0801e8d8[];
extern void *DAT_0801e8dc[];
extern void *DAT_0801e8e0[];
extern void *DAT_0801e998[];
extern void *DAT_0801e99c[];
extern void *DAT_0801e9a0[];
extern void *DAT_0801e9a4[];
extern void *DAT_0801e9a8[];
extern void *DAT_0801e9ac[];
extern void *DAT_0801ebb8[];
extern void *DAT_0801ebbc[];
extern void *DAT_0801ebc0[];
extern void *DAT_0801ebc4[];
extern void *DAT_0801ecf8[];
extern void *DAT_0801ecfc[];
extern void *DAT_0801ed00[];
extern void *DAT_0801ed04[];
extern void *DAT_0801ee00[];
extern void *DAT_0801ee04[];
extern void *DAT_0801ee08[];
extern void *DAT_0801ee0c[];
extern void *DAT_0801ef10[];
extern void *DAT_0801ef14[];
extern void *DAT_0801ef18[];
extern void *DAT_0801ef1c[];
extern void *DAT_0801ef20[];
extern void *DAT_0801eff8[];
extern void *DAT_0801effc[];
extern void *DAT_0801f000[];
extern void *DAT_0801f004[];
extern void *DAT_0801f0f4[];
extern void *DAT_0801f0f8[];
extern void *DAT_0801f0fc[];
extern void *DAT_0801f100[];
extern void *DAT_0801f104[];
extern void *DAT_0801f250[];
extern void *DAT_0801f254[];
extern void *DAT_0801f258[];
extern void *DAT_0801f25c[];
extern void *DAT_0801f260[];
extern void *DAT_0801f350[];
extern void *DAT_0801f354[];
extern void *DAT_0801f358[];
extern void *DAT_0801f35c[];
extern void *DAT_0801f360[];
extern void *DAT_0801f458[];
extern void *DAT_0801f45c[];
extern void *DAT_0801f460[];
extern void *DAT_0801f464[];
extern void *DAT_0801f468[];
extern void *DAT_0801f46c[];
extern void *DAT_0801f514[];
extern void *DAT_0801f518[];
extern void *DAT_0801f51c[];
extern void *DAT_0801f708[];
extern void *DAT_0801f70c[];
extern void *DAT_0801f710[];
extern void *DAT_0801f714[];
extern void *DAT_0801f7f4[];
extern void *DAT_0801f7f8[];
extern void *DAT_0801f7fc[];
extern void *DAT_0801f800[];
extern void *DAT_0801f804[];
extern void *DAT_0801f8cc[];
extern void *DAT_0801f8d0[];
extern void *DAT_0801f8d4[];
extern void *DAT_0801f8d8[];
extern void *DAT_0801f8dc[];
extern void *DAT_0801f98c[];
extern void *DAT_0801f990[];
extern void *DAT_0801f994[];
extern void *DAT_0801f998[];
extern void *DAT_0801fb78[];
extern void *DAT_0801fb7c[];
extern void *DAT_0801fb80[];
extern void *DAT_0801fc60[];
extern void *DAT_0801fc64[];
extern void *DAT_0801fc68[];
extern void *DAT_0801fd44[];
extern void *DAT_0801fd48[];
extern void *DAT_0801fd4c[];
extern void *DAT_0801fe5c[];
extern void *DAT_0801fe60[];
extern void *DAT_0801fe64[];
extern void *DAT_0801ff1c[];
extern void *DAT_0801ff20[];
extern void *DAT_0801ff24[];
extern void *DAT_0801ff28[];
extern void *DAT_08020024[];
extern void *DAT_08020028[];
extern void *DAT_0802002c[];
extern void *DAT_08020030[];

/* Funciones externas del motor y subsistemas */
extern s32  MagmaSphere_GetLevelId(void *ctx);
extern u8   MagmaSphere_GetFlagA4(void *ctx);
extern void MagmaSphere_SetTargetCoords(void *ctx, void *coords);
extern s32  MagmaSphere_SaveGameState(void *ctx);
extern void MagmaSphere_SetArenaContext(void *ctx);
extern void *MagmaSphere_GetCurrentLevelRecord(void *ctx);

extern void *SpriteObj_Create_60(void *p1, u32 x, u32 y, u32 p4);
extern void *SpriteObj_GetFrame(void *pkg, s32 frameId);
extern void SpriteObj_SetHitbox(void *obj, s32 w, s32 h);
extern void SpriteObj_SetVisible(void *obj);

extern void *SpriteEntity_Create_80(u32 p1, u32 x, u32 y, u32 p4);
extern void *Entity_Create_28(u32 p1, u32 x, u32 y, u32 p4);
extern void AnimQueue_PushEntity(void *queue, void *entity);
extern void Sprite_ResetStepTimer(void *obj);
extern void Sprite_ResetFrame(void *obj);
extern void Sprite_SetAnimDone(void *obj, s32 done);

extern void *RocketTug_Create(u32 p1, u32 x, u32 y, u32 p4);
extern void *RocketTugAsteroid_Init(u32 p1, u32 x, u32 y);
extern void *RocketTugLaser_Init(u32 p1, u32 x, u32 y, u32 p4);
extern void RocketTug_InitVtable(void *obj);

extern void *SubmarineEmitter_Create(void *mem, u32 p2, u32 p3, u32 p4, u32 p5);
extern void *SubmarineTorpedo_Create(void *mem, u32 p2, u32 p3, u32 p4, u32 p5);
extern void *SubmarineAux_Create(void);
extern void SubmarineTorpedo_CalculateVelocity(void *torpedo, u32 p2, s32 p3);
extern void SubmarineTorpedo_Update(void *torpedo, s32 p2, s32 p3);

extern void *BgMatrix_Construct(void);
extern void BgMatrix_StepTransform(void *matrix);
extern void BgMatrix_Init(void);

extern void *DynEntity_SpawnRelative(void *p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, void *p7);
extern void DynEntity_Alloc(void *p1, void *p2);

extern void Carpet_Init(void *p1, void *p2, s32 p3, s32 p4);
extern void Carpet_ResetState(void *p1);

extern void *OperatorNew(u32 size);
extern void OperatorDelete(void *ptr);

/* 0x0801cee8 */
IntroCutscene_SpawnAkuAkuActor(u16 param_1,u32 param_2,u32 param_3,u16 param_4)

{
  int iVar1;
  u32 uVar2;
  int iVar3;
    u32 local_28;
  u32 local_24;
  
  param_2 = param_2 & 0xffff;
  param_3 = param_3 & 0xffff;
  if (*(char *)(*DAT_0801cff8 + 0xa8) == '\0') {
    iVar1 = MagmaSphere_GetLevelId(*DAT_0801cffc);
    if (iVar1 != 0) {
      iVar1 = SpriteObj_Create_60(DAT_0801d000,param_2,param_3,param_4);
      uVar2 = SpriteObj_GetFrame(*DAT_0801d004,0x27);
      *(u32 *)(iVar1 + 0x2c) = uVar2;
      *(u8 *)(iVar1 + 0x40) = 3;
      Sprite_ResetStepTimer(iVar1);
      Sprite_ResetFrame(iVar1);
      Sprite_SetAnimDone(iVar1,0);
      *(u8 *)(iVar1 + 10) = 0;
      AnimQueue_PushEntity(*DAT_0801d008,iVar1);
      *(u8 *)(iVar1 + 0x18) = *(u8 *)(iVar1 + 0x18) & 0xfb;
    }
    iVar1 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4);
    OperatorNew(0x10);
    iVar3 = IntroLogos_InitAuxMatrix();
    uVar2 = SpriteObj_GetFrame(*DAT_0801d004,0x27);
    *(u32 *)(iVar1 + 0x2c) = uVar2;
    *(u8 *)(iVar1 + 0x40) = 2;
    Sprite_ResetStepTimer(iVar1);
    Sprite_ResetFrame(iVar1);
    Sprite_SetAnimDone(iVar1,0);
    *(u8 *)(iVar1 + 0x18) = *(u8 *)(iVar1 + 0x18) & 0x7b;
    *(u8 *)(iVar1 + 10) = 0x14;
    *(int *)(iVar1 + 100) = iVar3;
    if (iVar3 != 0) {
      ((void (*)(void *, u32))(
                   *(u32 *))((void *)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 0x20)), (u32)(iVar1))(*(int *)(iVar3 + 0xc) + 0x24));
    }
    AnimQueue_PushEntity(*DAT_0801d008,iVar1);
    local_28 = param_2;
    local_24 = param_3;
    MagmaSphere_SetTargetCoords(*DAT_0801cffc,&local_28);
  }
  else {
    iVar1 = Entity_Create_28(param_1,param_2,param_3,param_4);
    SpriteObj_SetHitbox(iVar1,0x28,0x28);
    *(u8 *)(iVar1 + 10) = 0x15;
    AnimQueue_PushEntity(*DAT_0801d044,iVar1);
  }
  return 0;
}


/* 0x0801d120 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  int iVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
    
  iVar1 = RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  iVar2 = *(int *)(*(int *)*DAT_0801d1e0 + 0xc) +
          (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801d1e0 + 8));
  *(u32 *)(iVar1 + 0xa8) = 8;
  uVar3 = OperatorNew(0x28);
  iVar4 = SubmarineEmitter_Create
                    (uVar3,*(u32 *)(iVar2 + 8),*(u32 *)(iVar2 + 0xc),param_2,param_3);
  *(int *)(iVar1 + 100) = iVar4;
  if (iVar4 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20)), (u32)(iVar1))(*(int *)(iVar4 + 0xc) + 0x24));
  }
  SubmarineTorpedo_CalculateVelocity
            (iVar4,*(u32 *)(iVar2 + 0x14),*(int *)(iVar2 + 0x18) << 8);
  uVar3 = SpriteObj_GetFrame(*DAT_0801d1e4,0x1f);
  *(u32 *)(iVar1 + 0x2c) = uVar3;
  *(u8 *)(iVar1 + 0x40) = 7;
  Sprite_ResetStepTimer(iVar1);
  Sprite_ResetFrame(iVar1);
  Sprite_SetAnimDone(iVar1,0);
  AnimQueue_PushEntity(*DAT_0801d1e8,iVar1);
  return 0;
}


/* 0x0801d56c */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u16 uVar2;
  u32 *puVar3;
  u8 bVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u8 *pbVar8;
  u8 *pbVar9;
  int iVar10;
    
  iVar5 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar6 = SpriteObj_GetFrame(*DAT_0801d68c,4);
  *(u32 *)(iVar5 + 0x2c) = uVar6;
  OperatorNew(0x204);
  iVar7 = BgMatrix_Construct();
  *(u32 *)(iVar7 + 0x1d0) = DAT_0801d690;
  *(u32 *)(iVar7 + 0x1cc) = DAT_0801d694;
  *(int *)(iVar5 + 100) = iVar7;
  if (iVar7 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 0x20)), (u32)(iVar5))(*(int *)(iVar7 + 0xc) + 0x24));
  }
  *(u8 *)(iVar5 + 10) = 1;
  *(u8 *)(iVar5 + 0x18) = *(u8 *)(iVar5 + 0x18) & 0x7f;
  puVar3 = DAT_0801d698;
  iVar10 = (param_4 & 0xffff) * 2;
  pbVar8 = (u8 *)(*(int *)(*(int *)*DAT_0801d698 + 0xc) +
                   (u32)*(u16 *)(iVar10 + *(int *)(*(int *)*DAT_0801d698 + 8)));
  pbVar9 = (u8 *)(iVar5 + 0x34);
  bVar4 = (*pbVar8 >> 1 & 1) << 4;
  bVar1 = *pbVar9;
  *pbVar9 = bVar1 & 0xef | bVar4;
  *pbVar9 = bVar1 & 0xcf | bVar4 | (*pbVar8 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801d69c,iVar5);
  uVar2 = *(u16 *)(iVar10 + *(int *)(*(int *)*puVar3 + 8));
  iVar10 = *(int *)(*(int *)*puVar3 + 0xc);
  *(u8 *)(iVar5 + 0x40) = 0;
  Sprite_ResetStepTimer(iVar5);
  Sprite_ResetFrame(iVar5);
  Sprite_SetAnimDone(iVar5,0);
  *(u8 *)(iVar5 + 10) = 8;
  *(int *)(iVar7 + 0x198) = *(int *)(iVar10 + (u32)uVar2 + 4) << 8;
  *(u32 *)(iVar7 + 0x19c) = 0;
  BgMatrix_StepTransform(iVar7);
  return 0;
}


/* 0x0801d6a0 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u16 uVar2;
  u32 *puVar3;
  u8 bVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u8 *pbVar8;
  u8 *pbVar9;
  int iVar10;
    
  iVar5 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar6 = SpriteObj_GetFrame(*DAT_0801d7bc,5);
  *(u32 *)(iVar5 + 0x2c) = uVar6;
  OperatorNew(0x204);
  iVar7 = BgMatrix_Construct();
  *(u32 *)(iVar7 + 0x1d0) = DAT_0801d7c0;
  *(u32 *)(iVar7 + 0x1cc) = DAT_0801d7c4;
  *(int *)(iVar5 + 100) = iVar7;
  if (iVar7 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 0x20)), (u32)(iVar5))(*(int *)(iVar7 + 0xc) + 0x24));
  }
  *(u8 *)(iVar5 + 10) = 1;
  *(u8 *)(iVar5 + 0x18) = *(u8 *)(iVar5 + 0x18) & 0x7f;
  puVar3 = DAT_0801d7c8;
  iVar10 = (param_4 & 0xffff) * 2;
  pbVar8 = (u8 *)(*(int *)(*(int *)*DAT_0801d7c8 + 0xc) +
                   (u32)*(u16 *)(iVar10 + *(int *)(*(int *)*DAT_0801d7c8 + 8)));
  pbVar9 = (u8 *)(iVar5 + 0x34);
  bVar4 = (*pbVar8 >> 1 & 1) << 4;
  bVar1 = *pbVar9;
  *pbVar9 = bVar1 & 0xef | bVar4;
  *pbVar9 = bVar1 & 0xcf | bVar4 | (*pbVar8 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801d7cc,iVar5);
  uVar2 = *(u16 *)(iVar10 + *(int *)(*(int *)*puVar3 + 8));
  iVar10 = *(int *)(*(int *)*puVar3 + 0xc);
  *(u8 *)(iVar5 + 0x40) = 0;
  Sprite_ResetStepTimer(iVar5);
  Sprite_ResetFrame(iVar5);
  Sprite_SetAnimDone(iVar5,0);
  *(int *)(iVar7 + 0x198) = *(int *)(iVar10 + (u32)uVar2 + 4) << 8;
  *(u32 *)(iVar7 + 0x19c) = 0;
  BgMatrix_StepTransform(iVar7);
  return 0;
}


/* 0x0801d7d0 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801d8b8,7);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801d8bc;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801d8c0;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801d8c4 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801d8c4 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801d8c8,iVar3);
  *(u8 *)(iVar3 + 0x40) = 0;
  Sprite_ResetStepTimer(iVar3);
  Sprite_ResetFrame(iVar3);
  Sprite_SetAnimDone(iVar3,0);
  BgMatrix_StepTransform(iVar5);
  return 0;
}


/* 0x0801d8cc */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801d9b4,6);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801d9b8;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801d9bc;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801d9c0 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801d9c0 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801d9c4,iVar3);
  *(u8 *)(iVar3 + 0x40) = 4;
  Sprite_ResetStepTimer(iVar3);
  Sprite_ResetFrame(iVar3);
  Sprite_SetAnimDone(iVar3,0);
  *(u32 *)(iVar5 + 0x1b8) = 0xc800;
  BgMatrix_StepTransform(iVar5);
  return 0;
}


/* 0x0801d9c8 */
IntroCutscene_StepDialogueActor5(u32 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  u8 *pbVar7;
  u8 *pbVar8;
    
  param_4 = param_4 & 0xffff;
  iVar4 = RocketTugAsteroid_Init(param_1 & 0xffff,param_2,param_3,param_4);
  uVar5 = SpriteObj_GetFrame(*DAT_0801dadc,6);
  *(u32 *)(iVar4 + 0x2c) = uVar5;
  OperatorNew(0x204);
  iVar6 = BgMatrix_Construct();
  *(u32 *)(iVar6 + 0x1d0) = DAT_0801dae0;
  *(u32 *)(iVar6 + 0x1cc) = DAT_0801dae4;
  *(int *)(iVar4 + 100) = iVar6;
  if (iVar6 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(*(short *)(*(int *)(iVar6 + 0xc) + 0x20) + iVar6), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
  }
  *(u8 *)(iVar4 + 10) = 1;
  *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
  puVar2 = DAT_0801dae8;
  pbVar7 = (u8 *)(*(int *)(*(int *)*DAT_0801dae8 + 0xc) +
                   (u32)*(u16 *)(param_4 * 2 + *(int *)(*(int *)*DAT_0801dae8 + 8)));
  pbVar8 = (u8 *)(iVar4 + 0x34);
  bVar3 = (*pbVar7 >> 1 & 1) << 4;
  bVar1 = *pbVar8;
  *pbVar8 = bVar1 & 0xef | bVar3;
  *pbVar8 = bVar1 & 0xcf | bVar3 | (*pbVar7 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801daec,iVar4);
  *(u8 *)(iVar4 + 0x40) = 1;
  Sprite_ResetStepTimer(iVar4);
  Sprite_ResetFrame(iVar4);
  Sprite_SetAnimDone(iVar4,0);
  if ((*(u8 *)(*(int *)(*(int *)*puVar2 + 0xc) +
                (u32)*(u16 *)(param_4 * 2 + *(int *)(*(int *)*puVar2 + 8))) & 8) == 0) {
    uVar5 = 0x19000;
  }
  else {
    IntroCutscene_StepDialogueActor4(param_1,param_2,param_3,param_4);
    uVar5 = 0xc800;
  }
  *(u32 *)(iVar6 + 0x1b8) = uVar5;
  *(u32 *)(iVar6 + 0x198) = 0;
  *(u32 *)(iVar6 + 0x19c) = 0xa00;
  BgMatrix_StepTransform(iVar6);
  return 0;
}


/* 0x0801db34 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
  code *UNRECOVERED_JUMPTABLE;
  
  piVar3 = (int *)RocketTugAsteroid_Init(param_1,param_2,param_3);
  iVar4 = SpriteObj_GetFrame(*DAT_0801dc40,8);
  piVar3[0xb] = iVar4;
  OperatorNew(0x204);
  iVar4 = BgMatrix_Construct();
  *(u32 *)(iVar4 + 0x1d0) = DAT_0801dc44;
  *(u32 *)(iVar4 + 0x1cc) = DAT_0801dc48;
  piVar3[0x19] = iVar4;
  if (iVar4 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20)), (u32)(piVar3))(*(int *)(iVar4 + 0xc) + 0x24));
  }
  *(u8 *)((int)piVar3 + 10) = 1;
  *(u8 *)(piVar3 + 6) = *(u8 *)(piVar3 + 6) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801dc4c + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801dc4c + 8)));
  pbVar7 = (u8 *)(piVar3 + 0xd);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801dc50,piVar3);
  *(u8 *)(piVar3 + 0x10) = 0;
  Sprite_ResetStepTimer(piVar3);
  Sprite_ResetFrame(piVar3);
  Sprite_SetAnimDone(piVar3,0);
  *(u32 *)(iVar4 + 0x1b8) = 0x9600;
  *(u32 *)(iVar4 + 0x1bc) = 0x5000;
  BgMatrix_StepTransform(iVar4);
  if ((int)((u32)*pbVar7 * 0x8000000) < 0) {
    iVar5 = piVar3[1];
    iVar4 = (*piVar3 >> 8) + 0x32;
  }
  else {
    iVar5 = piVar3[1];
    iVar4 = (*piVar3 >> 8) + -0x32;
  }
  *piVar3 = iVar4 << 8;
  piVar3[1] = ((iVar5 >> 8) + -0x1e) * 0x100;
                    /* WARNING: Could not recover jumptable at 0x0801dc70. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


/* 0x0801de98 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  u8 *pbVar7;
  u8 *pbVar8;
  int iVar9;
    
  iVar4 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar5 = SpriteObj_GetFrame(*DAT_0801df9c,10);
  *(u32 *)(iVar4 + 0x2c) = uVar5;
  OperatorNew(0x204);
  iVar6 = BgMatrix_Construct();
  *(u32 *)(iVar6 + 0x1d0) = DAT_0801dfa0;
  *(u32 *)(iVar6 + 0x1cc) = DAT_0801dfa4;
  *(int *)(iVar4 + 100) = iVar6;
  if (iVar6 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
  }
  *(u8 *)(iVar4 + 10) = 1;
  *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
  puVar2 = DAT_0801dfa8;
  iVar9 = (param_4 & 0xffff) * 2;
  pbVar7 = (u8 *)(*(int *)(*(int *)*DAT_0801dfa8 + 0xc) +
                   (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*DAT_0801dfa8 + 8)));
  pbVar8 = (u8 *)(iVar4 + 0x34);
  bVar3 = (*pbVar7 >> 1 & 1) << 4;
  bVar1 = *pbVar8;
  *pbVar8 = bVar1 & 0xef | bVar3;
  *pbVar8 = bVar1 & 0xcf | bVar3 | (*pbVar7 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801dfac,iVar4);
  pbVar7 = (u8 *)(*(int *)(*(int *)*puVar2 + 0xc) +
                   (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*puVar2 + 8)));
  BgMatrix_StepTransform(iVar6);
  iVar6 = *(int *)(pbVar7 + 4);
  if (iVar6 != 0) {
    *(int *)(iVar4 + 0x10) = iVar6;
    DynEntity_Alloc(*DAT_0801dfb0,iVar4);
  }
  if ((*pbVar7 & 8) != 0) {
    *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) | 0x10;
  }
  return 0;
}


/* 0x0801dfb4 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  u8 *pbVar7;
  u8 *pbVar8;
  int iVar9;
    
  iVar4 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar5 = SpriteObj_GetFrame(*DAT_0801e0b4,0xb);
  *(u32 *)(iVar4 + 0x2c) = uVar5;
  OperatorNew(0x204);
  iVar6 = BgMatrix_Construct();
  *(u32 *)(iVar6 + 0x1d0) = DAT_0801e0b8;
  *(u32 *)(iVar6 + 0x1cc) = DAT_0801e0bc;
  *(int *)(iVar4 + 100) = iVar6;
  if (iVar6 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
  }
  *(u8 *)(iVar4 + 10) = 1;
  *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
  puVar2 = DAT_0801e0c0;
  iVar9 = (param_4 & 0xffff) * 2;
  pbVar7 = (u8 *)(*(int *)(*(int *)*DAT_0801e0c0 + 0xc) +
                   (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*DAT_0801e0c0 + 8)));
  pbVar8 = (u8 *)(iVar4 + 0x34);
  bVar3 = (*pbVar7 >> 1 & 1) << 4;
  bVar1 = *pbVar8;
  *pbVar8 = bVar1 & 0xef | bVar3;
  *pbVar8 = bVar1 & 0xcf | bVar3 | (*pbVar7 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e0c4,iVar4);
  *(int *)(iVar6 + 0x198) =
       *(int *)(*(int *)(*(int *)*puVar2 + 0xc) +
                (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*puVar2 + 8)) + 4) << 8;
  *(u32 *)(iVar6 + 0x19c) = 0;
  BgMatrix_StepTransform(iVar6);
  return 0;
}


/* 0x0801e0c8 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801e198,0xc);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801e19c;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801e1a0;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801e1a4 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801e1a4 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e1a8,iVar3);
  if ((int)((u32)*pbVar7 * 0x8000000) < 0) {
    *(u32 *)(iVar3 + 0xa0) = 1;
  }
  else {
    *(u32 *)(iVar3 + 0xa0) = 2;
  }
  BgMatrix_StepTransform(iVar5);
  *(u8 *)(iVar3 + 0x19) = *(u8 *)(iVar3 + 0x19) | 8;
  *(u8 *)(iVar3 + 0xa8) = 1;
  return 0;
}


/* 0x0801e1d4 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int *piVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
  int iVar8;
  int iVar9;
    
  piVar4 = (int *)RocketTugAsteroid_Init(param_1,param_2,param_3);
  iVar5 = SpriteObj_GetFrame(*DAT_0801e2e0,0xd);
  piVar4[0xb] = iVar5;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801e2e4;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801e2e8;
  piVar4[0x19] = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(piVar4))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)((int)piVar4 + 10) = 1;
  *(u8 *)(piVar4 + 6) = *(u8 *)(piVar4 + 6) & 0x7f;
  puVar2 = DAT_0801e2ec;
  iVar9 = (param_4 & 0xffff) * 2;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801e2ec + 0xc) +
                   (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*DAT_0801e2ec + 8)));
  pbVar7 = (u8 *)(piVar4 + 0xd);
  bVar3 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar3;
  *pbVar7 = bVar1 & 0xcf | bVar3 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e2f0,piVar4);
  iVar8 = *(int *)(*(int *)*puVar2 + 0xc) + (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*puVar2 + 8))
  ;
  iVar9 = *(int *)(iVar8 + 8);
  *(int *)(iVar5 + 0x198) = *(int *)(iVar8 + 4) << 8;
  *(int *)(iVar5 + 0x19c) = iVar9 << 8;
  BgMatrix_StepTransform(iVar5);
  iVar5 = *(int *)(iVar8 + 8);
  *piVar4 = (*piVar4 >> 8) << 8;
  piVar4[1] = ((piVar4[1] >> 8) + iVar5) * 0x100;
  return 0;
}


/* 0x0801e2f4 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  u8 *pbVar7;
  u8 *pbVar8;
  int iVar9;
    
  iVar4 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar5 = SpriteObj_GetFrame(*DAT_0801e3f4,0xf);
  *(u32 *)(iVar4 + 0x2c) = uVar5;
  OperatorNew(0x204);
  iVar6 = BgMatrix_Construct();
  *(u32 *)(iVar6 + 0x1d0) = DAT_0801e3f8;
  *(u32 *)(iVar6 + 0x1cc) = DAT_0801e3fc;
  *(int *)(iVar4 + 100) = iVar6;
  if (iVar6 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
  }
  *(u8 *)(iVar4 + 10) = 1;
  *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
  puVar2 = DAT_0801e400;
  iVar9 = (param_4 & 0xffff) * 2;
  pbVar7 = (u8 *)(*(int *)(*(int *)*DAT_0801e400 + 0xc) +
                   (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*DAT_0801e400 + 8)));
  pbVar8 = (u8 *)(iVar4 + 0x34);
  bVar3 = (*pbVar7 >> 1 & 1) << 4;
  bVar1 = *pbVar8;
  *pbVar8 = bVar1 & 0xef | bVar3;
  *pbVar8 = bVar1 & 0xcf | bVar3 | (*pbVar7 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e404,iVar4);
  *(int *)(iVar6 + 0x198) =
       *(int *)(*(int *)(*(int *)*puVar2 + 0xc) +
                (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*puVar2 + 8)) + 4) << 8;
  *(u32 *)(iVar6 + 0x19c) = 0;
  BgMatrix_StepTransform(iVar6);
  return 0;
}


/* 0x0801e408 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801e4e8,0x10);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801e4ec;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801e4f0;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801e4f4 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801e4f4 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e4f8,iVar3);
  BgMatrix_StepTransform(iVar5);
  *(u32 *)(iVar5 + 0x198) = 0;
  *(u32 *)(iVar5 + 0x19c) = 0x100;
  return 0;
}


/* 0x0801e5dc */
u32 IntroCutscene_StepDialogueActor13(int *param_1)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u8 *pbVar8;
  int iVar9;
  u8 *pbVar10;
    
  uVar6 = DAT_0801e758;
  iVar3 = param_1[0x19];
  iVar4 = *param_1;
  iVar9 = param_1[1];
  iVar5 = DynEntity_SpawnRelative(*DAT_0801e75c,0xe,2,0,0,0,param_1);
  *(u8 *)(iVar5 + 0x18) = *(u8 *)(iVar5 + 0x18) & 0xfb;
  iVar5 = RocketTugAsteroid_Init(uVar6,iVar4 >> 8 & 0xffff,iVar9 >> 8 & 0xffff,0);
  uVar6 = SpriteObj_GetFrame(*DAT_0801e760,0xf);
  *(u32 *)(iVar5 + 0x2c) = uVar6;
  OperatorNew(0x204);
  iVar9 = BgMatrix_Construct();
  *(u32 *)(iVar9 + 0x1d0) = DAT_0801e764;
  *(u32 *)(iVar9 + 0x1cc) = DAT_0801e768;
  *(int *)(iVar5 + 100) = iVar9;
  if (iVar9 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(*(short *)(*(int *)(iVar9 + 0xc) + 0x20) + iVar9), (u32)(iVar5))(*(int *)(iVar9 + 0xc) + 0x24));
  }
  *(u8 *)(iVar5 + 10) = 1;
  *(u8 *)(iVar5 + 0x18) = *(u8 *)(iVar5 + 0x18) & 0x7f;
  pbVar8 = (u8 *)(*(int *)(*(int *)*DAT_0801e76c + 0xc) +
                   (u32)**(u16 **)(*(int *)*DAT_0801e76c + 8));
  pbVar10 = (u8 *)(iVar5 + 0x34);
  bVar2 = (*pbVar8 >> 1 & 1) << 4;
  bVar1 = *pbVar10;
  *pbVar10 = bVar1 & 0xef | bVar2;
  *pbVar10 = bVar1 & 0xcf | bVar2 | (*pbVar8 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e770,iVar5);
  *(int *)(iVar9 + 0x198) = (*(int *)(iVar3 + 0x198) >> 8) << 8;
  *(u32 *)(iVar9 + 0x19c) = 0;
  *pbVar10 = *pbVar10 & 0xef | *(u8 *)(param_1 + 0xd) & 0x10;
  BgMatrix_StepTransform(iVar9);
  iVar7 = *(int *)(iVar3 + 0x1c8);
  *(int *)(iVar9 + 0x1c4) = (*(int *)(iVar3 + 0x1c4) >> 8) << 8;
  *(int *)(iVar9 + 0x1c8) = (iVar7 >> 8) << 8;
  uVar6 = DAT_0801e7bc;
  if (*(int *)*DAT_0801e774 >> 8 < iVar4 >> 8) {
    *(u32 *)(iVar5 + 0x80) = 0x480;
    *(u32 *)(iVar5 + 0x68) = 0x480;
    *(u32 *)(iVar5 + 0x6c) = 0x40;
    *(u32 *)(iVar5 + 0x70) = 0;
    uVar6 = 1;
  }
  else {
    *(u32 *)(iVar5 + 0x80) = DAT_0801e7bc;
    *(u32 *)(iVar5 + 0x68) = uVar6;
    *(u32 *)(iVar5 + 0x6c) = 0x40;
    *(u32 *)(iVar5 + 0x70) = 0;
    uVar6 = 2;
  }
  SpriteObj_SetVisible(param_1);
  ((void (*)(void *, u32, u32, u32, void *))(*DAT_0801e7c0 + (int)*(short *)(*(int *)(*DAT_0801e7c0 + 0x24) + 0x88)))((void *)(*DAT_0801e7c0 + (int)*(short *)(*(int *)(*DAT_0801e7c0 + 0x24) + 0x88)), (u32)(0), (u32)(0xe), (u32)(uVar6), (void *)(
               iVar5));
  return 0;
}


/* 0x0801e7c4 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  u8 *pbVar7;
  u8 *pbVar8;
  int iVar9;
    
  iVar4 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar5 = SpriteObj_GetFrame(*DAT_0801e8cc,0xe);
  *(u32 *)(iVar4 + 0x2c) = uVar5;
  OperatorNew(0x204);
  iVar6 = BgMatrix_Construct();
  *(u32 *)(iVar6 + 0x1d0) = DAT_0801e8d0;
  *(u32 *)(iVar6 + 0x1cc) = DAT_0801e8d4;
  *(int *)(iVar4 + 100) = iVar6;
  if (iVar6 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
  }
  *(u8 *)(iVar4 + 10) = 1;
  *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
  puVar2 = DAT_0801e8d8;
  iVar9 = (param_4 & 0xffff) * 2;
  pbVar7 = (u8 *)(*(int *)(*(int *)*DAT_0801e8d8 + 0xc) +
                   (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*DAT_0801e8d8 + 8)));
  pbVar8 = (u8 *)(iVar4 + 0x34);
  bVar3 = (*pbVar7 >> 1 & 1) << 4;
  bVar1 = *pbVar8;
  *pbVar8 = bVar1 & 0xef | bVar3;
  *pbVar8 = bVar1 & 0xcf | bVar3 | (*pbVar7 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801e8dc,iVar4);
  *(int *)(iVar6 + 0x198) =
       *(int *)(*(int *)(*(int *)*puVar2 + 0xc) +
                (u32)*(u16 *)(iVar9 + *(int *)(*(int *)*puVar2 + 8)) + 4) << 8;
  *(u32 *)(iVar6 + 0x19c) = 0;
  BgMatrix_StepTransform(iVar6);
  *(u32 *)(iVar6 + 500) = DAT_0801e8e0;
  return 0;
}


/* 0x0801e8e4 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u32 *puVar1;
  u32 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
    
  puVar1 = (u32 *)RocketTugLaser_Init(param_1,param_2,param_3,param_4 & 0xffff);
  uVar2 = SpriteObj_GetFrame(*DAT_0801e998,0x25);
  puVar1[0xb] = uVar2;
  *(u8 *)(puVar1 + 0x10) = 1;
  Sprite_ResetStepTimer(puVar1);
  Sprite_ResetFrame(puVar1);
  Sprite_SetAnimDone(puVar1,0);
  puVar1[0x28] = 0xff;
  iVar3 = OperatorNew(0x20);
  BgMatrix_Init();
  iVar5 = DAT_0801e99c;
  *(int *)(iVar3 + 0xc) = DAT_0801e99c;
  iVar4 = *(int *)(*(int *)*DAT_0801e9a0 + 0xc) +
          (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801e9a0 + 8));
  *(u8 *)(iVar3 + 0x1c) = *(u8 *)(iVar4 + 8);
  puVar1[0x19] = iVar3;
  if (iVar3 != 0) {
    ((void (*)(void *, u32))(*(u32 *))((void *)(iVar3 + *(short *)(iVar5 + 0x20)), (u32)(puVar1))(iVar5 + 0x24));
  }
  iVar5 = puVar1[1] + DAT_0801e9a4;
  *(u32 *)(iVar3 + 0x14) = *puVar1;
  *(int *)(iVar3 + 0x18) = iVar5;
  AnimQueue_PushEntity(*DAT_0801e9a8,puVar1);
  if (*(char *)(iVar4 + 8) == '\x01') {
    _call_via_r3(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 0x58),4,0,
                 *(u32 *)(*(int *)(iVar3 + 0xc) + 0x5c));
  }
  else {
    puVar1[4] = *(u32 *)(iVar4 + 4);
    DynEntity_Alloc(*DAT_0801e9ac,puVar1);
  }
  return 0;
}


/* 0x0801ea88 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  int iVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
    
  iVar1 = RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  iVar2 = *(int *)(*(int *)*DAT_0801ebb8 + 0xc) +
          (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801ebb8 + 8));
  *(u32 *)(iVar1 + 0xa8) = 1;
  uVar3 = OperatorNew(0x20);
  iVar4 = SubmarineTorpedo_Create
                    (uVar3,*(u32 *)(iVar2 + 8),*(u32 *)(iVar2 + 0xc),param_2,param_3);
  *(int *)(iVar1 + 100) = iVar4;
  if (iVar4 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20)), (u32)(iVar1))(*(int *)(iVar4 + 0xc) + 0x24));
  }
  SubmarineTorpedo_Update(iVar4,(int)*(short *)(iVar2 + 0x10),(int)*(short *)(iVar2 + 0x12));
  if (*(int *)(iVar2 + 0x18) != 0) {
    *(int *)(iVar1 + 0x10) = *(int *)(iVar2 + 0x18);
    DynEntity_Alloc(*DAT_0801ebbc,iVar1);
    if (*(char *)(iVar1 + 0xd8) == '\0') {
      *(char *)(iVar1 + 0xd8) = '\x01';
      *(u32 *)(iVar1 + 0xc0) = *(u32 *)(iVar1 + 0x68);
      *(u32 *)(iVar1 + 0xc4) = *(u32 *)(iVar1 + 0x6c);
      *(u32 *)(iVar1 + 200) = *(u32 *)(iVar1 + 0x70);
      *(u32 *)(iVar1 + 0xcc) = *(u32 *)(iVar1 + 0x74);
      *(u32 *)(iVar1 + 0xd0) = *(u32 *)(iVar1 + 0x78);
      *(u32 *)(iVar1 + 0xd4) = *(u32 *)(iVar1 + 0x7c);
      *(u32 *)(iVar1 + 0x80) = 0;
      *(u32 *)(iVar1 + 0x68) = 0;
      *(u32 *)(iVar1 + 0x6c) = 0;
      *(u32 *)(iVar1 + 0x70) = 0;
      *(u32 *)(iVar1 + 0x84) = 0;
      *(u32 *)(iVar1 + 0x74) = 0;
      *(u32 *)(iVar1 + 0x78) = 0;
      *(u32 *)(iVar1 + 0x7c) = 0;
    }
  }
  *(u8 *)(iVar1 + 0xac) = 1;
  if (*(short *)(iVar2 + 0x14) != 0) {
    *(u8 *)(iVar1 + 0x18) = *(u8 *)(iVar1 + 0x18) | 0x10;
  }
  uVar3 = SpriteObj_GetFrame(*DAT_0801ebc0,0x1f);
  *(u32 *)(iVar1 + 0x2c) = uVar3;
  *(u8 *)(iVar1 + 0x40) = 8;
  Sprite_ResetStepTimer(iVar1);
  Sprite_ResetFrame(iVar1);
  Sprite_SetAnimDone(iVar1,0);
  AnimQueue_PushEntity(*DAT_0801ebc4,iVar1);
  return 0;
}


/* 0x0801ebc8 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  int iVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
    
  iVar1 = RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  iVar2 = *(int *)(*(int *)*DAT_0801ecf8 + 0xc) +
          (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801ecf8 + 8));
  *(u32 *)(iVar1 + 0xa8) = 1;
  uVar3 = OperatorNew(0x20);
  iVar4 = SubmarineTorpedo_Create
                    (uVar3,*(u32 *)(iVar2 + 8),*(u32 *)(iVar2 + 0xc),param_2,param_3);
  *(int *)(iVar1 + 100) = iVar4;
  if (iVar4 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20)), (u32)(iVar1))(*(int *)(iVar4 + 0xc) + 0x24));
  }
  SubmarineTorpedo_Update(iVar4,(int)*(short *)(iVar2 + 0x10),(int)*(short *)(iVar2 + 0x12));
  if (*(int *)(iVar2 + 0x18) != 0) {
    *(int *)(iVar1 + 0x10) = *(int *)(iVar2 + 0x18);
    DynEntity_Alloc(*DAT_0801ecfc,iVar1);
    if (*(char *)(iVar1 + 0xd8) == '\0') {
      *(char *)(iVar1 + 0xd8) = '\x01';
      *(u32 *)(iVar1 + 0xc0) = *(u32 *)(iVar1 + 0x68);
      *(u32 *)(iVar1 + 0xc4) = *(u32 *)(iVar1 + 0x6c);
      *(u32 *)(iVar1 + 200) = *(u32 *)(iVar1 + 0x70);
      *(u32 *)(iVar1 + 0xcc) = *(u32 *)(iVar1 + 0x74);
      *(u32 *)(iVar1 + 0xd0) = *(u32 *)(iVar1 + 0x78);
      *(u32 *)(iVar1 + 0xd4) = *(u32 *)(iVar1 + 0x7c);
      *(u32 *)(iVar1 + 0x80) = 0;
      *(u32 *)(iVar1 + 0x68) = 0;
      *(u32 *)(iVar1 + 0x6c) = 0;
      *(u32 *)(iVar1 + 0x70) = 0;
      *(u32 *)(iVar1 + 0x84) = 0;
      *(u32 *)(iVar1 + 0x74) = 0;
      *(u32 *)(iVar1 + 0x78) = 0;
      *(u32 *)(iVar1 + 0x7c) = 0;
    }
  }
  *(u8 *)(iVar1 + 0xac) = 1;
  if (*(short *)(iVar2 + 0x14) != 0) {
    *(u8 *)(iVar1 + 0x18) = *(u8 *)(iVar1 + 0x18) | 0x10;
  }
  uVar3 = SpriteObj_GetFrame(*DAT_0801ed00,0x1f);
  *(u32 *)(iVar1 + 0x2c) = uVar3;
  *(u8 *)(iVar1 + 0x40) = 9;
  Sprite_ResetStepTimer(iVar1);
  Sprite_ResetFrame(iVar1);
  Sprite_SetAnimDone(iVar1,0);
  AnimQueue_PushEntity(*DAT_0801ed04,iVar1);
  return 0;
}


/* 0x0801ed08 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u32 *puVar1;
  u32 uVar2;
  int iVar3;
  u8 *pbVar4;
    
  puVar1 = (u32 *)RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  uVar2 = SpriteObj_GetFrame(*DAT_0801ee00,0x25);
  puVar1[0xb] = uVar2;
  *(u8 *)(puVar1 + 0x10) = 4;
  Sprite_ResetStepTimer(puVar1);
  Sprite_ResetFrame(puVar1);
  Sprite_SetAnimDone(puVar1,0);
  puVar1[0x28] = 0xff;
  OperatorNew(0x20);
  iVar3 = Carpet_Init();
  pbVar4 = (u8 *)(*(int *)(*(int *)*DAT_0801ee04 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801ee04 + 8)));
  puVar1[4] = *(u32 *)(pbVar4 + 4);
  puVar1[0x19] = iVar3;
  if (iVar3 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 0x20)), (u32)(puVar1))(*(int *)(iVar3 + 0xc) + 0x24));
  }
  uVar2 = puVar1[1];
  *(u32 *)(iVar3 + 0x14) = *puVar1;
  *(u32 *)(iVar3 + 0x18) = uVar2;
  if (*(int *)(pbVar4 + 4) != 0) {
    DynEntity_Alloc(*DAT_0801ee08,puVar1,puVar1[4]);
  }
  *(u8 *)(puVar1 + 0x2b) = 1;
  _call_via_r3((int)puVar1 + (int)*(short *)(puVar1[9] + 0x60),4,puVar1,
               *(u32 *)(puVar1[9] + 100));
  if ((*pbVar4 & 1) != 0) {
    *(u8 *)(puVar1 + 6) = *(u8 *)(puVar1 + 6) | 0x10;
  }
  if ((*pbVar4 & 2) != 0) {
    Carpet_ResetState(iVar3);
  }
  AnimQueue_PushEntity(*DAT_0801ee0c,puVar1);
  return 0;
}


/* 0x0801ee10 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u32 *puVar2;
  u8 bVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  u8 *pbVar9;
  u8 *pbVar10;
    
  puVar2 = DAT_0801ef10;
  iVar7 = (param_4 & 0xffff) * 2;
  if ((*(u8 *)(*(int *)(*(int *)*DAT_0801ef10 + 0xc) +
                (u32)*(u16 *)(*(int *)(*(int *)*DAT_0801ef10 + 8) + iVar7)) & 8) == 0) {
    iVar4 = RocketTugAsteroid_Init(param_1,param_2,param_3);
    uVar5 = SpriteObj_GetFrame(*DAT_0801ef14,0x25);
    *(u32 *)(iVar4 + 0x2c) = uVar5;
    OperatorNew(0x204);
    iVar6 = BgMatrix_Construct();
    *(u32 *)(iVar6 + 0x1d0) = DAT_0801ef18;
    *(u32 *)(iVar6 + 0x1cc) = DAT_0801ef1c;
    *(int *)(iVar4 + 100) = iVar6;
    if (iVar6 != 0) {
      ((void (*)(void *, u32))(
                   *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
    }
    *(u8 *)(iVar4 + 10) = 1;
    *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
    iVar8 = *(int *)*puVar2;
    pbVar9 = (u8 *)(*(int *)(iVar8 + 0xc) + (u32)*(u16 *)(*(int *)(iVar8 + 8) + iVar7));
    pbVar10 = (u8 *)(iVar4 + 0x34);
    bVar3 = (*pbVar9 >> 1 & 1) << 4;
    bVar1 = *pbVar10;
    *pbVar10 = bVar1 & 0xef | bVar3;
    *pbVar10 = bVar1 & 0xcf | bVar3 | (*pbVar9 >> 2 & 1) << 5;
    AnimQueue_PushEntity(*DAT_0801ef20,iVar4);
    *(u8 *)(iVar4 + 0x40) = 3;
    Sprite_ResetStepTimer(iVar4);
    Sprite_ResetFrame(iVar4);
    Sprite_SetAnimDone(iVar4,0);
    BgMatrix_StepTransform(iVar6);
  }
  else {
    iVar4 = RocketTugAsteroid_Init(param_1,param_2,param_3);
    uVar5 = SpriteObj_GetFrame(*DAT_0801eff8,0x25);
    *(u32 *)(iVar4 + 0x2c) = uVar5;
    OperatorNew(0x204);
    iVar6 = BgMatrix_Construct();
    *(u32 *)(iVar6 + 0x1d0) = DAT_0801effc;
    *(u32 *)(iVar6 + 0x1cc) = DAT_0801f000;
    *(int *)(iVar4 + 100) = iVar6;
    if (iVar6 != 0) {
      ((void (*)(void *, u32))(
                   *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
    }
    *(u8 *)(iVar4 + 10) = 1;
    *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0x7f;
    iVar8 = *(int *)*puVar2;
    pbVar9 = (u8 *)(*(int *)(iVar8 + 0xc) + (u32)*(u16 *)(*(int *)(iVar8 + 8) + iVar7));
    pbVar10 = (u8 *)(iVar4 + 0x34);
    bVar3 = (*pbVar9 >> 1 & 1) << 4;
    bVar1 = *pbVar10;
    *pbVar10 = bVar1 & 0xef | bVar3;
    *pbVar10 = bVar1 & 0xcf | bVar3 | (*pbVar9 >> 2 & 1) << 5;
    AnimQueue_PushEntity(*DAT_0801f004,iVar4);
    *(u8 *)(iVar4 + 0x40) = 5;
    Sprite_ResetStepTimer(iVar4);
    Sprite_ResetFrame(iVar4);
    Sprite_SetAnimDone(iVar4,0);
    BgMatrix_StepTransform(iVar6);
  }
  return 0;
}


/* 0x0801f008 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801f0f4,0x12);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801f0f8;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801f0fc;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801f100 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f100 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801f104,iVar3);
  *(u8 *)(iVar3 + 0x40) = 1;
  Sprite_ResetStepTimer(iVar3);
  Sprite_ResetFrame(iVar3);
  Sprite_SetAnimDone(iVar3,0);
  *(u8 *)(iVar3 + 10) = 1;
  BgMatrix_StepTransform(iVar5);
  return 0;
}


/* 0x0801f108 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u16 uVar2;
  u32 *puVar3;
  u8 bVar4;
  int iVar5;
  u32 uVar6;
  int iVar7;
  u8 *pbVar8;
  u8 *pbVar9;
  int iVar10;
    
  iVar5 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar6 = SpriteObj_GetFrame(*DAT_0801f250,0x15);
  *(u32 *)(iVar5 + 0x2c) = uVar6;
  OperatorNew(0x204);
  iVar7 = BgMatrix_Construct();
  *(u32 *)(iVar7 + 0x1d0) = DAT_0801f254;
  *(u32 *)(iVar7 + 0x1cc) = DAT_0801f258;
  *(int *)(iVar5 + 100) = iVar7;
  if (iVar7 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 0x20)), (u32)(iVar5))(*(int *)(iVar7 + 0xc) + 0x24));
  }
  *(u8 *)(iVar5 + 10) = 1;
  *(u8 *)(iVar5 + 0x18) = *(u8 *)(iVar5 + 0x18) & 0x7f;
  puVar3 = DAT_0801f25c;
  iVar10 = (param_4 & 0xffff) * 2;
  pbVar8 = (u8 *)(*(int *)(*(int *)*DAT_0801f25c + 0xc) +
                   (u32)*(u16 *)(iVar10 + *(int *)(*(int *)*DAT_0801f25c + 8)));
  pbVar9 = (u8 *)(iVar5 + 0x34);
  bVar4 = (*pbVar8 >> 1 & 1) << 4;
  bVar1 = *pbVar9;
  *pbVar9 = bVar1 & 0xef | bVar4;
  *pbVar9 = bVar1 & 0xcf | bVar4 | (*pbVar8 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801f260,iVar5);
  uVar2 = *(u16 *)(iVar10 + *(int *)(*(int *)*puVar3 + 8));
  iVar10 = *(int *)(*(int *)*puVar3 + 0xc);
  *(u8 *)(iVar5 + 0x40) = 0;
  Sprite_ResetStepTimer(iVar5);
  Sprite_ResetFrame(iVar5);
  Sprite_SetAnimDone(iVar5,0);
  *(u8 *)(iVar5 + 10) = 1;
  *(int *)(iVar7 + 0x198) = *(int *)(iVar10 + (u32)uVar2 + 4) << 8;
  *(u32 *)(iVar7 + 0x19c) = 0;
  *(u32 *)(iVar7 + 0x1b8) = 0x1e00;
  BgMatrix_StepTransform(iVar7);
  *(u32 *)(iVar5 + 0xa0) = 4;
  *(u8 *)(iVar5 + 0x19) = *(u8 *)(iVar5 + 0x19) | 8;
  *(u8 *)(iVar5 + 0xa8) = 1;
  return 0;
}


/* 0x0801f264 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801f350,0x14);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801f354;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801f358;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801f35c + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f35c + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801f360,iVar3);
  *(u8 *)(iVar3 + 0x40) = 1;
  Sprite_ResetStepTimer(iVar3);
  Sprite_ResetFrame(iVar3);
  Sprite_SetAnimDone(iVar3,0);
  *(u8 *)(iVar3 + 10) = 1;
  BgMatrix_StepTransform(iVar5);
  return 0;
}


/* 0x0801f364 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801f458,0x13);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801f45c;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801f460;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801f464 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f464 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801f468,iVar3);
  *(u8 *)(iVar3 + 10) = 1;
  *(u32 *)(iVar5 + 0x198) = 0;
  *(u32 *)(iVar5 + 0x19c) = 0;
  BgMatrix_StepTransform(iVar5);
  *(u32 *)(iVar5 + 500) = DAT_0801f46c;
  return 0;
}


/* 0x0801f470 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  u32 uVar4;
    
  iVar2 = RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  OperatorNew(0x4c);
  iVar3 = SubmarineHazard_Init();
  cVar1 = *(char *)(*(int *)(*(int *)*DAT_0801f514 + 0xc) +
                    (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f514 + 8))
                   + 4);
  *(u32 *)(iVar3 + 0x14) = 0;
  *(int *)(iVar3 + 0x10) = (int)cVar1;
  *(u32 *)(iVar3 + 0x1c) = 1;
  *(int *)(iVar2 + 100) = iVar3;
  if (iVar3 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar3 + *(short *)(*(int *)(iVar3 + 0xc) + 0x20)), (u32)(iVar2))(*(int *)(iVar3 + 0xc) + 0x24));
  }
  uVar4 = SpriteObj_GetFrame(*DAT_0801f518,0x1f);
  *(u32 *)(iVar2 + 0x2c) = uVar4;
  *(u8 *)(iVar2 + 0x40) = 9;
  Sprite_ResetStepTimer(iVar2);
  Sprite_ResetFrame(iVar2);
  Sprite_SetAnimDone(iVar2,0);
  *(u32 *)(iVar2 + 0xa0) = 0xff;
  *(u8 *)(iVar2 + 0xac) = 1;
  AnimQueue_PushEntity(*DAT_0801f51c,iVar2);
  return 0;
}


/* 0x0801f5d8 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  int iVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
    
  iVar1 = RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  iVar2 = *(int *)(*(int *)*DAT_0801f708 + 0xc) +
          (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f708 + 8));
  *(u32 *)(iVar1 + 0xa8) = 1;
  uVar3 = OperatorNew(0x20);
  iVar4 = SubmarineTorpedo_Create
                    (uVar3,*(u32 *)(iVar2 + 8),*(u32 *)(iVar2 + 0xc),param_2,param_3);
  *(int *)(iVar1 + 100) = iVar4;
  if (iVar4 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20)), (u32)(iVar1))(*(int *)(iVar4 + 0xc) + 0x24));
  }
  SubmarineTorpedo_Update(iVar4,(int)*(short *)(iVar2 + 0x10),(int)*(short *)(iVar2 + 0x12));
  if (*(int *)(iVar2 + 0x18) != 0) {
    *(int *)(iVar1 + 0x10) = *(int *)(iVar2 + 0x18);
    DynEntity_Alloc(*DAT_0801f70c,iVar1);
    if (*(char *)(iVar1 + 0xd8) == '\0') {
      *(char *)(iVar1 + 0xd8) = '\x01';
      *(u32 *)(iVar1 + 0xc0) = *(u32 *)(iVar1 + 0x68);
      *(u32 *)(iVar1 + 0xc4) = *(u32 *)(iVar1 + 0x6c);
      *(u32 *)(iVar1 + 200) = *(u32 *)(iVar1 + 0x70);
      *(u32 *)(iVar1 + 0xcc) = *(u32 *)(iVar1 + 0x74);
      *(u32 *)(iVar1 + 0xd0) = *(u32 *)(iVar1 + 0x78);
      *(u32 *)(iVar1 + 0xd4) = *(u32 *)(iVar1 + 0x7c);
      *(u32 *)(iVar1 + 0x80) = 0;
      *(u32 *)(iVar1 + 0x68) = 0;
      *(u32 *)(iVar1 + 0x6c) = 0;
      *(u32 *)(iVar1 + 0x70) = 0;
      *(u32 *)(iVar1 + 0x84) = 0;
      *(u32 *)(iVar1 + 0x74) = 0;
      *(u32 *)(iVar1 + 0x78) = 0;
      *(u32 *)(iVar1 + 0x7c) = 0;
    }
  }
  *(u8 *)(iVar1 + 0xac) = 1;
  if (*(short *)(iVar2 + 0x14) != 0) {
    *(u8 *)(iVar1 + 0x18) = *(u8 *)(iVar1 + 0x18) | 0x10;
  }
  uVar3 = SpriteObj_GetFrame(*DAT_0801f710,0x1f);
  *(u32 *)(iVar1 + 0x2c) = uVar3;
  *(u8 *)(iVar1 + 0x40) = 9;
  Sprite_ResetStepTimer(iVar1);
  Sprite_ResetFrame(iVar1);
  Sprite_SetAnimDone(iVar1,0);
  AnimQueue_PushEntity(*DAT_0801f714,iVar1);
  return 0;
}


/* 0x0801f718 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  int iVar3;
  u32 uVar4;
  int iVar5;
  u8 *pbVar6;
  u8 *pbVar7;
    
  iVar3 = RocketTugAsteroid_Init(param_1,param_2,param_3);
  uVar4 = SpriteObj_GetFrame(*DAT_0801f7f4,0x16);
  *(u32 *)(iVar3 + 0x2c) = uVar4;
  OperatorNew(0x204);
  iVar5 = BgMatrix_Construct();
  *(u32 *)(iVar5 + 0x1d0) = DAT_0801f7f8;
  *(u32 *)(iVar5 + 0x1cc) = DAT_0801f7fc;
  *(int *)(iVar3 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar3))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar3 + 10) = 1;
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0x7f;
  pbVar6 = (u8 *)(*(int *)(*(int *)*DAT_0801f800 + 0xc) +
                   (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f800 + 8)));
  pbVar7 = (u8 *)(iVar3 + 0x34);
  bVar2 = (*pbVar6 >> 1 & 1) << 4;
  bVar1 = *pbVar7;
  *pbVar7 = bVar1 & 0xef | bVar2;
  *pbVar7 = bVar1 & 0xcf | bVar2 | (*pbVar6 >> 2 & 1) << 5;
  AnimQueue_PushEntity(*DAT_0801f804,iVar3);
  *(u8 *)(iVar3 + 0x18) = *(u8 *)(iVar3 + 0x18) & 0xfb;
  *(u8 *)(iVar3 + 10) = 0;
  BgMatrix_StepTransform(iVar5);
  return 0;
}


/* 0x0801f808 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u16 uVar1;
  u16 uVar2;
  u32 *puVar3;
  u32 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
    
  puVar3 = (u32 *)RocketTugLaser_Init(param_1,param_2,param_3,param_4 & 0xffff);
  uVar4 = SpriteObj_GetFrame(*DAT_0801f8cc,0x25);
  puVar3[0xb] = uVar4;
  *(u8 *)(puVar3 + 0x10) = 6;
  Sprite_ResetStepTimer(puVar3);
  Sprite_ResetFrame(puVar3);
  Sprite_SetAnimDone(puVar3,0);
  puVar3[0x28] = 0xff;
  iVar5 = OperatorNew(0x20);
  BgMatrix_Init();
  iVar7 = DAT_0801f8d0;
  *(int *)(iVar5 + 0xc) = DAT_0801f8d0;
  uVar1 = *(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f8d4 + 8));
  iVar6 = *(int *)(*(int *)*DAT_0801f8d4 + 0xc);
  *(u8 *)(iVar5 + 0x1c) = 3;
  puVar3[0x19] = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(*(u32 *))((void *)(iVar5 + *(short *)(iVar7 + 0x20)), (u32)(puVar3))(iVar7 + 0x24));
  }
  iVar7 = ((bool8 (*)(void *))(
                       *(u32 *))((void *)((int)puVar3 + (int)*(short *)(puVar3[9] + 0x18)))(puVar3[9] + 0x1c));
  uVar2 = *(u16 *)(iVar7 + 6);
  iVar7 = puVar3[1] + (u32)uVar2 * -0x100;
  puVar3[1] = iVar7;
  *(u32 *)(iVar5 + 0x14) = *puVar3;
  *(u32 *)(iVar5 + 0x18) = iVar7 + (u32)uVar2 * -0x100;
  AnimQueue_PushEntity(*DAT_0801f8d8,puVar3);
  puVar3[4] = *(u32 *)(iVar6 + (u32)uVar1 + 4);
  DynEntity_Alloc(*DAT_0801f8dc,puVar3);
  return 0;
}


/* 0x0801f8e0 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u16 uVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
    
  iVar2 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4 & 0xffff);
  uVar3 = SpriteObj_GetFrame(*DAT_0801f98c,0);
  *(u32 *)(iVar2 + 0x2c) = uVar3;
  *(u8 *)(iVar2 + 0x40) = 0;
  Sprite_ResetStepTimer(iVar2);
  Sprite_ResetFrame(iVar2);
  Sprite_SetAnimDone(iVar2,0);
  uVar1 = *(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801f990 + 8));
  iVar4 = *(int *)(*(int *)*DAT_0801f990 + 0xc);
  *(u8 *)(iVar2 + 0x19) = *(u8 *)(iVar2 + 0x19) | 4;
  *(u32 *)(iVar2 + 0x10) = *(u32 *)(iVar4 + (u32)uVar1 + 4);
  DynEntity_Alloc(*DAT_0801f994,iVar2);
  OperatorNew(0x10);
  iVar4 = IntroLogos_InitSimpleMatrix();
  *(u8 *)(iVar2 + 0x18) = *(u8 *)(iVar2 + 0x18) & 0xfb;
  *(u8 *)(iVar2 + 10) = 0;
  *(int *)(iVar2 + 100) = iVar4;
  if (iVar4 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar4 + *(short *)(*(int *)(iVar4 + 0xc) + 0x20)), (u32)(iVar2))(*(int *)(iVar4 + 0xc) + 0x24));
  }
  AnimQueue_PushEntity(*DAT_0801f998,iVar2);
  return 0;
}


/* 0x0801fa98 */
(u16 param_1,u16 param_2,u16 param_3,u16 param_4)

{
  u32 *puVar1;
  char cVar2;
  u8 *pbVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
    
  puVar1 = DAT_0801fb78;
  pbVar3 = (u8 *)MagmaSphere_GetCurrentLevelRecord(*DAT_0801fb78);
  if (((*pbVar3 & 4) == 0) && (cVar2 = MagmaSphere_GetFlagA4(*puVar1), cVar2 == '\0')) {
    iVar4 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4);
    uVar5 = SpriteObj_GetFrame(*DAT_0801fb7c,0x18);
    *(u32 *)(iVar4 + 0x2c) = uVar5;
    *(u8 *)(iVar4 + 0x40) = 3;
    Sprite_ResetStepTimer(iVar4);
    Sprite_ResetFrame(iVar4);
    Sprite_SetAnimDone(iVar4,0);
    iVar6 = MagmaSphere_GetLevelId(*puVar1);
    if (0x14 < iVar6) {
      *(u8 *)(iVar4 + 0x40) = 4;
      Sprite_ResetStepTimer(iVar4);
      Sprite_ResetFrame(iVar4);
      Sprite_SetAnimDone(iVar4,0);
    }
    *(u8 *)(iVar4 + 10) = 0x27;
    OperatorNew(0x20);
    iVar6 = RocketTug_InitVtable();
    *(u32 *)(iVar6 + 0x10) = 0x22;
    *(u32 *)(iVar6 + 0x14) = 5;
    *(u8 *)(iVar6 + 0x18) = 1;
    *(u32 *)(iVar6 + 0x1c) = 0xffffffff;
    *(int *)(iVar4 + 100) = iVar6;
    if (iVar6 != 0) {
      ((void (*)(void *, u32))(
                   *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
    }
    AnimQueue_PushEntity(*DAT_0801fb80,iVar4);
  }
  return 0;
}


/* 0x0801fb84 */
(u16 param_1,u16 param_2,u16 param_3,u16 param_4)

{
  u32 *puVar1;
  char cVar2;
  u8 *pbVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
    
  puVar1 = DAT_0801fc60;
  pbVar3 = (u8 *)MagmaSphere_GetCurrentLevelRecord(*DAT_0801fc60);
  if (((*pbVar3 & 4) == 0) && (cVar2 = MagmaSphere_GetFlagA4(*puVar1), cVar2 == '\0')) {
    iVar4 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4);
    uVar5 = SpriteObj_GetFrame(*DAT_0801fc64,0x18);
    *(u32 *)(iVar4 + 0x2c) = uVar5;
    *(u8 *)(iVar4 + 0x40) = 2;
    Sprite_ResetStepTimer(iVar4);
    Sprite_ResetFrame(iVar4);
    Sprite_SetAnimDone(iVar4,0);
    iVar6 = MagmaSphere_GetLevelId(*puVar1);
    if (0x14 < iVar6) {
      *(u8 *)(iVar4 + 0x40) = 5;
      Sprite_ResetStepTimer(iVar4);
      Sprite_ResetFrame(iVar4);
      Sprite_SetAnimDone(iVar4,0);
    }
    *(u8 *)(iVar4 + 10) = 0x28;
    OperatorNew(0x20);
    iVar6 = RocketTug_InitVtable();
    *(u32 *)(iVar6 + 0x10) = 0x22;
    *(u32 *)(iVar6 + 0x14) = 3;
    *(u8 *)(iVar6 + 0x18) = 1;
    *(u32 *)(iVar6 + 0x1c) = 0xffffffff;
    *(int *)(iVar4 + 100) = iVar6;
    if (iVar6 != 0) {
      ((void (*)(void *, u32))(
                   *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
    }
    AnimQueue_PushEntity(*DAT_0801fc68,iVar4);
  }
  return 0;
}


/* 0x0801fc6c */
(u16 param_1,u16 param_2,u16 param_3,u16 param_4)

{
  u32 *puVar1;
  char cVar2;
  u8 *pbVar3;
  int iVar4;
  u32 uVar5;
  int iVar6;
    
  puVar1 = DAT_0801fd44;
  pbVar3 = (u8 *)MagmaSphere_GetCurrentLevelRecord(*DAT_0801fd44);
  if (((*pbVar3 & 4) == 0) && (cVar2 = MagmaSphere_GetFlagA4(*puVar1), cVar2 == '\0')) {
    iVar4 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4);
    uVar5 = SpriteObj_GetFrame(*DAT_0801fd48,0x18);
    *(u32 *)(iVar4 + 0x2c) = uVar5;
    *(u8 *)(iVar4 + 0x40) = 1;
    Sprite_ResetStepTimer(iVar4);
    Sprite_ResetFrame(iVar4);
    Sprite_SetAnimDone(iVar4,0);
    iVar6 = MagmaSphere_GetLevelId(*puVar1);
    if (0x14 < iVar6) {
      *(u8 *)(iVar4 + 0x40) = 6;
      Sprite_ResetStepTimer(iVar4);
      Sprite_ResetFrame(iVar4);
      Sprite_SetAnimDone(iVar4,0);
    }
    *(u8 *)(iVar4 + 10) = 0x29;
    OperatorNew(0x20);
    iVar6 = RocketTug_InitVtable();
    *(u32 *)(iVar6 + 0x10) = 0x22;
    *(u32 *)(iVar6 + 0x14) = 6;
    *(u8 *)(iVar6 + 0x18) = 1;
    *(u32 *)(iVar6 + 0x1c) = 0xffffffff;
    *(int *)(iVar4 + 100) = iVar6;
    if (iVar6 != 0) {
      ((void (*)(void *, u32))(
                   *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar4))(*(int *)(iVar6 + 0xc) + 0x24));
    }
    AnimQueue_PushEntity(*DAT_0801fd4c,iVar4);
  }
  return 0;
}


/* 0x0801fd50 */
(u16 param_1,u16 param_2,u16 param_3,u16 param_4)

{
  u32 *puVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
  int iVar5;
    
  iVar2 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4);
  puVar1 = DAT_0801fe5c;
  uVar3 = SpriteObj_GetFrame(*DAT_0801fe5c,0x2d);
  *(u32 *)(iVar2 + 0x2c) = uVar3;
  *(u8 *)(iVar2 + 0x40) = 8;
  Sprite_ResetStepTimer(iVar2);
  Sprite_ResetFrame(iVar2);
  Sprite_SetAnimDone(iVar2,0);
  iVar4 = SpriteObj_Create_60(0,param_2,param_3,0);
  uVar3 = SpriteObj_GetFrame(*puVar1,0x1f);
  *(u32 *)(iVar4 + 0x2c) = uVar3;
  *(u8 *)(iVar4 + 0x40) = 3;
  Sprite_ResetStepTimer(iVar4);
  Sprite_ResetFrame(iVar4);
  Sprite_SetAnimDone(iVar4,0);
  *(u8 *)(iVar4 + 0x18) = *(u8 *)(iVar4 + 0x18) & 0xbb | 0x10;
  *(u8 *)(iVar4 + 10) = 0;
  OperatorNew(0x90);
  iVar5 = WakeboardBuoy_Init();
  *(int *)(iVar5 + 0x1c) = iVar4;
  MagmaSphere_SetArenaContext(*DAT_0801fe60,iVar5);
  *(u8 *)(iVar2 + 0x18) = *(u8 *)(iVar2 + 0x18) | 0x10;
  *(int *)(iVar2 + 100) = iVar5;
  if (iVar5 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar5 + *(short *)(*(int *)(iVar5 + 0xc) + 0x20)), (u32)(iVar2))(*(int *)(iVar5 + 0xc) + 0x24));
  }
  *(u8 *)(iVar2 + 10) = 1;
  *(u8 *)(iVar2 + 0x18) = *(u8 *)(iVar2 + 0x18) & 0x7d | 4;
  puVar1 = DAT_0801fe64;
  AnimQueue_PushEntity(*DAT_0801fe64,iVar2);
  AnimQueue_PushEntity(*puVar1,iVar4);
  return 0;
}


/* 0x0801fe68 */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  int iVar1;
  int iVar2;
  u32 uVar3;
  int iVar4;
    
  iVar1 = RocketTug_Create(param_1,param_2,param_3,param_4 & 0xffff);
  OperatorNew(0x10);
  iVar2 = SubmarineAux_Create();
  iVar4 = *(int *)(*(int *)*DAT_0801ff1c + 0xc) +
          (u32)*(u16 *)((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0801ff1c + 8));
  *(u32 *)(iVar1 + 0xa8) = 0;
  *(int *)(iVar1 + 100) = iVar2;
  if (iVar2 != 0) {
    ((void (*)(void *, u32))(
                 *(u32 *))((void *)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 0x20)), (u32)(iVar1))(*(int *)(iVar2 + 0xc) + 0x24));
  }
  iVar2 = *(int *)(iVar4 + 0x18);
  if (iVar2 != 0) {
    *(int *)(iVar1 + 0x10) = iVar2;
    DynEntity_Alloc(*DAT_0801ff20,iVar1);
  }
  if (*(short *)(iVar4 + 0x14) != 0) {
    *(u8 *)(iVar1 + 0x18) = *(u8 *)(iVar1 + 0x18) | 0x10;
  }
  uVar3 = SpriteObj_GetFrame(*DAT_0801ff24,0x1f);
  *(u32 *)(iVar1 + 0x2c) = uVar3;
  *(u8 *)(iVar1 + 0x40) = 3;
  Sprite_ResetStepTimer(iVar1);
  Sprite_ResetFrame(iVar1);
  Sprite_SetAnimDone(iVar1,0);
  AnimQueue_PushEntity(*DAT_0801ff28,iVar1);
  return 0;
}


/* 0x0801ff2c */
(u16 param_1,u16 param_2,u16 param_3,u32 param_4)

{
  u8 bVar1;
  u8 bVar2;
  u32 *puVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  u32 uVar7;
  u8 *pbVar8;
    
  puVar3 = DAT_08020024;
  cVar4 = MagmaSphere_GetFlagA4(*DAT_08020024);
  if (cVar4 == '\0') {
    iVar5 = MagmaSphere_SaveGameState(*puVar3);
    iVar6 = MagmaSphere_GetLevelId(*puVar3);
    bVar1 = *(u8 *)(iVar5 + iVar6 * 4 + 4);
    bVar2 = bVar1 & 1;
    if ((bVar1 & 1) == 0) {
      iVar5 = SpriteEntity_Create_80(param_1,param_2,param_3,param_4 & 0xffff);
      uVar7 = SpriteObj_GetFrame(*DAT_08020028,0);
      *(u32 *)(iVar5 + 0x2c) = uVar7;
      *(u8 *)(iVar5 + 0x40) = bVar2;
      Sprite_ResetStepTimer(iVar5);
      Sprite_ResetFrame(iVar5);
      Sprite_SetAnimDone(iVar5,0);
      pbVar8 = (u8 *)(*(int *)(*(int *)*DAT_0802002c + 0xc) +
                       (u32)*(u16 *)
                              ((param_4 & 0xffff) * 2 + *(int *)(*(int *)*DAT_0802002c + 8)));
      OperatorNew(0x1c);
      iVar6 = IntroLogos_InitFinalContext();
      if ((*pbVar8 & 8) != 0) {
        *(u8 *)(iVar6 + 0x10) = 1;
      }
      *(int *)(iVar6 + 0x14) = (int)(char)pbVar8[4];
      *(u8 *)(iVar5 + 0x19) = *(u8 *)(iVar5 + 0x19) | 4;
      *(u8 *)(iVar5 + 0x18) = *(u8 *)(iVar5 + 0x18) & 0xfb;
      *(u8 *)(iVar5 + 10) = bVar2;
      *(int *)(iVar5 + 100) = iVar6;
      if (iVar6 != 0) {
        ((void (*)(void *, u32))(
                     *(u32 *))((void *)(iVar6 + *(short *)(*(int *)(iVar6 + 0xc) + 0x20)), (u32)(iVar5))(*(int *)(iVar6 + 0xc) + 0x24));
      }
      AnimQueue_PushEntity(*DAT_08020030,iVar5);
    }
  }
  return 0;
}


