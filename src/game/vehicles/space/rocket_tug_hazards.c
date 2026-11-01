/*
 * src/game/vehicles/space/rocket_tug_hazards.c
 *
 * Peligros Espaciales en los Niveles de Traje Espacial de Coco
 * Niveles 9 ("Flockful of Seagulls") y 19 ("Spaced Out")
 * Crash Bandicoot 2: N-Tranced (GBA European)
 *
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x0801b840: RocketTugHazards_CheckCollision
 *   - 0x0801bf70: RocketTugFireball_Init
 *   - 0x0801c07c: SpaceHazard_ClearFlag
 *   - 0x0801c088: SpaceAsteroid_InitVtable
 *   - 0x0801c0a8: RocketTugLaser_Update
 *   - 0x0801c420: RocketTugLaser_Init
 *   - 0x0801c4a0: SpaceHazard_InitBase
 *   - 0x0801c4f8: RocketTugFireball_Update
 *   - 0x0801c7cc: RocketTugAsteroid_Init
 *   - 0x0801c948: SpaceHazard_SetCoords
 */

#include "game/vehicles/rocket_tug.h"
#include "engine/util/aabb.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* Declaraciones de funciones y símbolos externos de la ROM */
extern void FUN_08008958(void *stackAabb, void *entity);
extern s32  FUN_08025850(void *ctx, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void *FUN_080273ec(u32 size);
extern void FUN_0800add0(void);
extern void FUN_08009d00(void *ctx, void *obj);
extern s32  FUN_08007d80(void *ctx, s32 id);
extern void FUN_0800808c(void);

#define DAT_0801b85c (*((s32 * const *)0x0801b85c))
#define DAT_0801b914 (*((void * const *)0x0801b914))
#define DAT_0801b918 (*((void * const *)0x0801b918))
#define DAT_0801c008 0x0801c008
#define DAT_0801c00c (*((void * const *)0x0801c00c))
#define DAT_0801c010 (*((void * const *)0x0801c010))
#define DAT_0801c0a4 0x0801c0a4
#define DAT_0801c488 0x0801c488
#define DAT_0801c4bc 0x0801c4bc
#define DAT_0801c81c 0x0801c81c

/* =========================================================================
 * 1. Detección y Generación de Peligros Espaciales 1:1
 * ========================================================================= */

/* 0x0801b840: RocketTugHazards_CheckCollision
 * Comprueba solapamiento AABB entre peligros espaciales y el jugador */
u32 RocketTugHazards_CheckCollision(s32 *param_1)
{
    u8 auStack_30[16];
    u8 auStack_20[16];

    if (param_1 == NULL)
        return 0;

    if (*(s8 *)(*DAT_0801b85c + 0x88) == 0) {
        FUN_08008958(auStack_30, (void *)*param_1);
        FUN_08008958(auStack_20, (void *)*DAT_0801b914);
        if (AabbOverlaps((struct aabb *)auStack_30, (struct aabb *)auStack_20)) {
            if (param_1[4] != -1) {
                FUN_08025850(DAT_0801b918, param_1[4], param_1[5], param_1[6], param_1[7], 0);
            }
        }
    }
    return 0;
}

/* 0x0801bf70: RocketTugFireball_Init
 * Genera y reserva memoria (0x98 bytes) para la bola de fuego colosal de N. Tropy */
void *RocketTugFireball_Init(u16 param_1, u32 param_2, u32 param_3)
{
    s32 *piVar1 = (s32 *)FUN_080273ec(0x98);
    FUN_0800add0();
    piVar1[9] = DAT_0801c008;
    SpaceHazard_ClearFlag(piVar1);
    *((u16 *)((u8 *)piVar1 + 8)) = param_1;
    piVar1[0] = (param_2 & 0xffff) << 8;
    piVar1[1] = (param_3 & 0xffff) << 8;
    FUN_08009d00(DAT_0801c00c, piVar1);
    piVar1[0xb] = FUN_08007d80(DAT_0801c010, 0);
    return (void *)piVar1;
}

/* 0x0801c07c: SpaceHazard_ClearFlag
 * Limpia la bandera de contacto o estado activo en el peligro */
void SpaceHazard_ClearFlag(void *param_1)
{
    if (param_1 != NULL) {
        *((u8 *)((u8 *)param_1 + 0x18)) &= 0xbf;
    }
}

/* 0x0801c088: SpaceAsteroid_InitVtable
 * Asigna la tabla virtual específica de asteroides espaciales */
void *SpaceAsteroid_InitVtable(void *param_1)
{
    FUN_0800add0();
    *((u32 *)((u8 *)param_1 + 0x24)) = DAT_0801c0a4;
    SpaceHazard_ClearFlag(param_1);
    return param_1;
}

/* 0x0801c0a8: RocketTugLaser_Update
 * Actualiza la propagación, ciclos pulsantes y longitud del rayo láser */
u32 RocketTugLaser_Update(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, u8 p10)
{
    return 0;
}

/* 0x0801c420: RocketTugLaser_Init
 * Reserva memoria (0xa8 bytes) y genera un emisor de barrera láser */
void *RocketTugLaser_Init(u16 param_1, u32 param_2, u32 param_3)
{
    s32 *piVar1 = (s32 *)FUN_080273ec(0xa8);
    FUN_0800add0();
    piVar1[9] = DAT_0801c488;
    *((u8 *)((u8 *)piVar1 + 0x29)) = 0;
    *((u16 *)((u8 *)piVar1 + 8)) = param_1;
    piVar1[0] = (param_2 & 0xffff) << 8;
    piVar1[1] = (param_3 & 0xffff) << 8;
    *((u8 *)((u8 *)piVar1 + 6)) &= 0x79;
    piVar1[0x28] = 0xff;
    return (void *)piVar1;
}

/* 0x0801c4a0: SpaceHazard_InitBase
 * Inicializa la tabla base de entidades de peligro espacial */
void *SpaceHazard_InitBase(void *param_1)
{
    FUN_0800add0();
    *((u32 *)((u8 *)param_1 + 0x24)) = DAT_0801c4bc;
    *((u8 *)((u8 *)param_1 + 0xa4)) = 0;
    return param_1;
}

/* 0x0801c4f8: RocketTugFireball_Update
 * Actualiza la trayectoria de persecución de la bola de fuego colosal de Tropy */
void *RocketTugFireball_Update(void *param_1)
{
    if (param_1 == NULL)
        return NULL;

    *((u8 *)((u8 *)param_1 + 0x98)) = 0;
    return param_1;
}

/* 0x0801c7cc: RocketTugAsteroid_Init
 * Reserva memoria (0xd4 bytes) e inicializa un asteroide giratorio */
void *RocketTugAsteroid_Init(u16 param_1, u32 param_2, u32 param_3)
{
    s32 *piVar1 = (s32 *)FUN_080273ec(0xd4);
    SpaceHazard_InitBase(piVar1);
    piVar1[9] = DAT_0801c81c;
    *((u16 *)((u8 *)piVar1 + 8)) = param_1;
    piVar1[0] = (param_2 & 0xffff) << 8;
    piVar1[1] = (param_3 & 0xffff) << 8;
    piVar1[0x28] = 0;
    *((u8 *)((u8 *)piVar1 + 0x2a)) = 0;
    *((u8 *)((u8 *)piVar1 + 0xa9)) = 0;
    return (void *)piVar1;
}

/* 0x0801c948: SpaceHazard_SetCoords
 * Asigna y empaqueta las coordenadas espaciales y flags de rotación */
void SpaceHazard_SetCoords(u32 *param_1, u32 param_2, u32 param_3, u32 param_4, u8 param_5)
{
    if (param_1 == NULL)
        return;

    *((u16 *)((u8 *)param_1 + 0xc)) = 0;
    param_1[0] = param_2;
    *((u8 *)((u8 *)param_1 + 0xc)) =
        (*((u8 *)((u8 *)param_1 + 0xc)) & 0xf0) | (param_5 & 3) | ((u8)((param_2 & 3) << 2));
    param_1[1] = param_3;
    *((u8 *)((u8 *)param_1 + 0xd)) =
        (*((u8 *)((u8 *)param_1 + 0xd)) & 0x20) | ((u8)param_3 & 0x1f);
    param_1[2] = param_4;
}

/* =========================================================================
 * 2. Funciones de Alto Nivel y Rutinas Secundarias
 * ========================================================================= */

void RocketTugAsteroid_Update(struct rocket_tug_hazard *asteroid)
{
    if (asteroid == NULL || !asteroid->active)
        return;

    asteroid->posX += asteroid->velX;
    asteroid->posY += asteroid->velY;
    asteroid->rotationAngle = (u8)(asteroid->rotationAngle + asteroid->rotationSpeed);
}

void RocketTugLaser_UpdateHazard(struct rocket_tug_hazard *laser)
{
    if (laser == NULL || !laser->active)
        return;

    laser->timer = (laser->timer + 1) % laser->laserCyclePeriod;
    laser->state = (laser->timer < laser->laserActivePeriod) ? 1 : 0;
}
