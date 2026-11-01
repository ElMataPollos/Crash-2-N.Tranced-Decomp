#ifndef GUARD_GAME_BOSSES_EVIL_COCO_H
#define GUARD_GAME_BOSSES_EVIL_COCO_H

#include "core.h"
#include "game/entities/entity.h"
#include "game/bosses/boss_ctrl.h"

/* Estados de Evil Coco (Crash Bandicoot 2: N-Tranced GBA)
 * Flujo de combate FSM:
 * 1. INIT: Arranque de propulsor y elevación
 * 2. HOVER: Vuelo con propulsor, oscilación en el aire y reposicionamiento
 * 3. TELEPORT: Desmaterialización y reaparición en un punto táctico de la arena
 * 4. SHOOT: Lanzamiento de ráfagas de rayos mágicos / láser hacia Crash
 * 5. OVERHEAT: Sobrecarga del propulsor, desciende aturdida e indefensa (vulnerable)
 * 6. DAMAGE: Golpe recibido tras ataque de Crash, retroceso y chispas
 * 7. DEFEATED: Propulsor averiado, caída al suelo y liberación del trance
 */
#define EVIL_COCO_STATE_INIT       0
#define EVIL_COCO_STATE_HOVER      1
#define EVIL_COCO_STATE_TELEPORT   2
#define EVIL_COCO_STATE_SHOOT      3
#define EVIL_COCO_STATE_OVERHEAT   4
#define EVIL_COCO_STATE_DAMAGE     5
#define EVIL_COCO_STATE_DEFEATED   6

/* Modos de animación de Evil Coco */
#define EVIL_COCO_ANIM_HOVER       0
#define EVIL_COCO_ANIM_TELEPORT    1
#define EVIL_COCO_ANIM_AIM         2
#define EVIL_COCO_ANIM_SHOOT       3
#define EVIL_COCO_ANIM_OVERHEAT    4
#define EVIL_COCO_ANIM_DAMAGE      5
#define EVIL_COCO_ANIM_DEFEATED    6

/* Constantes de combate */
#define EVIL_COCO_DEFAULT_HP       3
#define EVIL_COCO_MAX_HP           3
#define EVIL_COCO_HOVER_SPEED      0x0200
#define EVIL_COCO_SHOT_SPEED       0x0400

/* Entidad de Evil Coco */
struct evil_coco {
    struct moving_sprite base;     /* 0x00 - MovingSprite para física de propulsión y vuelo */
    struct boss_ctrl *ctrl;        /* 0x78 - Controlador de eventos del jefe */
    s32 state;                     /* Estado actual de la FSM */
    s32 prevState;                 /* Estado previo */
    s32 timer;                     /* Temporizador de estado */
    s32 subState;                  /* Subfase de la acción actual */
    s32 hp;                        /* Puntos de salud restantes */
    s32 maxHp;                     /* Salud máxima */
    s32 phase;                     /* Fase del combate (0..2) */
    s32 shotsLeft;                 /* Disparos de rayos mágicos/láser restantes */
    s32 shotCooldown;              /* Enfriamiento entre proyectiles de la ráfaga */
    s32 hoverAngle;                /* Ángulo de oscilación senoidal vertical */
    s32 hoverBaseY;                /* Altura base de flotación */
    s32 targetX;                   /* Coordenada X objetivo de teletransporte/vuelo */
    s32 targetY;                   /* Coordenada Y objetivo */
    u32 flags;                     /* Banderas de estado de combate */
    u8 invulnerableTimer;          /* Temporizador de parpadeo invulnerable */
    u8 facing;                     /* Orientación (0=derecha, 1=izquierda) */
    u8 pad[2];
};

/* Prototipos de métodos de Evil Coco */
struct evil_coco *CreateEvilCoco(u16 id, s32 x, s32 y, u16 param);
void DestroyEvilCoco(struct evil_coco *self);
void EvilCoco_Update(struct evil_coco *self);
void EvilCoco_SetState(struct evil_coco *self, s32 state);
void EvilCoco_HandleEvent(struct evil_coco *self, s32 from, s32 event, s32 arg);

#endif /* GUARD_GAME_BOSSES_EVIL_COCO_H */
