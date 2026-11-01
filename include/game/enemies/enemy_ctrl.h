#ifndef GUARD_ENEMY_CTRL_H
#define GUARD_ENEMY_CTRL_H

#include "core.h"
#include "game/entities/ctrl.h"
#include "game/entities/sprite_obj.h"
#include "constants/entities.h"

/* State definitions for enemy controller */
#define ENEMY_STATE_STILL 1
#define ENEMY_STATE_PATROL 2
#define ENEMY_STATE_TRIGGER 3
#define ENEMY_STATE_ATTACK_CYCLE 4
#define ENEMY_STATE_FALL 5
#define ENEMY_STATE_BOB 6
#define ENEMY_STATE_FLIP_CYCLE 7
#define ENEMY_STATE_HOP 8
#define ENEMY_STATE_HOME_X_OSCILLATE 9
#define ENEMY_STATE_HOME_Y 10
#define ENEMY_STATE_HOME 11
#define ENEMY_STATE_UNK12 12
#define ENEMY_STATE_PATROL_ATTACK 13
#define ENEMY_STATE_ATTACK_OSCILLATE 14
#define ENEMY_STATE_PATROL_HOME_Y 15
#define ENEMY_STATE_ATTACK_SHOOT 16
#define ENEMY_STATE_SWOOP 17
#define ENEMY_STATE_SAUCER 18

/* Animation mode definitions */
#define ENEMY_MODE_NORMAL 0
#define ENEMY_MODE_TURN 1
#define ENEMY_MODE_STRIKE 2
#define ENEMY_MODE_ATTACK_START 3
#define ENEMY_MODE_ATTACK 4
#define ENEMY_MODE_ATTACK_END 5
#define ENEMY_MODE_ATTACK_TURN 6
#define ENEMY_MODE_ATTACK_STRIKE 7

#define ENEMY_ANIM_NONE 8

/* Enemy Kind / Bank identifiers */
#define ENEMY_KIND_MORAY_EEL 3
#define ENEMY_KIND_SHARK 4
#define ENEMY_KIND_PUFFERFISH 5
#define ENEMY_KIND_SEA_MINE 6
#define ENEMY_KIND_SQUID 7
#define ENEMY_KIND_ELECTRIC_EEL 8
#define ENEMY_KIND_JELLYFISH 9
#define ENEMY_KIND_VENUS_FLYTRAP 10
#define ENEMY_KIND_VULTURE 11
#define ENEMY_KIND_BLOWGUN_TRIBESMAN 12
#define ENEMY_KIND_LIZARD 13
#define ENEMY_KIND_PATROLLING_JUNGLE_ENEMY 14
#define ENEMY_KIND_PENGUIN 15
#define ENEMY_KIND_POLAR_BEAR 16
#define ENEMY_KIND_SEAL 17
#define ENEMY_KIND_WOODEN_CRUSHER 18
#define ENEMY_KIND_FROG 19
#define ENEMY_KIND_PATROLLING_SEWER_ENEMY 20
#define ENEMY_KIND_RAT 21
#define ENEMY_KIND_HOMING_SEWER_ENEMY 22
#define ENEMY_KIND_FLAMETHROWER_LAB_ASSISTANT 23
#define ENEMY_KIND_PATROLLING_SPACE_ENEMY 24
#define ENEMY_KIND_LASER_BARRIER 25
#define ENEMY_KIND_PISTON_CRUSHER 26
#define ENEMY_KIND_STATIONARY_SPACE_ENEMY 27
#define ENEMY_KIND_SAUCER_LAB_ASSISTANT 29

struct enemy_ctrl {
    struct ctrl base;          /* 0x00 */
    s32 rangeX[2];             /* 0x10 */
    s32 rangeY[2];             /* 0x18 */
    s32 boxL;                  /* 0x20 */
    s32 boxT;                  /* 0x24 */
    s32 boxR;                  /* 0x28 */
    s32 boxB;                  /* 0x2C */
    s32 idleTime;              /* 0x30 */
    s32 attackTime;            /* 0x34 */
    s32 cycleOffset;           /* 0x38 */
    s32 period;                /* 0x3C */
    s32 phase;                 /* 0x40 */
    s32 amplitude;             /* 0x44 */
    s32 shotPeriod;            /* 0x48 */
    s32 shotPhase;             /* 0x4C */
    u8 unk_50[8];              /* 0x50 */
    s32 speed;                 /* 0x58 */
    s32 accel;                 /* 0x5C */
    s32 baseX;                 /* 0x60 */
    s32 baseY;                 /* 0x64 */
    s32 mode;                  /* 0x68 */
    s32 kind;                  /* 0x6C */
    struct moving_sprite *target; /* 0x70 */
    s32 state;                 /* 0x74 */
    s32 modeB;                 /* 0x78 */
    s32 modeA;                 /* 0x7C */
    s32 counter;               /* 0x80 */
    const s32 *anims;          /* 0x84 */
    struct moving_sprite *popup; /* 0x88 */
};                             /* Size: 0x8C */

struct knocked_enemy_ctrl {
    struct ctrl base;          /* 0x00 */
};                             /* Size: 0x10 */

struct periodic_spawner {
    struct entity base;        /* 0x00 */
    void (*callback)(u32 id, u16 x, u16 y, u16 param); /* 0x1C */
    s32 period;                /* 0x20 */
    s32 phase;                 /* 0x24 */
};                             /* Size: 0x28 */

/* Motion set & globals */
extern const struct entry_set gEnemyCtrlMotionSet;
extern s32 gHomingEnemyX;
extern s32 gHomingEnemyXSaved;
extern s32 gHomingEnemyY;
extern s32 gHomingEnemyYSaved;

/* Animation maps */
extern const s32 gEnemyDefaultAnimMap[8];
extern const s32 gPenguinAnimMap[8];
extern const s32 gPufferfishAnimMap[8];
extern const s32 gBlowgunTribesmanAnimMap[8];
extern const s32 gVenusFlytrapAnimMap[8];
extern const s32 gVultureAnimMap[8];
extern const s32 gSharkAnimMap[8];
extern const s32 gSquidAnimMap[8];
extern const s32 gElectricEelAnimMap[8];
extern const s32 gFlamethrowerLabAssistantAnimMap[8];
extern const s32 gStationarySpaceEnemyAnimMap[8];
extern const s32 gPatrollingSpaceEnemyAnimMap[8];
extern const s32 gPatrollingSewerEnemyAnimMap[8];
extern const s32 gCrusherAnimMap[8];
extern const s32 gSaucerLabAssistantAnimMap[8];

/* Functions in enemy_ctrl.c */
void EnemyCtrl_SetMotionY(struct enemy_ctrl *self, s32 mode);
void EnemyCtrl_SetMotionX(struct enemy_ctrl *self, s32 mode);
void EnemyCtrl_SetAnimMode(struct enemy_ctrl *self, s32 mode);
void EnemyCtrl_UpdateOscillateX(struct enemy_ctrl *self);
void EnemyCtrl_UpdateBob(struct enemy_ctrl *self);
void EnemyCtrl_UpdateOscillateY(struct enemy_ctrl *self);
void EnemyCtrl_Reset(struct enemy_ctrl *self);
void EnemyCtrl_SetOscillator(struct enemy_ctrl *self, s32 period, s32 phase, s32 amplitude);
void EnemyCtrl_SetShotPeriod(struct enemy_ctrl *self, s32 period, s32 phase);
void EnemyCtrl_SetAttackTiming(struct enemy_ctrl *self, s32 idleTime, s32 attackTime, s32 cycleOffset);
void EnemyCtrl_SetTriggerBox(struct enemy_ctrl *self, s32 l, s32 t, s32 r, s32 b);
void EnemyCtrl_SetModeTable(struct enemy_ctrl *self, const s32 *anims);
void EnemyCtrl_SetKind(struct enemy_ctrl *self, s32 kind);
void EnemyCtrl_Attach(struct enemy_ctrl *self, struct moving_sprite *part);
void EnemyCtrl_UpdateAttackCycle(struct enemy_ctrl *self);
void EnemyCtrl_UpdateTriggerBox(struct enemy_ctrl *self);
void EnemyCtrl_SetState(struct enemy_ctrl *self, s32 state);
void EnemyCtrl_SetRangeXSpeed(struct enemy_ctrl *self, s32 radius, s32 speed, s32 accel);
void EnemyCtrl_SetRangeYSpeed(struct enemy_ctrl *self, s32 radius, s32 speed, s32 accel);
void EnemyCtrl_SetRangeX(struct enemy_ctrl *self, s32 radius);
struct enemy_ctrl *CreateEnemyCtrl(void);
void DestroyEnemyCtrl(struct enemy_ctrl *self);
s32 GetSfxVolumeAt(s32 x, s32 y);

/* Functions in enemy_ctrl_update.c */
void EnemyCtrl_Update(struct enemy_ctrl *self, struct moving_sprite *part);
void EnemyCtrl_HandleEvent(struct enemy_ctrl *self, s32 from, s32 event, s32 arg);

/* Functions in enemy_motion.c */
void EnemyCtrl_UpdateHomingX(struct enemy_ctrl *self);
void EnemyCtrl_UpdateHomingY(struct enemy_ctrl *self);
void EnemyCtrl_UpdateHop(struct enemy_ctrl *self);
void EnemyCtrl_UpdateFlipCycle(struct enemy_ctrl *self);

/* Functions in enemy_patrol.c */
void EnemyCtrl_UpdatePatrol(struct enemy_ctrl *self);

/* Functions in enemy_shooter.c */
void EnemyCtrl_UpdateShooter(struct enemy_ctrl *self);

/* Functions in knocked_enemy_ctrl.c */
struct knocked_enemy_ctrl *CreateKnockedEnemyCtrl(void);
void DestroyKnockedEnemyCtrl(struct knocked_enemy_ctrl *self);
void KnockedEnemyCtrl_Reset(struct knocked_enemy_ctrl *self);
void KnockedEnemyCtrl_Update(struct knocked_enemy_ctrl *self, struct moving_sprite *part);

/* Functions in periodic_spawner.c */
struct periodic_spawner *CreatePeriodicSpawner(void);
void DestroyPeriodicSpawner(struct periodic_spawner *self);
void PeriodicSpawner_Update(struct periodic_spawner *self);
void PeriodicSpawner_SetPeriod(struct periodic_spawner *self, s32 period, s32 phase);
void PeriodicSpawner_SetCallback(struct periodic_spawner *self, void (*callback)(u32 id, u16 x, u16 y, u16 param));
void SpawnSealSpawner(u32 id, u16 x, u16 y, u16 param);

/* Functions in spawn_enemies.c */
void SpawnLizard(u32 id, u16 x, u16 y, u16 param);
void SpawnVulture(u32 id, u16 x, u16 y, u16 param);
void SpawnVenusFlytrap(u32 id, u16 x, u16 y, u16 param);
void SpawnPatrollingJungleEnemy(u32 id, u16 x, u16 y, u16 param);
void SpawnBlowgunTribesman(u32 id, u16 x, u16 y, u16 param);
void SpawnPenguin(u32 id, u16 x, u16 y, u16 param);
void SpawnSeal(u32 id, u16 x, u16 y, u16 param);
void SpawnPolarBear(u32 id, u16 x, u16 y, u16 param);
void SpawnPufferfish(u32 id, u16 x, u16 y, u16 param);
void SpawnShark(u32 id, u16 x, u16 y, u16 param);
void SpawnMorayEel(u32 id, u16 x, u16 y, u16 param);
void SpawnElectricEel(u32 id, u16 x, u16 y, u16 param);
void SpawnSquid(u32 id, u16 x, u16 y, u16 param);
void SpawnJellyfish(u32 id, u16 x, u16 y, u16 param);
void SpawnLaserBarrier(u32 id, u16 x, u16 y, u16 param);
void SpawnStationarySpaceEnemy(u32 id, u16 x, u16 y, u16 param);
void SpawnPatrollingSpaceEnemy(u32 id, u16 x, u16 y, u16 param);
void SpawnSaucerLabAssistant(u32 id, u16 x, u16 y, u16 param);
void SpawnPistonCrusher(u32 id, u16 x, u16 y, u16 param);
void SpawnFlamethrowerLabAssistant(u32 id, u16 x, u16 y, u16 param);
void SpawnHomingSewerEnemy(u32 id, u16 x, u16 y, u16 param);
void SpawnPatrollingSewerEnemy(u32 id, u16 x, u16 y, u16 param);
void SpawnRat(u32 id, u16 x, u16 y, u16 param);
void SpawnFrog(u32 id, u16 x, u16 y, u16 param);
void SpawnSeaMine(u32 id, u16 x, u16 y, u16 param);
void SpawnWoodenCrusher(u32 id, u16 x, u16 y, u16 param);

#endif /* GUARD_ENEMY_CTRL_H */
