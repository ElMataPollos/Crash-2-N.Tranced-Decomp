#ifndef GUARD_GAME_LEVEL_BG_AFFINE_H
#define GUARD_GAME_LEVEL_BG_AFFINE_H

#include "core.h"
#include "engine/util/math_util.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/aabb.h"

/*
 * include/game/level/bg_affine.h
 *
 * Motor de Fondos Rotacionales Afines (Mode 7) y Matrices de Transformación
 * Vicarious Visions GBA Engine - Crash Bandicoot 2: N-Tranced
 * Rango ROM asignado: 0x0800c000 - 0x08010000 (34 funciones).
 */

/* Vector 3D de coordenadas y velocidades enteras/punto fijo 24.8 */
struct vec3_s32 {
    s32 x;
    s32 y;
    s32 z;
};

/* Elemento del marco de pila de transformación de matriz */
struct bg_matrix_stack_frame {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};

/* Controlador de Transformación y Matrices Afines (bg_matrix.c) */
struct bg_matrix_controller {
    struct sprite_obj *sprite;                  /* 0x000: Objeto de sprite asociado */
    u32 unk_004;                                /* 0x004 */
    s32 state;                                  /* 0x008: Estado interno / temporizador */
    const void *vtable;                         /* 0x00C: Puntero a tabla virtual */
    struct bg_matrix_stack_frame stack[32];     /* 0x010: Pila de estados/matrices (32 * 12 = 384 bytes) */
    s32 stackTop;                               /* 0x190: Índice de la cima de la pila (offset 400) */
    u8 pad_194[4];                              /* 0x194 */
    s32 velX;                                   /* 0x198: Velocidad X / offset X (param_1[0x66]) */
    s32 velY;                                   /* 0x19C: Velocidad Y / offset Y (param_1[0x67]) */
    s32 targetX;                                /* 0x1A0: Destino X (param_1[0x68]) */
    s32 targetY;                                /* 0x1A4: Destino Y (param_1[0x69]) */
    s32 targetZ;                                /* 0x1A8: Destino Z (param_1[0x6A]) */
    s32 stepX;                                  /* 0x1AC: Paso X (param_1[0x6B]) */
    s32 stepY;                                  /* 0x1B0: Paso Y (param_1[0x6C]) */
    s32 stepZ;                                  /* 0x1B4: Paso Z (param_1[0x6D]) */
    s32 unk_1B8;                                /* 0x1B8 */
    s32 unk_1BC;                                /* 0x1BC */
    s32 unk_1C0;                                /* 0x1C0 */
    s32 scaleX;                                 /* 0x1C4: Escala X en 24.8 (param_1[0x71]) */
    s32 scaleY;                                 /* 0x1C8: Escala Y en 24.8 (param_1[0x72]) */
    s32 unk_1CC;                                /* 0x1CC: Descriptor de matriz (param_1[0x73]) */
    s32 unk_1D0;                                /* 0x1D0: Comando / script activo (param_1[0x74]) */
    s32 syncTimer;                              /* 0x1D4: Temporizador sincronizado (param_1[0x75]) */
    u8 reachedTarget;                           /* 0x1D8: Bandera de destino alcanzado (offset 0x1D8) */
    u8 pad_1D9[3];                              /* 0x1D9 */
    u8 pad_1DC[20];                             /* 0x1DC */
    s32 animIndex;                              /* 0x1F0: Índice de animación (param_1[0x7C]) */
    s32 unk_1F4;                                /* 0x1F4 */
    s32 stepTimer;                              /* 0x1F8: Temporizador de paso (param_1[0x7E]) */
    s32 terrainTileX;                           /* 0x1FC: Celda X de terreno (param_1[0x7F]) */
    s32 terrainTileY;                           /* 0x200: Celda Y de terreno (param_1[0x80]) */
};

/* Entidad secundaria de fondo afín (bg_affine.c) */
struct bg_affine_entity {
    struct sprite_obj *sprite;                  /* 0x00 */
    u32 unk_04;                                 /* 0x04 */
    s32 state;                                  /* 0x08 */
    const void *vtable;                         /* 0x0C */
    u32 priorityFlags;                          /* 0x10 */
    u32 spawnParam;                             /* 0x14 */
    u8 pad_18[0x18];                            /* 0x18 */
    s32 timerLo;                                /* 0x2C */
    s32 timerHi;                                /* 0x30 */
};

/* =========================================================================
 * Prototipos: bg_matrix.c (0x0800c8fc - 0x0800e62c, 24 funciones)
 * ========================================================================= */
void BgMatrix_ResetVelocity(void *obj);
u32  BgMatrix_CheckBodyBoxOverlap(void *entity, void *targetBox);
void BgMatrix_SetTargetVelocity(void *obj, s32 vx, s32 vy, s32 vz);
void BgMatrix_DecrementTimer(void *obj);
void BgMatrix_IncrementCounter(void *obj);
u32  BgMatrix_GetElement(void *obj, s32 index);
void BgMatrix_Stub(void);
void BgMatrix_SetState(void *obj, u32 state);
void BgMatrix_ApplyOrientation(void *unused, void *obj, const s32 *vec);
u32  BgMatrix_SetSpriteAnim(void *ctx, struct sprite_obj *sprite, u32 animId);
void BgMatrix_Destroy(void *obj, u32 flags);
void BgMatrix_Init(void *obj);
void BgMatrix_PopState(struct bg_matrix_controller *ctrl);
void BgMatrix_StepTransform(struct bg_matrix_controller *ctrl);
void BgMatrix_ProcessCommand(struct bg_matrix_controller *ctrl, s32 cmdIndex);
void BgMatrix_InterpolatePosition(struct bg_matrix_controller *ctrl, const s32 *targetPos);
u32  BgMatrix_RaycastProbe(void *unused, s32 x0, s32 y0, s32 x1, s32 y1);
void BgMatrix_InterpolateToTarget(struct bg_matrix_controller *ctrl);
void BgMatrix_ApplyRotationTrig(struct bg_matrix_controller *ctrl);
u32  BgMatrix_CheckTerrainCondition(struct bg_matrix_controller *ctrl);
u32  BgMatrix_CheckYThreshold(struct bg_matrix_controller *ctrl);
void BgMatrix_PushState(struct bg_matrix_controller *ctrl);
void BgMatrix_ResetState(struct bg_matrix_controller *ctrl);
void *BgMatrix_Construct(struct bg_matrix_controller *ctrl);

/* =========================================================================
 * Prototipos: bg_affine.c (0x0800e67c - 0x0800fdf8, 10 funciones)
 * ========================================================================= */
void BgAffine_SetScale(struct bg_matrix_controller *ctrl, s32 scaleX, s32 scaleY);
void BgAffine_StoreCoords(struct bg_matrix_controller *ctrl);
void BgAffine_SetOffset(struct bg_matrix_controller *ctrl, s32 offsetX, s32 offsetY);
void BgAffine_SpawnDustParticles(void *entity);
void BgAffine_CheckVisibility(void *entity);
void BgAffine_UpdateEntity(void *entity);
void BgAffine_InitSecondary(struct bg_affine_entity *entity);
void *BgAffine_ConstructSecondary(struct bg_affine_entity *entity);
void BgAffine_SetPriorityFlags(struct bg_affine_entity *entity, u32 flags);
u32  BgAffine_DispatchMode7(void *param_1, s32 param_2, u32 param_3, u32 param_4,
                            u32 param_5, s32 param_6, s32 param_7, u32 param_8,
                            u8 param_9, u8 param_10, u8 param_11);

#endif /* GUARD_GAME_LEVEL_BG_AFFINE_H */
