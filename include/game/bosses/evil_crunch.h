#ifndef GUARD_GAME_BOSSES_EVIL_CRUNCH_H
#define GUARD_GAME_BOSSES_EVIL_CRUNCH_H

#include "core.h"
#include "game/entities/entity.h"
#include "game/bosses/boss_ctrl.h"

/* Estados de Evil Crunch (Crash Bandicoot 2: N-Tranced GBA)
 * Flujo de combate FSM:
 * 1. INIT: Presentación/rugido inicial
 * 2. WALK: Acecho y persecución caminando hacia Crash
 * 3. SLAM: Embestida veloz y salto con puñetazo sísmico al suelo
 * 4. DEBRIS: Impacto telúrico que hace caer estalagmitas/escombros del techo
 * 5. STUNNED: Brazo atascado en el suelo, agotado y vulnerable a giros/planchazos
 * 6. DAMAGE: Reacción a golpe recibido, retroceso y aumento de fase
 * 7. DEFEATED: Colapso y liberación del control mental de N-Trance
 */
#define EVIL_CRUNCH_STATE_INIT       0
#define EVIL_CRUNCH_STATE_WALK       1
#define EVIL_CRUNCH_STATE_SLAM       2
#define EVIL_CRUNCH_STATE_DEBRIS     3
#define EVIL_CRUNCH_STATE_STUNNED    4
#define EVIL_CRUNCH_STATE_DAMAGE     5
#define EVIL_CRUNCH_STATE_DEFEATED   6

/* Modos de animación de Evil Crunch */
#define EVIL_CRUNCH_ANIM_IDLE        0
#define EVIL_CRUNCH_ANIM_WALK        1
#define EVIL_CRUNCH_ANIM_CHARGE      2
#define EVIL_CRUNCH_ANIM_SLAM        3
#define EVIL_CRUNCH_ANIM_STUNNED     4
#define EVIL_CRUNCH_ANIM_DAMAGE      5
#define EVIL_CRUNCH_ANIM_DEFEATED    6

/* Constantes de combate */
#define EVIL_CRUNCH_DEFAULT_HP       3
#define EVIL_CRUNCH_MAX_HP           3
#define EVIL_CRUNCH_SLAM_FORCE       0x0600
#define EVIL_CRUNCH_WALK_SPEED       0x0180
#define EVIL_CRUNCH_CHARGE_SPEED     0x0380

/* Entidad de Evil Crunch */
struct evil_crunch {
    struct ground_sprite base;     /* 0x00 - GroundSprite para anclaje a suelo y física */
    struct boss_ctrl *ctrl;        /* 0x80 - Controlador de eventos del jefe */
    s32 state;                     /* Estado actual de la FSM */
    s32 prevState;                 /* Estado anterior */
    s32 timer;                     /* Temporizador de estado */
    s32 subState;                  /* Subfase de la acción actual */
    s32 hp;                        /* Puntos de salud restantes */
    s32 maxHp;                     /* Salud máxima */
    s32 phase;                     /* Fase del combate (0..2) */
    s32 targetX;                   /* Posición X objetivo */
    s32 targetY;                   /* Posición Y objetivo */
    s32 chargeSpeed;               /* Velocidad de embestida horizontal */
    s32 slamCount;                 /* Puñetazos sísmicos ejecutados */
    s32 debrisTimer;               /* Temporizador para caída de escombros */
    s32 debrisCount;               /* Cantidad de rocas/escombros restantes */
    u32 flags;                     /* Banderas de estado de combate */
    u8 invulnerableTimer;          /* Temporizador de parpadeo invulnerable */
    u8 facing;                     /* Orientación (0=derecha, 1=izquierda) */
    u8 pad[2];
};

/* Prototipos de métodos de Evil Crunch */
struct evil_crunch *CreateEvilCrunch(u16 id, s32 x, s32 y, u16 param);
void DestroyEvilCrunch(struct evil_crunch *self);
void EvilCrunch_Update(struct evil_crunch *self);
void EvilCrunch_SetState(struct evil_crunch *self, s32 state);
void EvilCrunch_HandleEvent(struct evil_crunch *self, s32 from, s32 event, s32 arg);

#endif /* GUARD_GAME_BOSSES_EVIL_CRUNCH_H */
