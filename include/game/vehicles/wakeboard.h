#ifndef GUARD_GAME_VEHICLES_WAKEBOARD_H
#define GUARD_GAME_VEHICLES_WAKEBOARD_H

/*
 * Sistema y Vehículo de Wakeboard (Niveles Acuáticos del Río Nilo)
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 *
 * Módulo de vehículo acuático con remolque por lancha motora, hidrodinámica Q8,
 * maniobras de corte de estela (cut-turn), saltos en rampas flotantes,
 * trucos aéreos y peligros fluviales del Nilo (tiburones, minas y boyas).
 */

#include "core.h"
#include "engine/util/math_util.h"

/* --- Estados Principales del Wakeboard --- */
#define WAKEBOARD_STATE_IDLE        0  // En espera / salida tras la lancha remolcadora
#define WAKEBOARD_STATE_SURF        1  // Navegación / deslizamiento estándar sobre la superficie
#define WAKEBOARD_STATE_CUT_TURN    2  // Giro cortante cruzando la estela (carving con aceleración lateral)
#define WAKEBOARD_STATE_RAMP_JUMP   3  // Despegue y trayectoria balística desde rampa fluvial
#define WAKEBOARD_STATE_AIR_TRICK   4  // Ejecución de acrobacia aérea mientras está en vuelo
#define WAKEBOARD_STATE_WIPE_OUT    5  // Caída / choque violento en el agua (pérdida de control)
#define WAKEBOARD_STATE_FINISH      6  // Llegada a la meta fluvial / embarcadero egipcio

/* --- Tipos de Acrobacias Aéreas (Air Tricks) --- */
#define WAKEBOARD_TRICK_NONE        0  // Sin truco
#define WAKEBOARD_TRICK_SPIN_360    1  // Giro horizontal completo de 360 grados
#define WAKEBOARD_TRICK_BACKFLIP    2  // Vuelta vertical hacia atrás
#define WAKEBOARD_TRICK_TAIL_GRAB   3  // Agarre de popa de la tabla
#define WAKEBOARD_TRICK_SUPER_SPIN  4  // Giro doble de 720 grados

/* --- Tipos de Peligros Acuáticos (Hazards) --- */
#define WAKEBOARD_HAZARD_SHARK      1  // Tiburón vicioso del Nilo (depredador patrulla y embiste)
#define WAKEBOARD_HAZARD_MINE       2  // Mina acuática explosiva de superficie
#define WAKEBOARD_HAZARD_BUOY       3  // Boya fluvial de demarcación / obstáculo flotante

/* --- Estados del Tiburón Vicioso --- */
#define WAKEBOARD_SHARK_STATE_PATROL 0 // Patrulla transversal entre márgenes
#define WAKEBOARD_SHARK_STATE_CHASE  1 // Detección del surfista y persecución a alta velocidad
#define WAKEBOARD_SHARK_STATE_BITE   2 // Salto y dentellada sobre la superficie

/* --- Banderas de Física y Estado Fluvial --- */
#define WAKEBOARD_FLAG_IN_WATER     (1 << 0) // Contacto hidrodinámico con el agua
#define WAKEBOARD_FLAG_IN_AIR       (1 << 1) // En el aire tras rampa o salto
#define WAKEBOARD_FLAG_CARVING      (1 << 2) // Maniobra de corte de estela activa
#define WAKEBOARD_FLAG_RAMP_BOOST   (1 << 3) // Impulso vertical extra otorgado por rampa
#define WAKEBOARD_FLAG_ON_WAKE      (1 << 4) // Cabalgando directamente sobre la estela de la lancha

/* --- Constantes Físicas en Punto Fijo (Q8: 256 = 1.0) --- */
#define WAKEBOARD_DEFAULT_RADIUS        INT_TO_Q8(10)  // Radio de colisión (10 píxeles)
#define WAKEBOARD_BASE_FORWARD_SPEED    Q8(4.0)        // Velocidad nominal de remolque hacia adelante
#define WAKEBOARD_MAX_FORWARD_SPEED     Q8(6.5)        // Velocidad máxima con aceleración de estela
#define WAKEBOARD_MIN_FORWARD_SPEED     Q8(1.5)        // Velocidad mínima permitida antes de hundirse
#define WAKEBOARD_MAX_LATERAL_SPEED     Q8(3.75)       // Velocidad máxima de desplazamiento lateral
#define WAKEBOARD_CUT_TURN_ACCEL        Q8(0.45)       // Aceleración transversal en maniobra cut-turn
#define WAKEBOARD_NORMAL_STEER_ACCEL    Q8(0.20)       // Aceleración de viraje suave
#define WAKEBOARD_WATER_DRAG_NORMAL     Q8(0.04)       // Coeficiente de resistencia hidrodinámica normal
#define WAKEBOARD_WATER_DRAG_CARVE      Q8(0.08)       // Resistencia aumentada durante el corte de agua
#define WAKEBOARD_GRAVITY               Q8(0.35)       // Aceleración de gravedad en el aire
#define WAKEBOARD_DEFAULT_RAMP_VEL_Z    Q8(5.5)        // Impulso vertical estándar al saltar en rampa
#define WAKEBOARD_DEFAULT_RAMP_BOOST_Y  Q8(2.0)        // Impulso longitudinal al salir despedido
#define WAKEBOARD_MAX_HAZARDS           16             // Capacidad del pool de obstáculos en el nivel

/* Mapeo de Controles */
#define WAKEBOARD_BTN_TRICK_A           A_BUTTON       // Botón de salto / truco rotacional
#define WAKEBOARD_BTN_CARVE_B           B_BUTTON       // Botón de corte profundo / carving
#define WAKEBOARD_BTN_TRICK_L           L_BUTTON       // Acrobacia aérea grab izquierdo
#define WAKEBOARD_BTN_TRICK_R           R_BUTTON       // Acrobacia aérea grab derecho

/* Estructura de Física e Hidrodinámica del Wakeboard */
struct wakeboard_physics {
    s32 posX;             // Posición transversal X en punto fijo Q8
    s32 posY;             // Progresión longitudinal Y (curso río Nilo) en Q8
    s32 posZ;             // Altura sobre el agua Z (Z = 0 en superficie) en Q8
    s32 velX;             // Velocidad transversal X en Q8
    s32 velY;             // Velocidad longitudinal Y en Q8
    s32 velZ;             // Velocidad vertical Z en Q8
    s32 waterCurrentX;    // Corriente lateral del río Nilo en Q8
    s32 waterCurrentY;    // Flujo descendente del río Nilo en Q8
    s32 waterDragX;       // Arrastre hidrodinámico en eje X
    s32 waterDragY;       // Arrastre hidrodinámico en eje Y
    s32 waterDragZ;       // Resistencia aerodinámica en eje Z
    s32 wakeAngle;        // Ángulo de inclinación / canteo de la tabla (-128 a 127)
    s32 hydroLift;        // Fuerza ascensional generada por la velocidad del agua
    s32 sprayIntensity;   // Intensidad visual del chorro / estela de espuma en Q8
    s32 radius;           // Radio de colisión en Q8
    s32 riverMinX;        // Límite de la orilla izquierda del río Nilo en Q8
    s32 riverMaxX;        // Límite de la orilla derecha del río Nilo en Q8
    u16 flags;            // Banderas de estado hidrodinámico (WAKEBOARD_FLAG_*)
};

/* Estructura del Jugador en Wakeboard */
struct wakeboard_player {
    struct wakeboard_physics phys; // Subsistema físico del wakeboard
    s32 state;                     // Estado actual del jugador (WAKEBOARD_STATE_*)
    s32 prevState;                 // Estado del fotograma anterior
    s32 stateTimer;                // Contador de fotogramas en el estado actual
    s32 cutTurnDir;                // Dirección de corte: -1 (izq), 0 (recto), +1 (der)
    s32 cutTurnPower;              // Potencia acumulada de la maniobra de carving en Q8
    s32 trickType;                 // Acrobacia activa en el aire (WAKEBOARD_TRICK_*)
    s32 trickTimer;                // Duración de la acrobacia en curso
    s32 trickRotations;            // Grados de rotación acumulados en el truco
    s32 trickScore;                // Puntos acumulados por acrobacias completadas
    s32 wipeoutTimer;              // Temporizador de recuperación tras caída / accidente
    s32 invincibleTimer;           // Temporizador de parpadeo de invulnerabilidad
    s32 health;                    // Puntos de vida / nivel de máscara Aku Aku
    s32 score;                     // Puntuación total del nivel
    s32 wumpaCount;                // Frutas Wumpa recogidas sobre el agua
    s32 boatDistY;                 // Distancia a la lancha remolcadora en Q8
    u16 keysHeld;                  // Botones presionados de forma continua
    u16 keysPressed;               // Botones recién pulsados en el fotograma actual
    u8 animFrame;                  // Fotograma de animación del personaje y tabla
    u8 spriteIndex;                // Índice de sprite de renderizado
    u8 facingDir;                  // Orientación visual: 0 = derecha, 1 = izquierda
    u8 active;                     // Booleano: jugador activo en la partida
};

/* Estructura de Peligro Fluvial (Tiburón, Mina, Boya) */
struct wakeboard_hazard {
    s32 posX;                      // Posición transversal X en Q8
    s32 posY;                      // Posición longitudinal Y en Q8
    s32 posZ;                      // Altura sobre el agua Z en Q8
    s32 velX;                      // Velocidad transversal X en Q8
    s32 velY;                      // Velocidad longitudinal Y en Q8
    s32 velZ;                      // Velocidad vertical Z en Q8
    s32 radius;                    // Radio de colisión en Q8
    s32 patrolMinX;                // Límite izquierdo de patrulla en Q8
    s32 patrolMaxX;                // Límite derecho de patrulla en Q8
    s32 targetDist;                // Rango de detección del jugador en Q8
    s32 state;                     // Estado del peligro (WAKEBOARD_SHARK_STATE_*, etc.)
    s32 timer;                     // Temporizador interno del objeto
    s32 animFrame;                 // Fotograma de animación
    s32 damage;                    // Cantidad de daño que inflige al jugador
    u8 type;                       // Tipo de peligro (WAKEBOARD_HAZARD_*)
    u8 active;                     // Booleano: si está activo en el escenario
    u8 direction;                  // Dirección de movimiento (0: derecha, 1: izquierda)
};

/* --- Prototipos de Funciones del Controlador de Jugador (wakeboard_player.c) --- */
void Wakeboard_Init(struct wakeboard_player *player, s32 initX, s32 initY);
void Wakeboard_Update(struct wakeboard_player *player);
void Wakeboard_Draw(struct wakeboard_player *player);
void Wakeboard_HandleInput(struct wakeboard_player *player, u16 keysHeld, u16 keysPressed);
void Wakeboard_CutTurn(struct wakeboard_player *player, s32 direction);
void Wakeboard_RampJump(struct wakeboard_player *player, s32 rampPowerZ, s32 rampBoostY);
void Wakeboard_Hurt(struct wakeboard_player *player, s32 damage);
void Wakeboard_Destroy(struct wakeboard_player *player);

/* --- Prototipos de Funciones de Física Hidrodinámica (wakeboard_physics.c) --- */
void WakeboardPhysics_UpdateHydro(struct wakeboard_physics *phys);
void WakeboardPhysics_ApplyWaterDrag(struct wakeboard_physics *phys, s32 dragFactor);
void WakeboardPhysics_HandleRampLaunch(struct wakeboard_physics *phys, s32 launchSpeedZ, s32 launchSpeedY);
s32  WakeboardPhysics_ResolveBoundary(struct wakeboard_physics *phys, s32 minX, s32 maxX, s32 minY, s32 maxY);

/* --- Prototipos de Funciones de Peligros Fluviales (wakeboard_hazards.c) --- */
void WakeboardShark_Init(struct wakeboard_hazard *hazard, s32 initX, s32 initY, s32 patrolMinX, s32 patrolMaxX);
void WakeboardShark_Update(struct wakeboard_hazard *hazard, struct wakeboard_player *player);
void WakeboardMine_Init(struct wakeboard_hazard *hazard, s32 initX, s32 initY);
void WakeboardMine_Update(struct wakeboard_hazard *hazard, struct wakeboard_player *player);
void WakeboardBuoy_Init(struct wakeboard_hazard *hazard, s32 initX, s32 initY);
void WakeboardBuoy_Update(struct wakeboard_hazard *hazard, struct wakeboard_player *player);
s32  WakeboardHazards_CheckCollision(struct wakeboard_hazard *hazards, s32 hazardCount, struct wakeboard_player *player);

#endif /* GUARD_GAME_VEHICLES_WAKEBOARD_H */
