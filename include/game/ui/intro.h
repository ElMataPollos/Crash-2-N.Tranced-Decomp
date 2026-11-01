#ifndef GUARD_GAME_UI_INTRO_H
#define GUARD_GAME_UI_INTRO_H

/*
 * include/game/ui/intro.h
 *
 * Definiciones de estructuras, estados y prototipos del subsistema
 * de Intro Cutscenes, Logos y Secuencias de Apertura.
 * Crash Bandicoot 2: N-Tranced (GBA).
 */

#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/aabb.h"
#include "game/entities/entity.h"

/* Estructura de estado de secuencia de Logos de Apertura */
struct intro_logos_state {
    u32 unk00;
    u32 unk04;
    s32 stateId;        /* 0x08 */
    void *vtable;       /* 0x0C */
    void *actor;        /* 0x10 */
    u32 unk14;          /* 0x14 */
    s32 timer;          /* 0x18 */
    s32 fadeCounter;    /* 0x1C */
    u8 flag20;          /* 0x20 */
    u8 flag21;          /* 0x21 */
    u8 flag22;          /* 0x22 */
    u8 flag23;          /* 0x23 */
    u8 flag24;          /* 0x24 */
    u8 pad25;           /* 0x25 */
    u8 isFading;        /* 0x26 */
    u8 phase;           /* 0x27 */
    u8 mode;            /* 0x28 */
    u8 skipPending;     /* 0x29 */
    u8 pad2A[5];
    u8 active;          /* 0x2F */
    u8 flags30;         /* 0x30 */
    u8 skipped;         /* 0x31 */
    u8 flags32;         /* 0x32 */
};

/* Contexto de transformación matricial de piezas de logo */
struct intro_matrix_ctx {
    u32 unk00[3];
    void *vtable;       /* 0x0C */
    u32 unk10;          /* 0x10 */
    u32 unk14;          /* 0x14 */
    u32 vectors[16];    /* 0x18 - 0x58 */
};

/* Contexto de ranura de animación para piezas */
struct intro_slot_ctx {
    u32 unk00[3];
    void *vtable;       /* 0x0C */
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u8 flag20;
};

/* Prototipos de funciones de Intro Logos (src/game/ui/intro_logos.c) */
s32  IntroLogos_TriggerUniversalFade(struct intro_logos_state *self);
s32  IntroLogos_StepSequence(struct intro_logos_state *self);
s32  IntroLogos_CheckSkipAndAdvance(struct intro_logos_state *self);
s32  IntroLogos_SetPhaseState(struct intro_logos_state *self, u32 p2, u32 p3, s32 timer, s32 fadeCounter);
s32  IntroLogos_ResetFadeAndAudio(struct intro_logos_state *self, u32 param_2);
s32  IntroLogos_SetSpriteFramePhase(struct intro_logos_state *self, u32 p2, s32 frameIndex);
s32  IntroLogos_DestroyBgMatrix(struct intro_logos_state *self, u32 param_2);
s32  IntroLogos_DispatchAction(u32 p1, u32 p2, s32 actionId);
void *IntroLogos_ConstructActor(void *self);
void IntroLogos_SpawnActor(u16 param_1, u32 x, u32 y);
void *IntroLogos_InitMatrixContext(struct intro_matrix_ctx *self);
void IntroLogos_FillMatrixVectors(void *ctx, u32 vecA, u32 vecB);
void *IntroLogos_InitSlotContext(struct intro_slot_ctx *self);
bool8 IntroLogos_CheckPieceOverlap(s32 **param_1);
void *IntroLogos_InitSimpleMatrix(void *self);
void *IntroLogos_InitAuxMatrix(void *self);
void IntroLogos_SetContextData(void *self, void *data);
void *IntroLogos_InitDirectContext(void *self);
void IntroLogos_CopyTransformState(void *base, u32 p2, u32 p3, u8 p4, s32 p5, s32 p6);
s32  IntroLogos_GetTableOffset(s32 base, s32 row, s32 col);
void IntroLogos_DeleteContext(void *self, u32 flags);
void *IntroLogos_ClearBuffers(void *buffer);
void *IntroLogos_InitVvContext(void *self);
bool8 IntroLogos_UpdateVvMotion(void **param_1);
void *IntroLogos_InitFinalContext(void *self);

/* Prototipos de funciones de Intro Cutscenes (src/game/ui/intro_cutscenes.c) */
void *IntroCutscene_SpawnAkuAkuActor(u16 p1, u32 x, u32 y, u16 p4);
void *IntroCutscene_InitUkaUkaEmitter(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor1(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor2(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor3(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor4(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor5(u32 p1, u16 p2, u16 p3, u32 p4);
void  IntroCutscene_StepDialogueActor6(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor7(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor8(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor9(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor10(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor11(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor12(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor13(s32 *param_1);
void *IntroCutscene_StepDialogueActor14(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor15(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor16(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor17(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor18(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor19(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor20(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor21(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor22(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor23(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor24(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor25(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor26(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor27(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor28(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor29(u16 p1, u16 p2, u16 p3, u16 p4);
void *IntroCutscene_StepDialogueActor30(u16 p1, u16 p2, u16 p3, u16 p4);
void *IntroCutscene_StepDialogueActor31(u16 p1, u16 p2, u16 p3, u16 p4);
void *IntroCutscene_StepDialogueActor32(u16 p1, u16 p2, u16 p3, u16 p4);
void *IntroCutscene_StepDialogueActor33(u16 p1, u16 p2, u16 p3, u32 p4);
void *IntroCutscene_StepDialogueActor34(u16 p1, u16 p2, u16 p3, u32 p4);

#endif /* GUARD_GAME_UI_INTRO_H */
