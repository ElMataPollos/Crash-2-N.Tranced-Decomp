/*
 * src/game/level/bg_affine.c
 *
 * Motor de Fondos Rotacionales Afines (Mode 7) y Entidades Secundarias
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1:1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x0800e67c - 0x08010000 (10 funciones).
 */

#include "core.h"
#include "engine/util/math_util.h"
#include "game/level/bg_affine.h"

/* Tipos y macros de compatibilidad de Ghidra */
#ifndef CONCAT44
#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
#endif

typedef u8  undefined1;
typedef u16 undefined2;
typedef u32 undefined4;
typedef u64 undefined8;
typedef u8  byte;
typedef u32 uint;
typedef void (*code)(void);

/* Declaraciones de funciones externas del motor */
extern void SpriteObj_SetVisible(void *sprite);
extern void Sprite_GetFrameBox0(void *box, void *sprite);
extern s32  AnimQueue_ProcessQueue(void *queue, u32 b0, u32 b1, u32 b2, u32 b3);
extern void AnimQueue_CheckCollisions(void *queue, u32 b0, u32 b1, u32 b2, u32 b3, s32 arg5, void *sprite);
extern u8   AnimQueue_TransformBox(void *sprite, u32 mode, s32 arg2);
extern void *DynEntity_SpawnWithParams(void *mgr, u32 param1, s32 x, s32 y, u8 dir);
extern void BrightnessFade_IsActive(void *mgr, u32 mode, u32 alpha);
extern void Entity_SetPosRaw(void *entity, s32 x, s32 y);
extern u8   _call_via_r1(void *arg, void *fn);
extern void _call_via_r4(void *arg0, s32 arg1, u32 arg2, u32 arg3, ...);
extern u32  __udivsi3(u32 a, u32 b);
extern void FUN_080110f4(void *entity);
extern void FUN_0801116c(void *entity);
extern void FUN_08010380(void *entity);
extern void FUN_080102bc(void *entity);
extern void FUN_080105c4(void *entity, s32 p1, u32 p2, u32 p3);
extern void FUN_08010d20(void *entity, s32 p1);
extern void FUN_080103dc(void *entity);

/* Literales de datos y punteros de baserom.gba */
static void ***const DAT_0800e79c = (void ***)0x02000e88;
static u32 *const DAT_0800e7a0 = (u32 *)0x020001cc;
static const void *const DAT_0800e7a4 = (const void *)0x0000ffff;
static void **const DAT_0800e900 = (void **)0x02000eb4;
static void **const DAT_0800e94c = (void **)0x02000ec0;
static void **const DAT_0800ea3c = (void **)0x02000ea4;
static void **const DAT_0800ea40 = (void **)0x02000e8c;
static const void *const DAT_0800ea84 = (const void *)0x087f8a2c;
static void **const DAT_0800fe90 = (void **)0x02000e88;
static void **const DAT_0800fe94 = (void **)0x02000e6c;
static void **const DAT_0800fec4 = (void **)0x02000e88;
static void **const DAT_0800ff10 = (void **)0x02000e6c;
static const void *const DAT_0800ffc4 = (const void *)0x081cfc04;
static void **const DAT_0800ffc8 = (void **)0x02000e88;
static void **const DAT_080101ec = (void **)0x02000e88;

/* =========================================================================
 * 0x0800e67c -> BgAffine_SetScale
 * ========================================================================= */
void BgAffine_SetScale(struct bg_matrix_controller *ctrl, s32 scaleX, s32 scaleY)
{
    u8 *p = (u8 *)ctrl;
    *(s32 *)(p + 0x1c4) = scaleX << 8;
    *(s32 *)(p + 0x1c8) = scaleY << 8;
}

/* =========================================================================
 * 0x0800e6b4 -> BgAffine_StoreCoords
 * ========================================================================= */
void BgAffine_StoreCoords(struct bg_matrix_controller *ctrl)
{
    s32 *p = (s32 *)ctrl;
    s32 *dst = *(s32 **)p;
    dst[0] = p[0x71];
    dst[1] = p[0x72];
}

/* =========================================================================
 * 0x0800e710 -> BgAffine_SetOffset
 * ========================================================================= */
void BgAffine_SetOffset(struct bg_matrix_controller *ctrl, s32 offsetX, s32 offsetY)
{
    u8 *p = (u8 *)ctrl;
    *(s32 *)(p + 0x198) = offsetX << 8;
    *(s32 *)(p + 0x19c) = offsetY << 8;
}

/* =========================================================================
 * 0x0800e754 -> BgAffine_SpawnDustParticles
 * ========================================================================= */
void BgAffine_SpawnDustParticles(void *entity)
{
    s32 *p = (s32 *)entity;
    s32 posX = *p;
    s32 camX = **(s32 **)*DAT_0800e79c;
    u32 diff = ((posX >> 8) - (camX >> 8)) - 0xa1;
    if (diff < 0xef) {
        u32 timerDiff = (*DAT_0800e7a0 + p[0xb]) - p[0xc];
        if (__udivsi3(timerDiff, 0) == 0) {
            _call_via_r4((void *)DAT_0800e7a4, (posX >> 8) & 0xffff, ((u32)p[1]) >> 8, 0);
        }
    }
}

/* =========================================================================
 * 0x0800e7ec -> BgAffine_CheckVisibility
 * ========================================================================= */
void BgAffine_CheckVisibility(void *entity)
{
    s32 *p = (s32 *)entity;
    u8 *sprite = *(u8 **)p;
    u8 *vtable = *(u8 **)(sprite + 0x24);
    s16 offset = *(s16 *)(vtable + 0x30);
    u8 visible = _call_via_r1(sprite + offset, *(void **)(vtable + 0x34));
    if (visible == 0) {
        SpriteObj_SetVisible(sprite);
    }
}

/* =========================================================================
 * 0x0800e84c -> BgAffine_UpdateEntity
 * ========================================================================= */
void BgAffine_UpdateEntity(void *entity)
{
    u32 b0, b1, b2, b3;
    bool spawned = false;
    s32 *p = (s32 *)entity;
    u8 *sprite = *(u8 **)p;
    u8 *vtable = *(u8 **)(sprite + 0x24);
    s16 offset = *(s16 *)(vtable + 0x30);
    u8 visible = _call_via_r1(sprite + offset, *(void **)(vtable + 0x34));

    if (visible == 0) {
        if ((p[4] & 1) == 0) {
            SpriteObj_SetVisible(sprite);
        }
    } else {
        if (((sprite[0x18] >> 3) & 1) == 0 &&
            (sprite[0x4c] == 0 || (p[4] & 0x20) == 0)) {
            if ((p[4] & 0x10) != 0) {
                Sprite_GetFrameBox0(&b0, sprite);
                s32 qret = AnimQueue_ProcessQueue(*DAT_0800e900, b0, b1, b2, b3);
                if (qret == 0) {
                    Sprite_GetFrameBox0(&b0, sprite);
                    AnimQueue_CheckCollisions(*DAT_0800e94c, b0, b1, b2, b3, 0, sprite);
                } else if ((*(u8 *)(qret + 0x6d) & 0x7f) != 1) {
                    u8 *qvt = *(u8 **)(qret + 0x24);
                    _call_via_r4((u8 *)qret + *(s16 *)(qvt + 0x88), 1,
                                 sprite[10], sprite[0x30], sprite);
                    SpriteObj_SetVisible(sprite);
                }
            }
        } else {
            SpriteObj_SetVisible(sprite);
        }
    }

    if ((s8)sprite[0x18] < 0 && (p[4] & 2) != 0) {
        u8 b30 = sprite[0x30];
        if ((b30 & 8) != 0) {
            if (AnimQueue_TransformBox(sprite, 8, 0) != 0) {
                SpriteObj_SetVisible(sprite);
                spawned = true;
            }
        } else if ((b30 & 4) != 0) {
            if (AnimQueue_TransformBox(sprite, 4, 0) != 0) {
                SpriteObj_SetVisible(sprite);
                spawned = true;
            }
        }

        if ((b30 & 2) != 0) {
            if (AnimQueue_TransformBox(sprite, 2, 0) != 0) {
                SpriteObj_SetVisible(sprite);
                spawned = true;
            }
        } else if ((b30 & 1) != 0) {
            if (AnimQueue_TransformBox(sprite, 1, 0) != 0) {
                SpriteObj_SetVisible(sprite);
                spawned = true;
            }
        }
    }

    s32 sx = *(s32 *)sprite >> 8;
    s32 *mapLimits = *(s32 **)(*DAT_0800ea3c + 0x10);
    if (sx < 0 || (mapLimits[4] << 8 >> 8) < sx) {
        SpriteObj_SetVisible(sprite);
    }
    s32 sy = ((s32 *)sprite)[1] >> 8;
    if (sy < 0 || (mapLimits[5] << 8 >> 8) < sy) {
        SpriteObj_SetVisible(sprite);
    }

    if ((sprite[6] & 1) != 0 && p[5] != 0) {
        if ((spawned && (p[4] & 0x40) != 0) || ((p[4] & 0x40) == 0)) {
            void *spawnedEnt = DynEntity_SpawnWithParams(
                *DAT_0800ea40, p[5], *(s32 *)sprite >> 8, ((s32 *)sprite)[1] >> 8,
                (sprite[0xd] & 0x1f) >> 4);
            if ((sprite[0x18] >> 4) & 1) {
                *(u8 *)((u8 *)spawnedEnt + 0x18) |= 0x10;
            }
        }
    }
}

/* =========================================================================
 * 0x0800ea48 -> BgAffine_InitSecondary
 * ========================================================================= */
void BgAffine_InitSecondary(struct bg_affine_entity *entity)
{
    entity->priorityFlags = 0x26;
    entity->spawnParam = 0;
}

/* =========================================================================
 * 0x0800ea68 -> BgAffine_ConstructSecondary
 * ========================================================================= */
void *BgAffine_ConstructSecondary(struct bg_affine_entity *entity)
{
    BgMatrix_Init(entity);
    entity->vtable = DAT_0800ea84;
    BgAffine_InitSecondary(entity);
    return entity;
}

/* =========================================================================
 * 0x0800eac8 -> BgAffine_SetPriorityFlags
 * ========================================================================= */
void BgAffine_SetPriorityFlags(struct bg_affine_entity *entity, u32 flags)
{
    entity->priorityFlags = flags;
    if (flags & 1) {
        *(u8 *)((u8 *)entity->sprite + 0x18) |= 0x10;
    }
}

/* =========================================================================
 * 0x0800fdf8 -> BgAffine_DispatchMode7
 * ========================================================================= */
u32 BgAffine_DispatchMode7(void *param_1, s32 param_2, u32 param_3, u32 param_4,
                           u32 param_5, s32 param_6, s32 param_7, u32 param_8,
                           u8 param_9, u8 param_10, u8 param_11)
{
    u8 *p1 = (u8 *)param_1;
    u8 b1 = p1[0x6d];
    s32 *player;

    if ((b1 & 0x7f) == 0) {
        if ((param_3 - 2 < 2) || (param_3 == 5)) {
            char subMode = (char)p1[0x6e];
            u8 *mgr = (u8 *)*DAT_0800fe90;
            u32 flag4 = mgr[0x30] & 4;

            if (flag4 == 0) {
                if (subMode == 13) {
                    if (param_3 == 2) {
                        p1[0x6d] = b1 | 0x80;
                        mgr[0xa0] = 1;
                        param_3 = 1;
                    }
                } else if (param_2 == 2) {
                    if (subMode == 4 || subMode == 8) {
                        BrightnessFade_IsActive(*DAT_0800fe94, 0x21, 0x100);
                        u8 *mvt = *(u8 **)(mgr + 0x24);
                        _call_via_r4(mgr + *(s16 *)(mvt + 0x88), 0, 0x10, 8, param_1);
                    } else {
                        u8 *mvt = *(u8 **)(mgr + 0x24);
                        _call_via_r4(mgr + *(s16 *)(mvt + 0x88), 0, 0xf, 8, param_1,
                                     (u32)param_9, (u32)param_10, (u32)param_11);
                    }
                    u8 *fec = (u8 *)*DAT_0800fec4;
                    *(s32 *)(fec + 0x84) = 0;
                    *(s32 *)(fec + 0x74) = 0;
                    *(s32 *)(fec + 0x78) = 0;
                    *(s32 *)(fec + 0x7c) = 0;
                } else if ((param_2 - 5U < 2) && (subMode == 8)) {
                    BrightnessFade_IsActive(*DAT_0800ff10, 0x21, 0x100);
                    u8 *mvt = *(u8 **)(mgr + 0x24);
                    _call_via_r4(mgr + *(s16 *)(mvt + 0x88), 0, 0x10, 8, param_1);
                    *(u32 *)(mgr + 0x84) = flag4;
                    *(u32 *)(mgr + 0x74) = flag4;
                    *(u32 *)(mgr + 0x78) = flag4;
                    *(u32 *)(mgr + 0x7c) = flag4;
                }
            }
        }

        if (param_3 == 3 && p1[0x6e] == 0xf && (*(u32 *)(p1 + 0x68) & 7) == 3) {
            p1[0x6e] = 0xe;
            *(u32 *)(p1 + 0x68) = 0;
            param_3 = *(u32 *)((u8 *)DAT_0800ffc4 + (u32)p1[0x6e] * 0x20 + param_2 * 4);
        }

        if (param_3 == 1 && param_2 == 4) {
            u8 *pObj = (u8 *)*DAT_0800ffc8;
            if (pObj[0xb2] == 1 && (pObj[0x30] & 0xc) == 0) {
                param_3 = *(u32 *)((u8 *)DAT_0800ffc4 + (u32)p1[0x6e] * 0x20 + 0x10);
                pObj[0xb2] = 2;
                pObj[0xb2] += 1;
                pObj[0xb2] += 1;
                pObj[0xb2] += 1;
            }
        }

        /* Salto a través de la tabla de 6 casos de Mode 7 (0x0800ffd0) */
        switch (param_3) {
        case 0:
        case 1: {
            u8 *mgr = (u8 *)*DAT_0800fe90;
            if ((mgr[0x30] & 4) == 0 && param_5 != 0) {
                if ((param_4 == 8 && param_6 > 1) || (param_6 <= 1 && param_3 == 1)) {
                    *(void **)(mgr + 0xcc) = param_1;
                    mgr[0x88] = 8;
                    param_7 = *(s32 *)(mgr + 4) - ((param_6 - 1) << 8);
                    param_8 = 0;
                    param_6 = *(s32 *)mgr;
                }
            }
            if (param_3 == 1) {
                if (param_4 - 1 <= 1) {
                    param_8 = 0;
                    param_6 = *(s32 *)*DAT_0800fe90;
                }
                if (p1[0x6e] == 6) {
                    FUN_080110f4(param_1);
                } else if (p1[0x6e] == 3) {
                    FUN_0801116c(param_1);
                }
            }
            break;
        }
        case 2:
            if (p1[0x6e] == 0xe) {
                FUN_08010380(param_1);
            } else if (p1[0x6e] == 0xc) {
                FUN_080102bc(param_1);
            } else {
                p1[0x6d] |= 0x80;
                *(u8 *)((u8 *)*DAT_0800fe90 + 0xa0) = 1;
            }
            break;
        case 3:
            if (param_2 - 5U <= 1) {
                FUN_080105c4(param_1, 0, 0, 0);
            } else if (*(s32 *)(p1 + 0x64) != 0) {
                FUN_080105c4(param_1, 0, 0, 4);
            } else if (param_2 == 2) {
                FUN_080105c4(param_1, 0, param_9, param_4);
            } else {
                player = (s32 *)*DAT_0800ffc8;
                u8 *pPlayer = (u8 *)player;
                if (pPlayer[0xb4] == 0 || param_5 != 0) {
                    if (param_4 == 8 || param_4 == 4) {
                        FUN_080105c4(param_1, 0, 0, param_4);
                        if (pPlayer[0xa8] == 0 && pPlayer[0xb4] <= 4) {
                            *(void **)(pPlayer + 0xb8 + pPlayer[0xb4] * 4) = param_1;
                        }
                        if (pPlayer[0xa8] == 0) {
                            pPlayer[0xb4] += 1;
                        }
                    }
                }
            }
            break;
        case 4:
            if ((p1[0x6d] & 0x7f) == 0) {
                FUN_08010d20(param_1, 1);
            }
            break;
        case 5:
            FUN_080103dc(param_1);
            break;
        default:
            break;
        }
    }

    /* Epílogo: actualiza posición cruda y despacha colisiones/eventos */
    u8 *dstEnt = (u8 *)*DAT_080101ec;
    if (dstEnt[0xe8] == 0) {
        Entity_SetPosRaw(dstEnt, param_6, param_7);
    }
    if (param_8 != 0) {
        u8 *dvt = *(u8 **)(dstEnt + 0x24);
        _call_via_r4(dstEnt + *(s16 *)(dvt + 0x88), 0, 0xe, param_8, param_1,
                     (u32)param_9, (u32)param_10, (u32)param_11);
        *(u32 *)(dstEnt + 0x94) |= param_8;
    }

    return 0;
}
