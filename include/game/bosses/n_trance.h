#ifndef GUARD_GAME_BOSSES_N_TRANCE_H
#define GUARD_GAME_BOSSES_N_TRANCE_H

#include "core.h"
#include "game/entities/entity.h"
#include "game/bosses/boss_ctrl.h"

/* Estados de N. Trance (Crash Bandicoot 2: N-Tranced GBA)
 * Flujo de combate FSM - Maestro del hipnotismo en armadura de huevo cibernética:
 * 1. INIT: Entrada levitando en su cápsula mecánica de huevo dorado
 * 2. HOVER_AIM: Vuelo con propulsión y balanceo senoidal, apuntando hacia Crash
 * 3. HYPNO_BEAM: Carga y disparo del rayo hipnótico en espiral
 * 4. CLAW_ATTACK: Disparo y retracción del puño / garra extensible a resorte
 * 5. SHELL_SPIN: Retracción dentro del caparazón blindado rodando y rebotando
 * 6. OVERHEATED: Compuerta / escotilla abierta expulsando vapor, mareado (vulnerable)
 * 7. DAMAGE: Impacto recibido, retroceso, chispas y cierre de compuerta
 * 8. DEFEATED: Colapso de la armadura, explosión cibernética y derrota final
 */
#define N_TRANCE_STATE_INIT           0
#define N_TRANCE_STATE_HOVER_AIM      1
#define N_TRANCE_STATE_HYPNO_BEAM     2
#define N_TRANCE_STATE_CLAW_ATTACK    3
#define N_TRANCE_STATE_SHELL_SPIN     4
#define N_TRANCE_STATE_OVERHEATED     5
#define N_TRANCE_STATE_DAMAGE         6
#define N_TRANCE_STATE_DEFEATED       7

/* Modos de animación de N. Trance */
#define N_TRANCE_ANIM_IDLE            0
#define N_TRANCE_ANIM_HOVER           1
#define N_TRANCE_ANIM_AIM             2
#define N_TRANCE_ANIM_HYPNO_BEAM      3
#define N_TRANCE_ANIM_CLAW_EXTEND     4
#define N_TRANCE_ANIM_SHELL_SPIN      5
#define N_TRANCE_ANIM_HATCH_OPEN      6
#define N_TRANCE_ANIM_DAMAGE          7
#define N_TRANCE_ANIM_DEFEATED        8

/* Constantes de combate y cinemática */
#define N_TRANCE_DEFAULT_HP           3
#define N_TRANCE_MAX_HP               3
#define N_TRANCE_HOVER_SPEED          0x01E0
#define N_TRANCE_SHELL_SPEED          0x03C0
#define N_TRANCE_CLAW_SPEED           0x04C0
#define N_TRANCE_CLAW_MAX_REACH       0x8800  /* 136 píxeles en Q8 */
#define N_TRANCE_BEAM_SPEED           0x0440

/* Entidad de N. Trance */
struct n_trance {
    struct moving_sprite base;     /* 0x00 - MovingSprite para física de levitación y proyectiles */
    struct boss_ctrl *ctrl;        /* 0x78 - Controlador de eventos del jefe */
    s32 state;                     /* Estado actual de la FSM */
    s32 prevState;                 /* Estado previo */
    s32 timer;                     /* Temporizador de estado */
    s32 subState;                  /* Subfase de la acción actual */
    s32 hp;                        /* Puntos de salud restantes */
    s32 maxHp;                     /* Salud máxima */
    s32 phase;                     /* Fase del combate (0..2) */
    s32 targetX;                   /* Posición X objetivo */
    s32 targetY;                   /* Posición Y objetivo */
    s32 hoverBaseY;                /* Altura base de levitación */
    s32 hoverAngle;                /* Ángulo para oscilación senoidal */
    /* Puño / Garra extensible */
    s32 clawLength;                /* Longitud actual de extensión (Q8) */
    s32 clawMaxReach;              /* Alcance máximo de la garra */
    s32 clawSpeed;                 /* Velocidad de extensión / retracción */
    s32 clawState;                 /* 0=extendiendo, 1=sosteniendo, 2=retrayendo */
    /* Rayo hipnótico */
    s32 beamX;                     /* Posición X del proyectil del rayo */
    s32 beamY;                     /* Posición Y del proyectil del rayo */
    s32 beamSpeedX;                /* Velocidad X del rayo hipnótico */
    s32 beamSpeedY;                /* Velocidad Y del rayo hipnótico */
    s32 beamTimer;                 /* Temporizador del rayo */
    s32 beamActive;                /* 1 si el rayo hipnótico está en vuelo */
    s32 beamAngle;                 /* Ángulo de rotación de la espiral hipnótica */
    /* Giro en caparazón */
    s32 shellSpeedX;               /* Velocidad horizontal al rebotar en caparazón */
    s32 shellSpeedY;               /* Velocidad vertical del caparazón */
    s32 shellBounceCount;          /* Cantidad de rebotes completados */
    /* Banderas y atributos */
    u32 flags;                     /* Banderas de estado de combate */
    u8 invulnerableTimer;          /* Temporizador de parpadeo invulnerable */
    u8 facing;                     /* Orientación (0=derecha, 1=izquierda) */
    u8 hatchOpen;                  /* 1 cuando la escotilla está abierta (vulnerable) */
    u8 pad[1];
};

/* Prototipos de métodos de N. Trance */
struct n_trance *CreateNTrance(u16 id, s32 x, s32 y, u16 param);
void DestroyNTrance(struct n_trance *self);
void NTrance_Update(struct n_trance *self);
void NTrance_SetState(struct n_trance *self, s32 state);
void NTrance_HandleEvent(struct n_trance *self, s32 from, s32 event, s32 arg);
void NTrance_FireHypnoBeam(struct n_trance *self);

#endif /* GUARD_GAME_BOSSES_N_TRANCE_H */
