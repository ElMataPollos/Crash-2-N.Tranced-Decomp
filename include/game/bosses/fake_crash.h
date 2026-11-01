#ifndef GUARD_GAME_BOSSES_FAKE_CRASH_H
#define GUARD_GAME_BOSSES_FAKE_CRASH_H

#include "core.h"
#include "game/entities/entity.h"
#include "game/bosses/boss_ctrl.h"

/* Estados de Fake Crash (Crash Bandicoot 2: N-Tranced GBA)
 * Flujo de combate FSM - Mímica y distorsión de habilidades del jugador:
 * 1. INIT: Entrada a la arena, risa chillona y preparación
 * 2. TAUNT: Baile de burla cómico (pelvic-thrust dance) mostrando cejas y dientes
 * 3. JUMP: Salto errático y exagerado hacia la posición de Crash
 * 4. SLIDE: Barrida rasante a alta velocidad levantando polvo
 * 5. SPIN: Giro tornado descontrolado, refleja ataques y daña al contacto
 * 6. BODY_SLAM: Gran salto vertical, pausa cómica en el aire y planchazo sísmico al suelo
 * 7. STUNNED: Aturdimiento / mareo tras el esfuerzo, estrellas en la cabeza (vulnerable)
 * 8. DAMAGE: Reacción al impacto, retroceso, parpadeo y aumento de fase
 * 9. DEFEATED: Colapso exhausto, liberación del trance y recompensa
 */
#define FAKE_CRASH_STATE_INIT         0
#define FAKE_CRASH_STATE_TAUNT        1
#define FAKE_CRASH_STATE_JUMP         2
#define FAKE_CRASH_STATE_SLIDE        3
#define FAKE_CRASH_STATE_SPIN         4
#define FAKE_CRASH_STATE_BODY_SLAM    5
#define FAKE_CRASH_STATE_STUNNED      6
#define FAKE_CRASH_STATE_DAMAGE       7
#define FAKE_CRASH_STATE_DEFEATED     8

/* Modos de animación de Fake Crash */
#define FAKE_CRASH_ANIM_IDLE          0
#define FAKE_CRASH_ANIM_TAUNT         1
#define FAKE_CRASH_ANIM_JUMP          2
#define FAKE_CRASH_ANIM_SLIDE         3
#define FAKE_CRASH_ANIM_SPIN          4
#define FAKE_CRASH_ANIM_BODY_SLAM     5
#define FAKE_CRASH_ANIM_STUNNED       6
#define FAKE_CRASH_ANIM_DAMAGE        7
#define FAKE_CRASH_ANIM_DEFEATED      8

/* Constantes de combate y física */
#define FAKE_CRASH_DEFAULT_HP         3
#define FAKE_CRASH_MAX_HP             3
#define FAKE_CRASH_WALK_SPEED         0x0180
#define FAKE_CRASH_SLIDE_SPEED        0x03E0
#define FAKE_CRASH_SPIN_SPEED         0x0260
#define FAKE_CRASH_JUMP_FORCE         0x0540
#define FAKE_CRASH_SLAM_FORCE         0x06C0
#define FAKE_CRASH_GRAVITY            0x0038

/* Entidad de Fake Crash */
struct fake_crash {
    struct ground_sprite base;     /* 0x00 - GroundSprite para anclaje a suelo y física */
    struct boss_ctrl *ctrl;        /* 0x80 - Controlador de eventos del jefe */
    s32 state;                     /* Estado actual de la FSM */
    s32 prevState;                 /* Estado previo */
    s32 timer;                     /* Temporizador de estado */
    s32 subState;                  /* Subfase de la acción actual */
    s32 hp;                        /* Puntos de salud restantes */
    s32 maxHp;                     /* Salud máxima */
    s32 phase;                     /* Fase del combate (0..2) */
    s32 targetX;                   /* Posición X objetivo */
    s32 targetY;                   /* Posición Y objetivo */
    s32 moveSpeed;                 /* Velocidad de traslación horizontal */
    s32 attackCycle;               /* Índice de la secuencia cíclica de ataques */
    s32 slamCount;                 /* Conteo de planchazos ejecutados */
    s32 spinTimer;                 /* Temporizador del giro tornado */
    s32 slideTimer;                /* Duración del deslizamiento / barrida */
    s32 shockwaveActive;           /* 1 si la onda de choque del planchazo está activa */
    s32 shockwaveTimer;            /* Temporizador de la onda de choque sísmica */
    s32 shockwaveRadius;           /* Radio de expansión de la onda de choque */
    u32 flags;                     /* Banderas de estado de combate */
    u8 invulnerableTimer;          /* Temporizador de parpadeo invulnerable */
    u8 facing;                     /* Orientación (0=derecha, 1=izquierda) */
    u8 pad[2];
};

/* Prototipos de métodos de Fake Crash */
struct fake_crash *CreateFakeCrash(u16 id, s32 x, s32 y, u16 param);
void DestroyFakeCrash(struct fake_crash *self);
void FakeCrash_Update(struct fake_crash *self);
void FakeCrash_SetState(struct fake_crash *self, s32 state);
void FakeCrash_HandleEvent(struct fake_crash *self, s32 from, s32 event, s32 arg);

#endif /* GUARD_GAME_BOSSES_FAKE_CRASH_H */
