#ifndef GUARD_GAME_CRATES_CRATE_EXT_H
#define GUARD_GAME_CRATES_CRATE_EXT_H

/*
 * Cajas de Time Trial e Interruptores Nitro (0x08032000 - 0x08038000)
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 *
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 */

#include "core.h"
#include "game/crates/crate.h"

/* Estructura para entidades de Time Trial Crates (congelación de tiempo y trayectoria) */
struct CrateTimeTrialEntity {
    u8 pad_00[0x1c];
    s32 x;                   /* 0x1c: Coordenada X fija (Q8 / Q12) */
    s32 y;                   /* 0x20: Coordenada Y fija (Q8 / Q12) */
    s32 z;                   /* 0x24: Coordenada Z fija (Q8 / Q12) */
    u32 state;               /* 0x28: Estado / fase de animación */
    u8 isDistant;            /* 0x2c: Indicador de distancia de perspectiva */
    u8 pad_2d[3];
    void *spriteData;        /* 0x30: Puntero a datos de sprite / frame */
    s32 scale;               /* 0x34: Escala / profundidad Z */
    u8 pad_38[0x0c];
    s32 angle;               /* 0x44: Ángulo orbital / rotación */
    u8 pad_48[0x08];
    const void *vtable;      /* 0x50: Puntero a tabla de funciones virtuales */
    s32 freezeTimer;         /* 0x54: Temporizador de congelación */
    s32 targetX;             /* 0x58: Coordenada objetivo X */
    s32 targetY;             /* 0x5c: Coordenada objetivo Y */
    s32 velX;                /* 0x60: Velocidad X proyectada */
    s32 velY;                /* 0x64: Velocidad Y proyectada */
    s32 shadowIndex;         /* 0x68: Índice de sombra en buffer */
    s32 shadowY;             /* 0x6c: Altura Y de la sombra */
    s32 active;              /* 0x70: Indicador de visibilidad / actividad */
    u8 pad_74[0x08];
    u8 isCollected;          /* 0x7c: Indicador de recolección */
};

/* Estructura para entidades de Nitro Crates y Detonadores */
struct CrateNitroEntity {
    u8 pad_00[0x0e];
    u8 hitFlag;              /* 0x0e: Bandera de impacto */
    u8 pad_0f;
    s32 subState;            /* 0x10: Subestado del nitro / temporizador */
    u8 pad_14[0x08];
    s32 x;                   /* 0x1c: Coordenada X */
    s32 y;                   /* 0x20: Coordenada Y */
    s32 z;                   /* 0x24: Coordenada Z */
    u32 animState;           /* 0x28: Estado de animación */
    u8 pad_2c[4];
    void *itemConfig;        /* 0x30: Configuración del tipo de caja */
    s32 depthZ;              /* 0x34: Profundidad Z */
    u8 pad_38[0x18];
    const void *vtable;      /* 0x50: Puntero a vtable */
    s32 despawnTimer;        /* 0x54: Temporizador de desaparición */
    u32 kind;                /* 0x58: Tipo de caja nitro / switch */
    s32 burstCount;          /* 0x5c: Contador de ráfagas / disparos */
    s32 offsetX;             /* 0x60: Desplazamiento X */
    s32 offsetY;             /* 0x64: Desplazamiento Y */
    s32 fallSpeed;           /* 0x68: Velocidad de caída */
    u8 pad_6c[4];
    s32 stateFlags;          /* 0x70: Banderas de estado */
    u8 pad_74[0x08];
    u8 playerTouched;        /* 0x7c: Bandera de toque con el jugador */
};

/* =========================================================================
 * Prototipos de Time Trial Crates (src/game/crates/crate_time_trial_ext.c)
 * ========================================================================= */
s32 CrateTimeTrial_ProjectCoords(struct CrateTimeTrialEntity *self);
void CrateTimeTrial_SetActive(struct CrateTimeTrialEntity *self, bool32 active);
struct CrateTimeTrialEntity *CrateTimeTrial_Init(struct CrateTimeTrialEntity *self);
void CrateTimeTrial_UpdateHoming(struct CrateTimeTrialEntity *self);
void CrateTimeTrial_UpdateOrbit(struct CrateTimeTrialEntity *self);
void CrateTimeTrial_DecFreezeTimer(struct CrateTimeTrialEntity *self, s32 delta);
void CrateTimeTrial_SpawnTripleFreeze(struct CrateTimeTrialEntity *self);
void CrateTimeTrial_CalcVelocity(struct CrateTimeTrialEntity *self);
struct CrateTimeTrialEntity *CrateTimeTrial_SpawnPickupEntity(struct CrateTimeTrialEntity *self, ...);
void CrateTimeTrial_SpawnFreezeEffect(s32 x, s32 y, s32 count);
void *CrateTimeTrial_AllocPoolA(void);
void *CrateTimeTrial_AllocPoolB(void);
s32 CrateTimeTrial_ConvertMapEntity(const u8 *data, s32 flag, s32 z);
void *CrateTimeTrial_ResetContext(void *context, void *param, s32 z);
void CrateTimeTrial_AllocDisplayBuffer(void *context);
void CrateTimeTrial_ProcessFreezeCountdown(struct CrateTimeTrialEntity *self);
void CrateTimeTrial_AddTimeFreeze(void *context, s32 ticks);
void CrateTimeTrial_AddGaugeValue(struct CrateTimeTrialEntity *self, s32 val);

/* =========================================================================
 * Prototipos de Nitro Switches y Cajas Nitro (src/game/crates/crate_nitro.c)
 * ========================================================================= */
void NitroSwitch_ResetTimer(void);
s32 NitroSwitch_GetRemainingTime(void);
void *CrateNitro_SpawnKind(struct CrateNitroEntity *self, const u8 *kind);
void CrateNitro_DispatchState(struct CrateNitroEntity *self);
void CrateNitro_CheckBoundsDespawn(struct CrateNitroEntity *self);
void CrateNitro_DispatchBounce(struct CrateNitroEntity *self);
void CrateNitro_CheckProximityTrigger(struct CrateNitroEntity *self);
struct CrateNitroEntity *CrateNitro_InitDetonator(struct CrateNitroEntity *self, ...);
void CrateNitro_Detonate(struct CrateNitroEntity *self);
void CrateNitro_StepAnimation(struct CrateNitroEntity *self);
void CrateNitro_UpdateMovingHazard(struct CrateNitroEntity *self);
void NitroSwitch_HandleCollision(struct CrateNitroEntity *self);
void NitroSwitch_DispatchActivation(struct CrateNitroEntity *self);
s64 CrateNitro_CheckCollision(u32 type, s32 param);
void CrateNitro_SpawnMapEntity(u32 type, s32 x, s32 y, s32 z, ...);
void CrateNitro_SpawnExplosionEffect(s32 x, s32 y, s32 z, s32 vx, s32 vy);
s32 CrateNitro_ExplodeDamagePlayer(struct CrateNitroEntity *self);
s32 CrateNitro_CheckAabbOverlap(void *unused, struct CrateNitroEntity *self);
s32 CrateNitro_CheckPlayerAbove(struct CrateNitroEntity *self);
void CrateNitro_HandlePlayerTouch(struct CrateNitroEntity *self);
void *NitroSwitch_InitManager(void *self, void *param, u32 flags);
void NitroSwitch_ResetBuffers(void *self);
void NitroSwitch_TriggerAllNitros(struct CrateNitroEntity *self);
s32 CrateNitro_CheckPlayerContact(void *target, struct CrateNitroEntity *self);
void NitroSwitch_Deactivate(void *self);

#endif /* GUARD_GAME_CRATES_CRATE_EXT_H */
