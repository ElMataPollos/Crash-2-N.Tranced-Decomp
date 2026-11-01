#ifndef GUARD_GAME_BOSSES_N_TROPY_H
#define GUARD_GAME_BOSSES_N_TROPY_H

#include "core.h"
#include "game/entities/entity.h"
#include "game/bosses/boss_ctrl.h"

/* Estados de N. Tropy (Crash Bandicoot 2: N-Tranced GBA)
 * Flujo de combate FSM - Amo y Señor del Tiempo en su plataforma-reloj cronomagnética:
 * 1. INIT: Entrada levitando sobre el mecanismo del reloj flotante en el vórtice temporal
 * 2. HOVER_CLOCK: Patrullaje con oscilación senoidal y balanceo cronológico sobre la arena
 * 3. FORK_BEAM: Carga y descarga del rayo sónico/temporal del diapasón que electrifica plataformas
 * 4. TIME_RIFT: Apertura de vórtices y grietas de distorsión espacio-temporal que atraen a Crash
 * 5. MISSILE_BARRAGE: Ráfaga balística de orbes cronomagnéticos teledirigidos hacia el jugador
 * 6. DIZZY_VULNERABLE: Sobrecarga temporal, pérdida de equilibrio en el reloj y aturdimiento (vulnerable)
 * 7. DAMAGE: Impacto recibido, retroceso con chispas temporales y recuperación a una fase más intensa
 * 8. DEFEATED: Colapso del artefacto cronológico, implosión de grietas y caída final al abismo temporal
 */
#define N_TROPY_STATE_INIT               0
#define N_TROPY_STATE_HOVER_CLOCK        1
#define N_TROPY_STATE_FORK_BEAM          2
#define N_TROPY_STATE_TIME_RIFT          3
#define N_TROPY_STATE_MISSILE_BARRAGE    4
#define N_TROPY_STATE_DIZZY_VULNERABLE   5
#define N_TROPY_STATE_DAMAGE             6
#define N_TROPY_STATE_DEFEATED           7

/* Modos de animación de N. Tropy */
#define N_TROPY_ANIM_IDLE                0
#define N_TROPY_ANIM_HOVER               1
#define N_TROPY_ANIM_FORK_AIM            2
#define N_TROPY_ANIM_FORK_FIRE           3
#define N_TROPY_ANIM_TIME_RIFT           4
#define N_TROPY_ANIM_MISSILE_CAST        5
#define N_TROPY_ANIM_DIZZY               6
#define N_TROPY_ANIM_DAMAGE              7
#define N_TROPY_ANIM_DEFEATED            8

/* Constantes de combate y cinemática temporal */
#define N_TROPY_DEFAULT_HP               3
#define N_TROPY_MAX_HP                   3
#define N_TROPY_MAX_PHASES               3
#define N_TROPY_MAX_RIFTS                4
#define N_TROPY_MAX_ORBS                 6
#define N_TROPY_MAX_PLATFORMS            3

#define N_TROPY_HOVER_SPEED              0x0200
#define N_TROPY_ORB_SPEED                0x0380
#define N_TROPY_BEAM_SPEED               0x0500

/* Proyectil del Diapasón Sónico/Temporal (Tuning Fork Beam) */
struct n_tropy_fork_beam {
    s32 active;                    /* 1 si el rayo sónico está activo */
    s32 startX;                    /* Origen X (punta del diapasón) */
    s32 startY;                    /* Origen Y (punta del diapasón) */
    s32 targetX;                   /* Coordenada X de la plataforma objetivo */
    s32 targetY;                   /* Coordenada Y de la plataforma objetivo */
    s32 timer;                     /* Temporizador de vida del rayo */
    s32 length;                    /* Longitud del haz en Q8 */
    s32 width;                     /* Anchura del impacto sónico */
    s32 targetPlatformIndex;       /* Índice de plataforma electrificada */
};

/* Grieta de Distorsión Temporal (Time Rift) */
struct n_tropy_time_rift {
    s32 active;                    /* 1 si la grieta está activa */
    s32 x;                         /* Coordenada X del centro del vórtice */
    s32 y;                         /* Coordenada Y del centro del vórtice */
    s32 radius;                    /* Radio actual de distorsión gravitatoria (Q8) */
    s32 maxRadius;                 /* Radio máximo de expansión */
    s32 timer;                     /* Temporizador de permanencia del vórtice */
    s32 pullForce;                 /* Fuerza de atracción gravitatoria/temporal */
    s32 pulseAngle;                /* Ángulo para oscilación senoidal del tamaño */
    s32 riftType;                  /* Variante o intensidad de la grieta */
};

/* Orbe Cronomagnético / Misil Temporal (Chronomagnetic Orb) */
struct n_tropy_chrono_orb {
    s32 active;                    /* 1 si el orbe está en vuelo */
    s32 x;                         /* Posición X en Q8 */
    s32 y;                         /* Posición Y en Q8 */
    s32 speedX;                    /* Velocidad horizontal */
    s32 speedY;                    /* Velocidad vertical */
    s32 targetX;                   /* Posición X hacia donde se dirige */
    s32 targetY;                   /* Posición Y hacia donde se dirige */
    s32 timer;                     /* Duración de vuelo restante */
    s32 angle;                     /* Ángulo de rotación del núcleo cronomagnético */
    s32 homingTimer;               /* Tiempo restante de corrección de rumbo */
};

/* Entidad Principal de N. Tropy */
struct n_tropy {
    struct moving_sprite base;     /* 0x00 - MovingSprite para física y colisiones */
    struct boss_ctrl *ctrl;        /* 0x78 - Controlador de eventos del jefe */
    s32 state;                     /* Estado actual de la FSM */
    s32 prevState;                 /* Estado anterior */
    s32 timer;                     /* Temporizador genérico de estado */
    s32 subState;                  /* Subfase de la acción actual */
    s32 hp;                        /* Puntos de salud restantes */
    s32 maxHp;                     /* Salud máxima (3 fases de combate) */
    s32 phase;                     /* Fase actual de combate (0, 1 o 2) */
    s32 targetX;                   /* Coordenada X de destino */
    s32 targetY;                   /* Coordenada Y de destino */
    s32 hoverBaseY;                /* Altura base de levitación del reloj */
    s32 hoverAngle;                /* Ángulo para ondulación senoidal vertical */
    s32 clockAngle;                /* Ángulo de inclinación/rotación del reloj */
    s32 clockSpeed;                /* Velocidad de traslación del reloj */

    /* Sistema de ataque con diapasón sónico/temporal */
    s32 forkChargeTimer;           /* Temporizador de acumulación de carga sónica */
    s32 forkTargetPlatform;        /* Plataforma designada para electrificar */
    struct n_tropy_fork_beam forkBeam; /* Rayo de energía del diapasón */

    /* Proyectiles y peligros temporales */
    struct n_tropy_time_rift rifts[N_TROPY_MAX_RIFTS];       /* Grietas espacio-temporales */
    struct n_tropy_chrono_orb orbs[N_TROPY_MAX_ORBS];        /* Orbes cronomagnéticos */
    s32 electrifiedPlatforms[N_TROPY_MAX_PLATFORMS];        /* Temporizadores de plataformas activas */

    /* Ráfaga de misiles temporales */
    s32 barrageCount;              /* Proyectiles disparados en la ráfaga actual */
    s32 barrageMax;                /* Total de proyectiles a disparar en la ráfaga */

    /* Banderas y atributos de control */
    u32 flags;                     /* Banderas auxiliares de combate */
    u8 invulnerableTimer;          /* Temporizador de invulnerabilidad post-daño */
    u8 facing;                     /* Orientación horizontal (0=derecha, 1=izquierda) */
    u8 isDizzy;                    /* 1 si está aturdido / vulnerable */
    u8 pad[1];
};

/* Prototipos de métodos de N. Tropy */
struct n_tropy *CreateNTropy(u16 id, s32 x, s32 y, u16 param);
void DestroyNTropy(struct n_tropy *self);
void NTropy_Update(struct n_tropy *self);
void NTropy_SetState(struct n_tropy *self, s32 state);
void NTropy_HandleEvent(struct n_tropy *self, s32 from, s32 event, s32 arg);
void NTropy_FireTuningForkBeam(struct n_tropy *self);
void NTropy_SpawnTimeRift(struct n_tropy *self);

#endif /* GUARD_GAME_BOSSES_N_TROPY_H */
