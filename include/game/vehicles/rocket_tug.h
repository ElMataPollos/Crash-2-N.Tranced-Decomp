#ifndef GUARD_GAME_VEHICLES_ROCKET_TUG_H
#define GUARD_GAME_VEHICLES_ROCKET_TUG_H

/*
 * include/game/vehicles/rocket_tug.h
 *
 * Subsistema Espacial de Coco: Traje Espacial y Remolcador Cohete (Rocket Tug)
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Motor Vicarious Visions (GBA)
 *
 * Niveles Espaciales 9 ("Flockful of Seagulls") y 19 ("Spaced Out").
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM (0x0801b840 - 0x0801ce00):
 *   - 0x0801b840: RocketTugHazards_CheckCollision
 *   - 0x0801b934: RocketTug_InitVtable
 *   - 0x0801b970: RocketTug_Create
 *   - 0x0801ba2c: RocketTugPhysics_UpdateZeroG
 *   - 0x0801bc14: RocketTug_Update
 *   - 0x0801bcb4: RocketTug_ResetSpeed
 *   - 0x0801bd18: RocketTug_BoostThroughGate
 *   - 0x0801bdd4: RocketTug_CollectCrystal
 *   - 0x0801bf70: RocketTugFireball_Init
 *   - 0x0801c07c: SpaceHazard_ClearFlag
 *   - 0x0801c088: SpaceAsteroid_InitVtable
 *   - 0x0801c0a8: RocketTugLaser_Update
 *   - 0x0801c3e0: RocketTug_Hurt
 *   - 0x0801c420: RocketTugLaser_Init
 *   - 0x0801c4a0: SpaceHazard_InitBase
 *   - 0x0801c4f8: RocketTugFireball_Update
 *   - 0x0801c7cc: RocketTugAsteroid_Init
 *   - 0x0801c87c: RocketTugPhysics_ResolveAsteroidCollision
 *   - 0x0801c948: SpaceHazard_SetCoords
 *   - 0x0801ca48: RocketTugPhysics_ClampSector
 *   - 0x0801cbcc: RocketTug_CheckGateCollision
 *   - 0x0801cc9c: RocketTug_CheckLaserCollision
 *   - 0x0801cda8: RocketTug_SpawnComplex
 */

#include "core.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* --- Estados Principales del Remolcador Cohete --- */
#define ROCKET_TUG_STATE_IDLE             0  // En espera / amarre de lanzamiento en hangar
#define ROCKET_TUG_STATE_FLY_ZERO_G       1  // Vuelo libre con inercia vectorial en gravedad cero
#define ROCKET_TUG_STATE_BOOST_GATE       2  // Hiper-impulso al atravesar anillo acelerador
#define ROCKET_TUG_STATE_FIREBALL_ALERT   3  // Alerta crítica por proximidad de la bola de fuego de Tropy
#define ROCKET_TUG_STATE_HURT             4  // Impacto recibido: retroceso y desestabilización
#define ROCKET_TUG_STATE_COLLECT_CRYSTAL  5  // Captura y aseguramiento de Cristal de Poder
#define ROCKET_TUG_STATE_EXIT             6  // Salida del sector / portal de teletransporte

/* --- Mapeo de Botones de Control de la GBA --- */
#define ROCKET_TUG_BTN_THRUST             A_BUTTON  // Propulsor principal vectorial (<A>)
#define ROCKET_TUG_BTN_BRAKE              B_BUTTON  // Retro-cohetes / frenado de estabilización (<B>)
#define ROCKET_TUG_BTN_BOOST              R_BUTTON  // Impulso turbo secundario (<R>)

/* --- Tipos de Peligros Espaciales (Hazards) --- */
#define ROCKET_TUG_HAZARD_FIREBALL        1  // Bola de fuego colosal de N. Tropy
#define ROCKET_TUG_HAZARD_ASTEROID        2  // Asteroide / meteorito errante con rotación
#define ROCKET_TUG_HAZARD_LASER           3  // Haz de rayos láser espacial pulsante

/* --- Banderas de Física y Estado del Vehículo --- */
#define ROCKET_TUG_FLAG_THRUSTING         (1 << 0)  // Propulsores activos generando empuje
#define ROCKET_TUG_FLAG_BOOSTING          (1 << 1)  // Bajo efecto de anillo acelerador
#define ROCKET_TUG_FLAG_BRAKING           (1 << 2)  // Retrocohetes activos disipando inercia
#define ROCKET_TUG_FLAG_INVINCIBLE        (1 << 3)  // Invulnerabilidad temporal tras daño
#define ROCKET_TUG_FLAG_ALERT             (1 << 4)  // Alerta de sirena por amenaza inminente
#define ROCKET_TUG_FLAG_HAS_CRYSTAL       (1 << 5)  // Cristal de poder asegurado en el remolque
#define ROCKET_TUG_FLAG_WALL_BOUNCE       (1 << 6)  // En contacto elástico con límite de sector

/* --- Constantes Físicas en Punto Fijo (Q8: 256 = 1.0) --- */
#define ROCKET_TUG_DEFAULT_RADIUS         INT_TO_Q8(10)  // Radio de colisión de Coco (10 píxeles)
#define ROCKET_TUG_DEFAULT_MASS           INT_TO_Q8(1)   // Masa estándar del remolcador
#define ROCKET_TUG_SPACE_DAMPING          Q8(0.985)      // Fricción pasiva en el vacío (252/256)
#define ROCKET_TUG_BRAKE_DAMPING          Q8(0.910)      // Amortiguación activa con retro-cohetes
#define ROCKET_TUG_THRUST_ACCEL           Q8(0.28)       // Aceleración lineal por fotograma de empuje
#define ROCKET_TUG_MAX_SPEED              Q8(3.75)       // Velocidad crucero máxima normal (px/frame)
#define ROCKET_TUG_MAX_BOOST_SPEED        Q8(7.50)       // Velocidad terminal en hiper-impulso
#define ROCKET_TUG_RESTITUTION            Q8(0.65)       // Rebote elástico contra límites/asteroides
#define ROCKET_TUG_ROTATION_SPEED         6              // Pasos angulares por frame (256 = 360°)

/* --- Parámetros de Jugabilidad y Tiempos (Fotogramas a 60 FPS) --- */
#define ROCKET_TUG_BOOST_GATE_DURATION    50             // Duración del impulso de compuerta (~0.8s)
#define ROCKET_TUG_INVINCIBLE_FRAMES      60             // 1 segundo de parpadeo tras impacto
#define ROCKET_TUG_FIREBALL_ALERT_DIST    INT_TO_Q8(110) // Distancia crítica de alerta sonora/visual
#define ROCKET_TUG_DEFAULT_HEALTH         3              // Integridad del traje/escudos espaciales
#define ROCKET_TUG_MAX_HAZARDS            16             // Capacidad máxima de peligros por pantalla

/*
 * Estructura de Cinemática Vectorial y Gravedad Cero del Remolcador
 */
struct rocket_tug_physics {
    s32 posX;             // Coordenada X en punto fijo Q8
    s32 posY;             // Coordenada Y en punto fijo Q8
    s32 velX;             // Vector de velocidad X en Q8
    s32 velY;             // Vector de velocidad Y en Q8
    s32 accelX;           // Aceleración instantánea X en Q8
    s32 accelY;           // Aceleración instantánea Y en Q8
    u8  angle;            // Orientación actual del morro (0 = derecha, 64 = abajo, 128 = izq, 192 = arr)
    u8  targetAngle;      // Ángulo deseado dictado por la cruceta (D-Pad)
    s32 radius;           // Radio esférico de colisión en Q8
    s32 mass;             // Masa del vehículo en Q8
    s32 damping;          // Coeficiente de resistencia espacial actual
    s32 maxSpeed;         // Límite de velocidad máxima permitida
    s32 thrustPower;      // Magnitud del empuje vectorial por frame en Q8
    u16 flags;            // Banderas de cinemática (ROCKET_TUG_FLAG_*)
    s32 minX;             // Límite izquierdo del sector espacial navegable en Q8
    s32 maxX;             // Límite derecho del sector espacial navegable en Q8
    s32 minY;             // Límite superior del sector espacial en Q8
    s32 maxY;             // Límite inferior del sector espacial en Q8
};

/*
 * Estructura de Peligros Espaciales (Bola de Fuego, Asteroides, Rayos Láser)
 */
struct rocket_tug_hazard {
    s32 posX;             // Coordenada X en punto fijo Q8
    s32 posY;             // Coordenada Y en punto fijo Q8
    s32 velX;             // Velocidad X de desplazamiento en Q8
    s32 velY;             // Velocidad Y de desplazamiento en Q8
    s32 radius;           // Radio de colisión en Q8
    s32 mass;             // Masa del objeto astronómico en Q8
    s32 state;            // Estado interno del peligro
    s32 timer;            // Temporizador de ciclo o animación
    s32 animFrame;        // Cuadro de animación del sprite
    s32 damage;           // Unidades de daño causadas al impactar
    u8  type;             // Tipo (ROCKET_TUG_HAZARD_FIREBALL / ASTEROID / LASER)
    u8  active;           // Booleano: peligro activo en la simulación
    u8  rotationAngle;    // Ángulo de giro continuo del sprite (para asteroides)
    s8  rotationSpeed;    // Velocidad angular de rotación
    s32 laserLength;      // Longitud del haz de luz en Q8
    u8  laserHorizontal;  // 1: haz horizontal, 0: vertical
    u8  laserCyclePeriod; // Duración total del ciclo de intermitencia
    u8  laserActivePeriod;// Fotogramas durante los cuales el láser está energizado
    s32 fireballTargetX;  // Coordenada X objetivo de la bola de fuego (cristal o jugador)
    s32 fireballTargetY;  // Coordenada Y objetivo de la bola de fuego
    s32 alertDistance;    // Umbral de distancia para disparar alerta de aproximación
};

/*
 * Estructura de Control del Jugador (Coco Bandicoot en Traje Espacial con Remolcador)
 */
struct rocket_tug_player {
    struct rocket_tug_physics phys;  // Componente de cinemática en gravedad cero
    s32 state;                       // Estado actual (ROCKET_TUG_STATE_*)
    s32 prevState;                   // Estado del fotograma anterior
    s32 stateTimer;                  // Contador de fotogramas en el estado actual
    s32 boostTimer;                  // Fotogramas restantes de hiper-impulso de compuerta
    s32 boostCharge;                 // Carga de turbo manual disponible
    s32 alertTimer;                  // Temporizador de parpadeo de alerta de proximidad
    s32 fireballDist;                // Distancia calculada a la bola de fuego más cercana
    s32 invincibleTimer;            // Fotogramas restantes de invulnerabilidad
    s32 flashTimer;                  // Contador para parpadeo visual del sprite
    s32 health;                      // Integridad de escudos del traje espacial
    s32 maxHealth;                   // Integridad máxima
    s32 crystalsCollected;           // Cristales de poder capturados en el sector
    s32 targetCrystals;              // Cristales totales requeridos para abrir el portal
    u8  animFrame;                    // Cuadro de animación del sprite de Coco
    u8  thrusterAnim;                // Cuadro de animación de llamaradas de propulsión
    u8  facingLeft;                  // Booleano de espejo horizontal del sprite
    u8  active;                      // Booleano de actividad en escena
    u16 keysHeld;                    // Botones sostenidos en este fotograma
    u16 keysPressed;                 // Botones pulsados en este fotograma
};

/* --- Prototipos 1:1 de ROM (0x0801b840 - 0x0801ce00) --- */

/* rocket_tug_hazards.c */
u32  RocketTugHazards_CheckCollision(s32 *param_1);                                           /* 0x0801b840 */
void *RocketTugFireball_Init(u16 param_1, u32 param_2, u32 param_3);                           /* 0x0801bf70 */
void SpaceHazard_ClearFlag(void *param_1);                                                    /* 0x0801c07c */
void *SpaceAsteroid_InitVtable(void *param_1);                                                /* 0x0801c088 */
u32  RocketTugLaser_Update(s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, s32 p9, u8 p10); /* 0x0801c0a8 */
void *RocketTugLaser_Init(u16 param_1, u32 param_2, u32 param_3);                             /* 0x0801c420 */
void *SpaceHazard_InitBase(void *param_1);                                                    /* 0x0801c4a0 */
void *RocketTugFireball_Update(void *param_1);                                                /* 0x0801c4f8 */
void *RocketTugAsteroid_Init(u16 param_1, u32 param_2, u32 param_3);                           /* 0x0801c7cc */
void SpaceHazard_SetCoords(u32 *param_1, u32 param_2, u32 param_3, u32 param_4, u8 param_5); /* 0x0801c948 */

/* rocket_tug_physics.c */
u32  RocketTugPhysics_UpdateZeroG(s32 *param_1);                                              /* 0x0801ba2c */
u32  RocketTugPhysics_ResolveAsteroidCollision(s32 *param_1, s32 *param_2);                   /* 0x0801c87c */
u32  RocketTugPhysics_ClampSector(u32 p1, u32 p2, u32 p3, u32 p4);                            /* 0x0801ca48 */

/* rocket_tug_player.c */
void *RocketTug_InitVtable(void *param_1);                                                    /* 0x0801b934 */
void *RocketTug_Create(u16 param_1, u32 param_2, u32 param_3);                               /* 0x0801b970 */
u32  RocketTug_Update(void *param_1);                                                         /* 0x0801bc14 */
u32  RocketTug_ResetSpeed(void *param_1);                                                     /* 0x0801bcb4 */
u32  RocketTug_BoostThroughGate(void *param_1);                                               /* 0x0801bd18 */
u32  RocketTug_CollectCrystal(s32 *param_1);                                                  /* 0x0801bdd4 */
u32  RocketTug_Hurt(u32 p1, u32 p2, u32 p3, s32 p4);                                         /* 0x0801c3e0 */
u32  RocketTug_CheckGateCollision(u16 p1, u16 p2, u16 p3, u16 p4);                            /* 0x0801cbcc */
u32  RocketTug_CheckLaserCollision(u16 p1, u16 p2, u16 p3, u16 p4);                           /* 0x0801cc9c */
u32  RocketTug_SpawnComplex(u16 p1, u16 p2, u16 p3, u32 p4);                                  /* 0x0801cda8 */

/* --- Prototipos de Alto Nivel y Utilidades --- */
void RocketTug_Init(struct rocket_tug_player *player, s32 initX, s32 initY);
void RocketTug_Draw(struct rocket_tug_player *player);
void RocketTug_HandleInput(struct rocket_tug_player *player, u16 keysHeld, u16 keysPressed);
void RocketTug_Destroy(struct rocket_tug_player *player);
void RocketTug_ApplyBoost(struct rocket_tug_player *player, s32 boostMagnitude, s32 boostAngle);

void RocketTugPhysics_ApplyThrust(struct rocket_tug_physics *phys, s32 thrustMagnitude, u8 angle);
s32  RocketTugPhysics_ApproxDistance(s32 dx, s32 dy);

void RocketTugAsteroid_Update(struct rocket_tug_hazard *asteroid);
void RocketTugLaser_UpdateHazard(struct rocket_tug_hazard *laser);

#endif /* GUARD_GAME_VEHICLES_ROCKET_TUG_H */
