#ifndef GUARD_GAME_VEHICLES_CARPET_H
#define GUARD_GAME_VEHICLES_CARPET_H

/*
 * include/game/vehicles/carpet.h
 *
 * Subsistema de Vehículo Magic Carpet / Alfombra Voladora
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Motor Vicarious Visions (GBA)
 *
 * Funciones verificadas de baserom.gba (0x08014090 - 0x08014d0c):
 *   - 0x08014090: Carpet_ResetState
 *   - 0x0801409c: Carpet_Init
 *   - 0x080140c4: CarpetPhysics_ResolveObstacle
 *   - 0x080141cc: Carpet_Create
 *   - 0x080142b0: Carpet_InitVtable
 *   - 0x0801430c: Carpet_HandleInput
 *   - 0x08014ba0: Carpet_IdleState
 *   - 0x08014c48: Carpet_SetAnimationMode
 *   - 0x08014d0c: Carpet_Update
 */

#include "core.h"
#include "globals.h"
#include "engine/util/math_util.h"

/* Estados de la alfombra voladora */
#define CARPET_STATE_IDLE       0   /* En reposo / flotación suspendida inicial */
#define CARPET_STATE_FLY        1   /* Vuelo de crucero estándar / planeo libre */
#define CARPET_STATE_ASCEND     2   /* Ascenso en altitud con inclinación positiva */
#define CARPET_STATE_DESCEND    3   /* Descenso / picado en altitud con inclinación negativa */
#define CARPET_STATE_BOOST      4   /* Turbo aceleración mágica de alta velocidad */
#define CARPET_STATE_HURT       5   /* Impacto por obstáculo o enemigo / tambaleo */
#define CARPET_STATE_EXIT       6   /* Aterrizaje o salida del nivel / desmonte */

/* Mapeo de botones de control */
#define CARPET_BTN_BOOST        A_BUTTON    /* Turbo / impulso mágico */
#define CARPET_BTN_ASCEND       DPAD_UP     /* Elevar altitud de vuelo */
#define CARPET_BTN_DESCEND      DPAD_DOWN   /* Bajar altitud de vuelo */
#define CARPET_BTN_ACCEL        DPAD_RIGHT  /* Acelerar horizontalmente */
#define CARPET_BTN_BRAKE        B_BUTTON    /* Frenado aerodinámico */
#define CARPET_BTN_REVERSE      DPAD_LEFT   /* Reducir marcha / retroceso */

/* Banderas de física y estado */
#define CARPET_FLAG_ACTIVE        (1 << 0)  /* Alfombra activa en simulación */
#define CARPET_FLAG_AIRBORNE      (1 << 1)  /* En sustentación aérea libre */
#define CARPET_FLAG_BOOSTING      (1 << 2)  /* Propulsión turbo activa */
#define CARPET_FLAG_TURBULENCE    (1 << 3)  /* Afectada por ráfagas o corrientes */
#define CARPET_FLAG_COLLIDING     (1 << 4)  /* Contacto físico con obstáculo */
#define CARPET_FLAG_INVINCIBLE    (1 << 5)  /* Parpadeo de invulnerabilidad post-daño */
#define CARPET_FLAG_DECELERATING  (1 << 6)  /* En fase de frenado activo */

/* Constantes Físicas en Punto Fijo Q8 (256 = 1.0) */
#define CARPET_DEFAULT_SPEED        Q8(2.0)     /* Velocidad de crucero horizontal normal (2.0 px/f) */
#define CARPET_MAX_SPEED            Q8(3.5)     /* Velocidad máxima en vuelo normal (3.5 px/f) */
#define CARPET_BOOST_SPEED          Q8(5.5)     /* Velocidad máxima bajo turbo boost (5.5 px/f) */
#define CARPET_MIN_SPEED            Q8(0.75)    /* Velocidad mínima antes de pérdida de sustentación */
#define CARPET_ACCEL                Q8(0.20)    /* Aceleración horizontal por fotograma */
#define CARPET_DECEL                Q8(0.12)    /* Desaceleración pasiva por resistencia del aire */
#define CARPET_BRAKE_DECEL          Q8(0.35)    /* Desaceleración pronunciada por frenado */
#define CARPET_ASCEND_SPEED         Q8(1.50)    /* Tasa de ascenso vertical (1.5 px/f) */
#define CARPET_DESCEND_SPEED        Q8(1.50)    /* Tasa de descenso vertical (1.5 px/f) */
#define CARPET_HOVER_AMPLITUDE      Q8(2.00)    /* Amplitud de oscilación sinusoidal al flotar */
#define CARPET_HOVER_FREQ           4           /* Frecuencia angular de flotación */
#define CARPET_MAX_TILT_ANGLE       24          /* Ángulo máximo de inclinación (pitch) */
#define CARPET_MAX_ROLL_ANGLE       20          /* Ángulo máximo de alabeo lateral (roll) */
#define CARPET_MIN_ALTITUDE         INT_TO_Q8(16)   /* Límite inferior de altitud (16 px) */
#define CARPET_MAX_ALTITUDE         INT_TO_Q8(136)  /* Límite superior de altitud (136 px) */
#define CARPET_MAX_BOOST_METER      INT_TO_Q8(100)  /* Capacidad total del indicador de turbo (100) */
#define CARPET_BOOST_DRAIN          INT_TO_Q8(2)    /* Consumo de turbo por fotograma */
#define CARPET_BOOST_RECHARGE       Q8(0.40)        /* Recarga pasiva por fotograma */
#define CARPET_DRAG                 Q8(0.04)        /* Resistencia aerodinámica de planeo */

/* Dimensiones del volumen de colisión (Hitbox 3D) */
#define CARPET_HALF_WIDTH           INT_TO_Q8(14)   /* Semiancho en X (14 px) */
#define CARPET_HALF_HEIGHT          INT_TO_Q8(6)    /* Semialto en Y (6 px) */
#define CARPET_HALF_DEPTH           INT_TO_Q8(10)   /* Semiprofundidad en Z (10 px) */

/* Estructura de Simulación de Física y Planeo de la Alfombra Mágica */
struct carpet_physics {
    s32 posX;              /* Coordenada X en punto fijo Q8 (avance en el escenario) */
    s32 posY;              /* Coordenada Y en punto fijo Q8 (posición vertical 2D) */
    s32 posZ;              /* Altitud de sustentación Z en punto fijo Q8 */
    s32 velX;              /* Velocidad horizontal X en Q8 */
    s32 velY;              /* Velocidad vertical Y en Q8 */
    s32 velZ;              /* Tasa de cambio de altitud vertical Z en Q8 */
    s32 accelX;            /* Aceleración horizontal X en Q8 */
    s32 accelY;            /* Aceleración vertical Y en Q8 */
    s32 accelZ;            /* Aceleración de altitud Z en Q8 */
    s32 tiltAngle;         /* Inclinación pitch de la alfombra (-128 a 127) */
    s32 rollAngle;         /* Alabeo lateral roll de la alfombra (-128 a 127) */
    s32 hoverPhase;        /* Fase angular para la onda de flotación (0 - 255) */
    s32 hoverOffset;       /* Desplazamiento sinusoidal instantáneo en Q8 */
    s32 windForceX;        /* Fuerza eólica incidente en X en Q8 */
    s32 windForceY;        /* Fuerza eólica incidente en Y en Q8 */
    s32 windForceZ;        /* Fuerza eólica incidente en Z en Q8 */
    s32 glideSpeed;        /* Velocidad crucero objetivo en Q8 */
    s32 maxSpeed;          /* Límite dinámico de velocidad máxima en Q8 */
    s32 minAltitude;       /* Cota inferior de vuelo permitida en Q8 */
    s32 maxAltitude;       /* Cota superior de vuelo permitida en Q8 */
    s32 halfWidth;         /* Semiancho de colisión en Q8 */
    s32 halfHeight;        /* Semialto de colisión en Q8 */
    s32 halfDepth;         /* Semiprofundidad de altitud en Q8 */
    u16 flags;             /* Banderas de estado físico (CARPET_FLAG_*) */
};

/* Estructura del Jugador en la Alfombra Mágica */
struct carpet_player {
    struct carpet_physics phys;     /* Componente físico y dinámico */
    s32 state;                      /* Estado actual (CARPET_STATE_*) */
    s32 prevState;                  /* Estado previo */
    s32 stateTimer;                 /* Contador de fotogramas en el estado actual */
    s32 boostMeter;                 /* Reserva de turbo mágico en Q8 */
    s32 maxBoostMeter;              /* Capacidad máxima de turbo mágico */
    s32 boostCooldown;              /* Temporizador de enfriamiento tras agotamiento */
    s32 targetAltitude;             /* Altitud objetivo de sustentación en Q8 */
    s32 altitudeSpeed;              /* Velocidad de transición de altitud */
    s32 hurtTimer;                  /* Contador de aturdimiento tras impacto */
    s32 invincibleTimer;            /* Fotogramas restantes de invulnerabilidad */
    s32 health;                     /* Puntos de salud / máscaras Aku Aku */
    s32 score;                      /* Puntuación acumulada en el nivel */
    s32 wumpaCount;                 /* Frutas Wumpa recolectadas */
    u8 playerIndex;                 /* Índice del jugador (0 para Crash) */
    u8 active;                      /* Booleano de entidad activa */
    u8 animFrame;                   /* Fotograma de animación de Crash y la alfombra */
    u8 animTimer;                   /* Temporizador de ciclos de animación */
    u16 keysHeld;                   /* Máscara de botones presionados en el fotograma */
    u16 keysPressed;                /* Máscara de botones recién pulsados este fotograma */
    void *vtable;                   /* Puntero a tabla virtual (DAT_080140b8) */
    u8 unlocked;                    /* Bandera de desbloqueo / descenso (+0x1c) */
};

/* --- Prototipos de ROM 1:1 (0x08014090 - 0x08014d0c) --- */
void Carpet_ResetState(struct carpet_player *player);                     /* 0x08014090 */
struct carpet_player *Carpet_InitEntity(struct carpet_player *player);    /* 0x0801409c */
u64  CarpetPhysics_ResolveObstacle(s32 *param_1);                         /* 0x080140c4 */
void *Carpet_Create(u16 param_1, u32 param_2, u32 param_3);               /* 0x080141cc */
void *Carpet_InitVtable(struct carpet_player *player);                    /* 0x080142b0 */
void Carpet_HandleInput(struct carpet_player *player, u32 p2, s32 mode);  /* 0x0801430c */
void Carpet_IdleState(void);                                              /* 0x08014ba0 */
u32  Carpet_SetAnimationMode(struct carpet_player *player);               /* 0x08014c48 */
u64  Carpet_Update(struct carpet_player *player);                         /* 0x08014d0c */

/* --- Prototipos de Alto Nivel y Utilidades --- */
void Carpet_Init(struct carpet_player *player, s32 initX, s32 initY, s32 initZ);
void Carpet_Draw(struct carpet_player *player);
void Carpet_HandleInputKeys(struct carpet_player *player, u16 keysHeld, u16 keysPressed);
void Carpet_AltitudeChange(struct carpet_player *player, s32 deltaAltitude);
void Carpet_Hurt(struct carpet_player *player, s32 damage);
void Carpet_Destroy(struct carpet_player *player);

void CarpetPhysics_UpdateGlide(struct carpet_physics *phys);
void CarpetPhysics_ApplyWindCurrent(struct carpet_physics *phys, s32 windX, s32 windY, s32 windZ);
s32  CarpetPhysics_ResolveObstacleBox(struct carpet_physics *phys, s32 obsMinX, s32 obsMaxX, s32 obsMinY, s32 obsMaxY, s32 obsMinZ, s32 obsMaxZ);

#endif /* GUARD_GAME_VEHICLES_CARPET_H */
