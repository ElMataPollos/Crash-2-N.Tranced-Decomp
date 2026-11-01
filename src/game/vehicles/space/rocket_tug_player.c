/*
 * src/game/vehicles/space/rocket_tug_player.c
 *
 * Controlador del Jugador: Coco Bandicoot en Traje Espacial con Remolcador
 * Niveles 9 ("Flockful of Seagulls") y 19 ("Spaced Out")
 * Crash Bandicoot 2: N-Tranced (GBA European)
 *
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x0801b934: RocketTug_InitVtable
 *   - 0x0801b970: RocketTug_Create
 *   - 0x0801bc14: RocketTug_Update
 *   - 0x0801bcb4: RocketTug_ResetSpeed
 *   - 0x0801bd18: RocketTug_BoostThroughGate
 *   - 0x0801bdd4: RocketTug_CollectCrystal
 *   - 0x0801c3e0: RocketTug_Hurt
 *   - 0x0801cbcc: RocketTug_CheckGateCollision
 *   - 0x0801cc9c: RocketTug_CheckLaserCollision
 *   - 0x0801cda8: RocketTug_SpawnComplex
 */

#include "game/vehicles/rocket_tug.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* Declaraciones de funciones y símbolos externos de la ROM */
extern void FUN_0800cdf8(void);
extern void *FUN_080273ec(u32 size);
extern void FUN_0801c4a0(void);
extern void FUN_0800916c(void);
extern s32  FUN_0804796c(s32 param1, u32 param2);
extern void FUN_08047978(s32 target, s32 a, u8 b, s32 c, u32 d);
extern void FUN_08008198(void *dst, u32 a, u32 b);
extern void *FUN_08022ccc(void *ctx);
extern u8   FUN_08022b30(void *ctx);
extern s32  FUN_0800ad0c(u16 a, u16 b, u16 c, u16 d);

#define DAT_0801b958 0x0801b958
#define DAT_0801b9e4 0x0801b9e4
#define DAT_0801be78 (*((s32 * const *)0x0801be78))
#define DAT_0801be7c (*((s32 * const *)0x0801be7c))
#define DAT_0801c41c (*((void * const *)0x0801c41c))
#define DAT_0801cc90 (*((void * const *)0x0801cc90))
#define DAT_0801cd98 (*((void * const *)0x0801cd98))
#define DAT_0801ced8 (*((s32 * const *)0x0801ced8))

/* =========================================================================
 * 1. Control del Jugador y Ciclo de Vida 1:1
 * ========================================================================= */

/* 0x0801b934: RocketTug_InitVtable
 * Inicializa la tabla virtual y parámetros por defecto de la entidad */
void *RocketTug_InitVtable(void *param_1)
{
    FUN_0800cdf8();
    *((u32 *)((u8 *)param_1 + 0xc)) = DAT_0801b958;
    *((u32 *)((u8 *)param_1 + 0x10)) = 0xffffffff;
    *((u32 *)((u8 *)param_1 + 0x14)) = 0;
    *((u8 *)((u8 *)param_1 + 0x18)) = 0;
    *((u32 *)((u8 *)param_1 + 0x1c)) = 0xffffffff;
    return param_1;
}

/* 0x0801b970: RocketTug_Create
 * Asigna memoria (0xdc bytes) y genera el controlador del remolcador espacial */
void *RocketTug_Create(u16 param_1, u32 param_2, u32 param_3)
{
    s32 *piVar1 = (s32 *)FUN_080273ec(0xdc);
    FUN_0801c4a0();
    piVar1[9] = DAT_0801b9e4;
    RocketTug_ResetSpeed(piVar1);
    *((u16 *)((u8 *)piVar1 + 8)) = param_1;
    piVar1[0] = (param_2 & 0xffff) << 8;
    piVar1[1] = (param_3 & 0xffff) << 8;
    *((u8 *)((u8 *)piVar1 + 0x2b)) = 0;
    *((u8 *)((u8 *)piVar1 + 0x36)) = 0;
    *((u8 *)((u8 *)piVar1 + 6)) &= 0x79;
    return (void *)piVar1;
}

/* 0x0801bc14: RocketTug_Update
 * Actualización cíclica por fotograma: avanza animaciones y despacha físicas */
u32 RocketTug_Update(void *param_1)
{
    s32 iVar1;

    if (param_1 == NULL)
        return 0;

    FUN_0800916c();
    iVar1 = *((s32 *)((u8 *)param_1 + 100));
    if (iVar1 != 0 && *((s8 *)((u8 *)param_1 + 0xbc)) != 0) {
        FUN_0804796c(iVar1 + (s32)*(s16 *)(*(s32 *)(iVar1 + 0xc) + 8),
                     *(u32 *)(*(s32 *)(iVar1 + 0xc) + 0xc));
    }
    if (*((s8 *)((u8 *)param_1 + 0xac)) != 0 && *((s32 *)((u8 *)param_1 + 0xb8)) != 0) {
        RocketTugPhysics_UpdateZeroG((s32 *)param_1);
    }
    return 0;
}

/* 0x0801bcb4: RocketTug_ResetSpeed
 * Restablece las velocidades vectoriales y banderas de movimiento del remolcador */
u32 RocketTug_ResetSpeed(void *param_1)
{
    if (param_1 == NULL)
        return 0;

    *((u8 *)((u8 *)param_1 + 0x18)) &= 0xbf;
    *((u32 *)((u8 *)param_1 + 0xb0)) = 0;
    *((u32 *)((u8 *)param_1 + 0xb4)) = 0;
    *((u32 *)((u8 *)param_1 + 0xb8)) = 0;

    if (*((s32 *)((u8 *)param_1 + 0x10)) == 0) {
        *((u8 *)((u8 *)param_1 + 0xbc)) = 1;
    } else {
        *((u8 *)((u8 *)param_1 + 0xbc)) = 0;
    }
    return 0;
}

/* 0x0801bd18: RocketTug_BoostThroughGate
 * Transfiere los parámetros de impulso turbo al atravesar compuertas aceleradoras */
u32 RocketTug_BoostThroughGate(void *param_1)
{
    if (param_1 == NULL)
        return 0;

    if (*((s8 *)((u8 *)param_1 + 0xd8)) != 0) {
        *((u8 *)((u8 *)param_1 + 0xd8)) = 0;
        *((u32 *)((u8 *)param_1 + 0x68)) = *((u32 *)((u8 *)param_1 + 0xc0));
        *((u32 *)((u8 *)param_1 + 0x6c)) = *((u32 *)((u8 *)param_1 + 0xc4));
        *((u32 *)((u8 *)param_1 + 0x70)) = *((u32 *)((u8 *)param_1 + 200));
        *((u32 *)((u8 *)param_1 + 0x74)) = *((u32 *)((u8 *)param_1 + 0xcc));
        *((u32 *)((u8 *)param_1 + 0x78)) = *((u32 *)((u8 *)param_1 + 0xd0));
        *((u32 *)((u8 *)param_1 + 0x7c)) = *((u32 *)((u8 *)param_1 + 0xd4));
    }
    return 0;
}

/* 0x0801bdd4: RocketTug_CollectCrystal
 * Asegura la captura de Cristales de Poder y los ancla al remolque del jugador */
u32 RocketTug_CollectCrystal(s32 *param_1)
{
    u8 bVar1;
    s32 iVar2, iVar3;

    if (param_1 == NULL)
        return 0;

    bVar1 = *((u8 *)((s32)param_1 + 0x19)) >> 2;
    if ((bVar1 & 1) == 0) {
        *((u8 *)((s32)param_1 + 0x19)) =
            (*((u8 *)((s32)param_1 + 0x19)) & 0xfb) | (((bVar1 ^ 1) & 1) << 2);
    }

    *(s32 **)(*DAT_0801be78 + 0x10) = param_1;
    iVar2 = *(s32 *)*DAT_0801be7c;
    iVar3 = ((s32 *)*DAT_0801be7c)[1];
    *param_1 = iVar2 + 0x1e00;
    param_1[1] = iVar3;
    return 0;
}

/* 0x0801c3e0: RocketTug_Hurt
 * Aplica daño al jugador, activa efectos de impacto y sonido de golpe */
u32 RocketTug_Hurt(u32 p1, u32 p2, u32 p3, s32 p4)
{
    if (p4 != 4) {
        FUN_08047978((s32)DAT_0801c41c +
                     (s32)*(s16 *)(*(s32 *)((s32)DAT_0801c41c + 0x24) + 0x88),
                     0, 0xe, p4, p1);
    }
    FUN_08008198((void *)DAT_0801c41c, p2, p3);
    return 0;
}

/* 0x0801cbcc: RocketTug_CheckGateCollision
 * Comprueba interacción con anillos de aceleración (boost gates) */
u32 RocketTug_CheckGateCollision(u16 p1, u16 p2, u16 p3, u16 p4)
{
    void *puVar1 = DAT_0801cc90;
    u8 *pbVar3 = (u8 *)FUN_08022ccc(DAT_0801cc90);

    if ((*pbVar3 & 1) == 0 && FUN_08022b30(puVar1) == 0) {
        FUN_0800ad0c(p1, p2, p3, p4);
    }
    return 0;
}

/* 0x0801cc9c: RocketTug_CheckLaserCollision
 * Comprueba interacción con barreras láser espaciales */
u32 RocketTug_CheckLaserCollision(u16 p1, u16 p2, u16 p3, u16 p4)
{
    void *puVar1 = DAT_0801cd98;
    u8 *pbVar3 = (u8 *)FUN_08022ccc(DAT_0801cd98);

    if ((*pbVar3 & 2) == 0 && FUN_08022b30(puVar1) == 0) {
        FUN_0800ad0c(p1, p2, p3, p4);
    }
    return 0;
}

/* 0x0801cda8: RocketTug_SpawnComplex
 * Generador compuesto de entidades de apoyo del remolcador espacial */
u32 RocketTug_SpawnComplex(u16 p1, u16 p2, u16 p3, u32 p4)
{
    void *obj = RocketTug_Create(p1, p2, p3);
    *((u32 *)((u8 *)obj + 0xa8)) = 1;
    return 0;
}

/* =========================================================================
 * 2. Funciones de Alto Nivel y Manejo de Entradas
 * ========================================================================= */

void RocketTug_Init(struct rocket_tug_player *player, s32 initX, s32 initY)
{
    if (player == NULL)
        return;

    player->phys.posX = initX;
    player->phys.posY = initY;
    player->phys.velX = 0;
    player->phys.velY = 0;
    player->phys.accelX = 0;
    player->phys.accelY = 0;
    player->phys.angle = 0;
    player->phys.targetAngle = 0;
    player->phys.radius = ROCKET_TUG_DEFAULT_RADIUS;
    player->phys.mass = ROCKET_TUG_DEFAULT_MASS;
    player->phys.damping = ROCKET_TUG_SPACE_DAMPING;
    player->phys.maxSpeed = ROCKET_TUG_MAX_SPEED;
    player->phys.thrustPower = ROCKET_TUG_THRUST_ACCEL;
    player->phys.flags = 0;
    player->phys.minX = INT_TO_Q8(16);
    player->phys.maxX = INT_TO_Q8(224);
    player->phys.minY = INT_TO_Q8(16);
    player->phys.maxY = INT_TO_Q8(144);

    player->state = ROCKET_TUG_STATE_FLY_ZERO_G;
    player->prevState = ROCKET_TUG_STATE_IDLE;
    player->stateTimer = 0;
    player->boostTimer = 0;
    player->boostCharge = 100;
    player->alertTimer = 0;
    player->fireballDist = INT_TO_Q8(999);
    player->invincibleTimer = 0;
    player->flashTimer = 0;
    player->health = ROCKET_TUG_DEFAULT_HEALTH;
    player->maxHealth = ROCKET_TUG_DEFAULT_HEALTH;
    player->crystalsCollected = 0;
    player->targetCrystals = 5;
    player->animFrame = 0;
    player->thrusterAnim = 0;
    player->facingLeft = 0;
    player->active = 1;
    player->keysHeld = 0;
    player->keysPressed = 0;
}

void RocketTug_HandleInput(struct rocket_tug_player *player, u16 keysHeld, u16 keysPressed)
{
    if (player == NULL || !player->active)
        return;

    player->keysHeld = keysHeld;
    player->keysPressed = keysPressed;

    if (keysHeld & ROCKET_TUG_BTN_THRUST) {
        RocketTugPhysics_ApplyThrust(&player->phys, player->phys.thrustPower, player->phys.angle);
    }
}

void RocketTug_ApplyBoost(struct rocket_tug_player *player, s32 boostMagnitude, s32 boostAngle)
{
    if (player == NULL || !player->active)
        return;

    player->phys.velX = Q8_MUL(boostMagnitude, COS_Q8(boostAngle));
    player->phys.velY = Q8_MUL(boostMagnitude, SIN_Q8(boostAngle));
    player->boostTimer = ROCKET_TUG_BOOST_GATE_DURATION;
    player->state = ROCKET_TUG_STATE_BOOST_GATE;
}

void RocketTug_Destroy(struct rocket_tug_player *player)
{
    if (player != NULL) {
        player->active = 0;
        player->state = ROCKET_TUG_STATE_EXIT;
    }
}

void RocketTug_Draw(struct rocket_tug_player *player)
{
    if (player == NULL || !player->active)
        return;
}
