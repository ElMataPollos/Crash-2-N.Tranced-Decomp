#ifndef GUARD_ENGINE_LINK_H
#define GUARD_ENGINE_LINK_H

#include "core.h"
#include "gba/types.h"
#include "gba/io_reg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Estructuras de Comunicación SIO y Serial Link
 * ========================================================================= */

/* Nodo de entidad/paquete en lista doblemente enlazada para multijugador */
struct SioNode {
    void *animData;             /* 0x00: Puntero a datos de animación/tabla */
    void *vtable;               /* 0x04: Tabla de métodos virtuales */
    s32 animTimer;              /* 0x08: Temporizador de animación */
    s16 animDuration;           /* 0x0c: Duración / paso del fotograma */
    u8 animDone;                /* 0x0e: Flag de ciclo completado */
    u8 pad_0f;                  /* 0x0f */
    s32 animIndex;              /* 0x10: Índice de animación activa */
    s32 spriteHandle;           /* 0x14: Handle de renderizado */
    u32 flags;                  /* 0x18: Flags y máscara de prioridad */
    s32 posX;                   /* 0x1c: Coordenada X fija (8.8) */
    s32 posY;                   /* 0x20: Coordenada Y fija (8.8) */
    s32 posZ;                   /* 0x24: Coordenada Z fija (8.8) */
    s32 state;                  /* 0x28: Estado del nodo */
    u8 active;                  /* 0x2c: Flag de nodo activo */
    u8 unk_2d;                  /* 0x2d */
    u8 pad_2e[2];               /* 0x2e..0x2f */
    void *targetRef;            /* 0x30: Referencia a entidad o jugador */
    s32 distanceZ;              /* 0x34: Distancia relativa en Z */
    s16 velX;                   /* 0x38: Velocidad X */
    s16 velY;                   /* 0x3a: Velocidad Y */
    s16 velZ;                   /* 0x3c: Velocidad Z */
    u8 pad_3e[2];               /* 0x3e..0x3f */
    void *extraData;            /* 0x40: Datos auxiliares */
    s32 lifeTimer;              /* 0x44: Temporizador de vida del nodo */
    struct SioNode *prev;       /* 0x48: Nodo anterior en la lista circular */
    struct SioNode *next;       /* 0x4c: Nodo siguiente en la lista circular */
    const void *vtableExt;      /* 0x50: Vtable extendida de callbacks */
    s32 param_54;               /* 0x54 */
    s32 param_58;               /* 0x58 */
    u8 flag_5c;                 /* 0x5c */
    u8 pad_5d[3];               /* 0x5d..0x5f */
    s32 param_60;               /* 0x60 */
    s32 param_64;               /* 0x64 */
    s32 param_68;               /* 0x68 */
    s32 param_6c;               /* 0x6c */
};

/* Vector 3D de 12 bytes para interpolación */
struct SioVector3D {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
    void *extra;
};

/* Contexto de sesión de enlace multijugador */
struct LinkSessionContext {
    u32 unk_00;
    void (*callback24)(void *ctx);
    u32 unk_28;
    void (*callback2C)(void *ctx);
    void (*callback30)(void);
    u32 unk_34;
    void (*callback38)(void);
    void (*callback3C)(void);
    void (*callback40)(void);
    void (*callback44)(void);
    u32 unk_48;
    void (*callback4C)(void);
    void *handler50;
};

/* =========================================================================
 * Prototipos de Funciones del Módulo de Enlace (src/engine/sys/link.c)
 * ========================================================================= */

s32 Link_GetPhase(void);
s32 Link_GetDurationTicks(void);
void Link_SetDurationTicks(s32 ticks);
s32 Link_GetStateValue(void);
void Link_ResetNitroBuffers(void);
void Link_TriggerAllNitros(void);
void Link_CallContextHandler4C(void);
void Link_ResetFlashStorage(void);
s64 Link_DispatchContextEvent40(void *param);
u64 Link_CheckNitroAabbOverlap(void *aabb);
void Link_AddTimeFreeze(s32 freezeTicks);
void Link_AddGaugeValue(s32 value);
void Link_DispatchContextEvent38(void);
void Link_DispatchCallback30(void);
void Link_DispatchCallback44(void);
void Link_DispatchCallback40(void);
void Link_DispatchCallback3C(void);
void Link_DispatchCallback2C(void *param);
void Link_DispatchCallback24(void *param);
void Link_InitSessionGraphics(void);
void Link_SetActiveFlag(void);
void Link_IncrementCounter(void);
u64 Link_CheckPlayerStatus(void);
void Link_UpdatePlayerPositions(void);
void Link_SyncAffineMatrix(void);
void Link_StepVelocityDamping(s32 step, s32 maxVel);
void Link_StateInit(void);
void Link_StateWaitConnect(void);
void Link_StateSyncPlayers(void);
void Link_StateReady(void);
void Link_StateRunning(void);
void Link_StateFinish(void);
void Link_StateExit(void);
void Link_UpdateStateMachine(void);
s32 Link_GetTimeDelta(void);
void Link_ResetTimer(void);
void Link_CheckPhaseTransition(void);

/* =========================================================================
 * Prototipos de Funciones del Módulo SIO (src/engine/sys/sio.c)
 * ========================================================================= */

void Sio_SetParam0(s32 param);
void Sio_SetParam1(s32 param);
s32 Sio_GetParam0(void);
s32 Sio_GetParam1(void);
void Sio_SetParam2(s32 param);
s32 Sio_GetParam2(void);
s32 Sio_GetDeltaX(void);
s32 Sio_GetDeltaY(void);
s32 Sio_GetDeltaZ(void);
struct SioNode *Sio_NodeInsert(struct SioNode *node, void *target, s32 x, s32 y, s32 z);
void Sio_NodeUpdate(struct SioNode *node);
void Sio_NodeInterpolate(struct SioNode *node);
struct SioNode *Sio_NodeInit(struct SioNode *node, void *target, s32 x, s32 y, s32 z, void *extra);
void Sio_MemFree(void *ptr);
void *Sio_MemAlloc(u32 size);
void Sio_NodeSetState(struct SioNode *node, s32 state, s32 animIdx);
void Sio_IntegrateVector(struct SioVector3D *outVec, struct SioNode *node);
void Sio_NodeUnlink(struct SioNode *node, u32 freeFlag);
void Sio_NodeStepAnim(struct SioNode *node);
void Sio_RenderParticleSprite(struct SioNode *node, s32 screenX, s32 screenY, s32 scale);
void Sio_NodeSetAnimIndex(struct SioNode *node, s32 animIndex);
void Sio_NodeResetAnim(struct SioNode *node, s32 animIndex);
struct SioNode *Sio_NodeConstruct(struct SioNode *node, void *animData, void *vtable, s32 handle);
struct SioNode *Sio_NodeCreateSecondary(struct SioNode *node, void *target, s32 x, s32 y, s32 z);
void Sio_ResetTxQueue(void);
void Sio_ResetRxQueue(void);
void Sio_ProcessPacket(struct SioNode *node);
void Sio_BresenhamTrace(s32 x1, s32 y1, s32 x2, s32 y2);
void Sio_DrawClampedLine(s32 x1, s32 y1, s32 x2, s32 y2);
void Sio_DmaTransferSync(void);
void Sio_DestroyBuffer(void *buffer, u32 freeFlag);
void Sio_ResetChannel(void);
s64 Sio_HandleModeChange(struct SioNode *node);
void Sio_ResetGameMode(struct SioNode *node);

#ifdef __cplusplus
}
#endif

#endif /* GUARD_ENGINE_LINK_H */
