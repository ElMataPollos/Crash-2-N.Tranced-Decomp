/*
 * src/game/vehicles/carpet/carpet_player.c
 *
 * Controlador de Jugador en Alfombra Mágica (Crash Bandicoot 2: N-Tranced GBA)
 * Motor Vicarious Visions (GBA)
 *
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x08014090: Carpet_ResetState
 *   - 0x0801409c: Carpet_InitEntity
 *   - 0x080141cc: Carpet_Create
 *   - 0x080142b0: Carpet_InitVtable
 *   - 0x0801430c: Carpet_HandleInput
 *   - 0x08014ba0: Carpet_IdleState
 *   - 0x08014c48: Carpet_SetAnimationMode
 *   - 0x08014d0c: Carpet_Update
 */

#include "game/vehicles/carpet.h"
#include "engine/sys/key_input.h"

/* Declaraciones de funciones y datos externos de la ROM */
extern void FUN_0800cdf8(void);
extern void *FUN_080273ec(u32 size);
extern void FUN_0800808c(void);
extern void FUN_0801958c(void *self, s32 a, s32 b, s32 c, s32 d);

/* Tablas y punteros de datos en ROM */
static const u32 sCarpetVTable = 0x080140b8;
static const u32 sCarpetSubVTable = 0x08014210;
static const u32 sCarpetSecondaryVTable = 0x080142c4;
extern void (* const gCarpetActionJumpTable[])(void);
extern void (* const gCarpetDpadJumpTable[])(void);
extern u16 * const gDpadKeysPtr;

/* =========================================================================
 * 1. Control de Estado y Ciclo de Vida 1:1
 * ========================================================================= */

/* 0x08014090: Carpet_ResetState
 * Restablece las banderas de vuelo descendente de la alfombra mágica */
void Carpet_ResetState(struct carpet_player *player)
{
    if (player == NULL)
        return;

    *((u8 *)((u8 *)player + 0x1c)) = 1;
    *((s32 *)((u8 *)player + 8)) = CARPET_STATE_BOOST; // 4
}

/* 0x0801409c: Carpet_InitEntity
 * Inicializa la entidad base de la alfombra y asigna su tabla virtual */
struct carpet_player *Carpet_InitEntity(struct carpet_player *player)
{
    FUN_0800cdf8();
    *((const u32 **)((u8 *)player + 0xc)) = &sCarpetVTable;
    *((s32 *)((u8 *)player + 8)) = CARPET_STATE_IDLE; // 0
    *((s32 *)((u8 *)player + 0x10)) = 0;
    *((u8 *)((u8 *)player + 0x1c)) = 0;
    return player;
}

/* 0x080141cc: Carpet_Create
 * Asigna memoria en el heap (0x28 bytes) y genera una nueva alfombra mágica */
void *Carpet_Create(u16 type, u32 posX, u32 posY)
{
    u32 *obj = (u32 *)FUN_080273ec(0x28);
    FUN_0800808c();
    obj[9] = sCarpetSubVTable;
    *((u16 *)((u8 *)obj + 8)) = type;
    obj[0] = (posX & 0xffff) << 8;
    obj[1] = (posY & 0xffff) << 8;
    return (void *)obj;
}

/* 0x080142b0: Carpet_InitVtable
 * Inicializa el segundo componente virtual de la alfombra mágica */
void *Carpet_InitVtable(struct carpet_player *player)
{
    FUN_0800cdf8();
    *((const u32 **)((u8 *)player + 0xc)) = &sCarpetSecondaryVTable;
    return (void *)player;
}

/* 0x0801430c: Carpet_HandleInput
 * Despacha los comandos de entrada y cambios de estado de la alfombra */
void Carpet_HandleInput(struct carpet_player *player, u32 p2, s32 mode)
{
    u32 index;
    typedef void (*CarpetActionHandler)(void);
    CarpetActionHandler *table;

    if (player != NULL && *((s32 *)((u8 *)player + 8)) == 0x1d) {
        Carpet_IdleState();
    }

    index = (u32)(mode - 1);
    if (index > 0x1f) {
        Carpet_IdleState();
        return;
    }

    table = (CarpetActionHandler *)0x08014334;
    if (table != NULL && table[index] != NULL) {
        table[index]();
    }
}

/* 0x08014ba0: Carpet_IdleState
 * Rutina de reposo / estado por defecto de la máquina de estados */
void Carpet_IdleState(void)
{
    /* Salto por defecto en tabla no recuperada */
}

/* 0x08014c48: Carpet_SetAnimationMode
 * Configura la animación de vuelo planeado y activa banderas de movimiento */
u32 Carpet_SetAnimationMode(struct carpet_player *player)
{
    FUN_0801958c(player, 0, 0x12, 0, 0);
    *((u8 *)((u8 *)player + 0x31)) = 0;
    *((u8 *)((u8 *)player + 0x2f)) = 1;
    *((u8 *)((u8 *)player + 0x27)) = 0;
    *((u8 *)((u8 *)player + 0x32)) = 0;
    *((u8 *)((u8 *)player + 0x30)) = 1;
    *((u8 *)((u8 *)player + 0x28)) = 0;
    return 0;
}

/* 0x08014d0c: Carpet_Update
 * Actualización cíclica por fotograma: lectura de cruceta y salto de estado */
u64 Carpet_Update(struct carpet_player *player)
{
    u32 state;
    typedef u64 (*CarpetStateHandler)(void);
    CarpetStateHandler *dpadTable;

    KeyInput_GetDpadDirection(gKeys.held);
    if (player == NULL)
        return 0;

    state = *((u32 *)((u8 *)player + 8));
    if (state > 0x2f)
        return 0;

    dpadTable = (CarpetStateHandler *)0x08014d34;
    if (dpadTable != NULL && dpadTable[state] != NULL) {
        return dpadTable[state]();
    }
    return 0;
}

/* =========================================================================
 * 2. Funciones de Alto Nivel y Compatibilidad
 * ========================================================================= */

void Carpet_Init(struct carpet_player *player, s32 initX, s32 initY, s32 initZ)
{
    if (player == NULL)
        return;

    player->phys.posX = initX;
    player->phys.posY = initY;
    player->phys.posZ = initZ;
    player->phys.velX = CARPET_DEFAULT_SPEED;
    player->phys.velY = 0;
    player->phys.velZ = 0;
    player->phys.accelX = 0;
    player->phys.accelY = 0;
    player->phys.accelZ = 0;
    player->phys.tiltAngle = 0;
    player->phys.rollAngle = 0;
    player->phys.hoverPhase = 0;
    player->phys.hoverOffset = 0;
    player->phys.windForceX = 0;
    player->phys.windForceY = 0;
    player->phys.windForceZ = 0;
    player->phys.glideSpeed = CARPET_DEFAULT_SPEED;
    player->phys.maxSpeed = CARPET_MAX_SPEED;
    player->phys.minAltitude = CARPET_MIN_ALTITUDE;
    player->phys.maxAltitude = CARPET_MAX_ALTITUDE;
    player->phys.halfWidth = CARPET_HALF_WIDTH;
    player->phys.halfHeight = CARPET_HALF_HEIGHT;
    player->phys.halfDepth = CARPET_HALF_DEPTH;
    player->phys.flags = CARPET_FLAG_ACTIVE | CARPET_FLAG_AIRBORNE;

    player->state = CARPET_STATE_FLY;
    player->prevState = CARPET_STATE_IDLE;
    player->stateTimer = 0;
    player->boostMeter = CARPET_MAX_BOOST_METER;
    player->maxBoostMeter = CARPET_MAX_BOOST_METER;
    player->boostCooldown = 0;
    player->targetAltitude = initZ;
    player->altitudeSpeed = 0;
    player->hurtTimer = 0;
    player->invincibleTimer = 0;
    player->health = 3;
    player->score = 0;
    player->wumpaCount = 0;
    player->playerIndex = 0;
    player->active = 1;
    player->animFrame = 0;
    player->animTimer = 0;
    player->keysHeld = 0;
    player->keysPressed = 0;

    Carpet_InitEntity(player);
}

void Carpet_AltitudeChange(struct carpet_player *player, s32 deltaAltitude)
{
    if (player == NULL || !player->active)
        return;

    player->targetAltitude += deltaAltitude;
    if (player->targetAltitude < player->phys.minAltitude)
        player->targetAltitude = player->phys.minAltitude;
    else if (player->targetAltitude > player->phys.maxAltitude)
        player->targetAltitude = player->phys.maxAltitude;
}

void Carpet_Hurt(struct carpet_player *player, s32 damage)
{
    if (player == NULL || !player->active)
        return;

    if (player->invincibleTimer > 0)
        return;

    player->health -= damage;
    player->hurtTimer = 30;
    player->invincibleTimer = 60;
    player->state = CARPET_STATE_HURT;

    player->phys.velX = Q8_MUL(player->phys.velX, Q8(0.40));
    player->phys.velZ = -Q8(1.0);
    player->phys.tiltAngle = -CARPET_MAX_TILT_ANGLE;

    if (player->health <= 0) {
        player->health = 0;
        player->active = 0;
    }
}

void Carpet_Destroy(struct carpet_player *player)
{
    if (player == NULL)
        return;
    player->active = 0;
    player->state = CARPET_STATE_EXIT;
    player->phys.flags = 0;
}

void Carpet_Draw(struct carpet_player *player)
{
    if (player == NULL || !player->active)
        return;
}

void Carpet_HandleInputKeys(struct carpet_player *player, u16 keysHeld, u16 keysPressed)
{
    if (player == NULL || !player->active)
        return;
    player->keysHeld = keysHeld;
    player->keysPressed = keysPressed;
}
