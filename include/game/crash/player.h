#ifndef GUARD_GAME_CRASH_PLAYER_H
#define GUARD_GAME_CRASH_PLAYER_H

#include "core.h"
#include "game/entities/ground_sprite.h"
#include "game/entities/ctrl.h"
#include "game/crates/crate.h"
#include "game/objects/platform.h"

/* Entidad del Jugador (Crash / Coco) y Controladores de Natación e Input (Player, SwimCtrl, InputCtrl)
 * Gestiona el estado del personaje principal, rastro de máscara Aku Aku, colisiones con objetos/cajas,
 * eventos de impacto/recolección y los controladores de buceo submarino (SwimCtrl) y vehículo hover (InputCtrl).
 */

#define PLAYER_CTRL_MODE_ACTION 0
#define PLAYER_CTRL_MODE_SWIM   1
#define PLAYER_CTRL_MODE_UNK2   2
#define PLAYER_CTRL_MODE_INPUT  3

#define CTRL_KEEP 0x7FFFFFFF

#define SWIM_STATE_IDLE       0
#define SWIM_STATE_SWIM       1
#define SWIM_STATE_STROKE     2
#define SWIM_STATE_SPIN       3
#define SWIM_STATE_TURN       4
#define SWIM_STATE_STOP       5
#define SWIM_STATE_SWIM_START 6
#define SWIM_STATE_DEAD       7

#define SWIM_MODE_IDLE            0
#define SWIM_MODE_SWIM            1
#define SWIM_MODE_STROKE          2
#define SWIM_MODE_SPIN            3
#define SWIM_MODE_TURN_RIGHT      4
#define SWIM_MODE_SPIN_TURN_RIGHT 5
#define SWIM_MODE_TURN_LEFT       6
#define SWIM_MODE_SPIN_TURN_LEFT  7

#define SWIM_STROKE_SPEED 0x02C0
#define SWIM_SPIN_SPEED   0x03C0

#define INPUT_CTRL_STATE_START       0
#define INPUT_CTRL_STATE_RIDE        1
#define INPUT_CTRL_STATE_UNUSED_RIDE 2
#define INPUT_CTRL_STATE_DEAD        3

#define INPUT_CTRL_DIR_STATE_NONE 0
#define INPUT_CTRL_DIR_STATE_UP   1
#define INPUT_CTRL_DIR_STATE_DOWN 2

struct player {
    struct ground_sprite base;             /* 0x000 (0x80 bytes) */
    u8 busy;                               /* 0x080 */
    u8 pad81[3];
    s32 ctrlMode;                          /* 0x084 */
    u32 deadline;                          /* 0x088 */
    u8 bumped;                             /* 0x08C */
    u8 countdown;                          /* 0x08D */
    u8 bounce;                             /* 0x08E */
    u8 pad8F;
    s32 list[5];                           /* 0x090 */
    s32 listCount;                         /* 0x0A4 */
    s32 listCountAlt;                      /* 0x0A8 */
    struct entity *carried;                /* 0x0AC */
    struct sprite *child;                  /* 0x0B0 */
    struct vec2 maskTrail[8];              /* 0x0B4 */
    s32 maskTrailIdx;                      /* 0x0F4 */
    u8 slippery;                           /* 0x0F8 */
    u8 hanging;                            /* 0x0F9 */
    u8 pushLeft;                           /* 0x0FA */
    u8 pushRight;                          /* 0x0FB */
    u8 padFC[8];
    u8 dead;                               /* 0x104 */
    u8 cleared;                            /* 0x105 */
    u8 pad106[2];
    struct collision_queue collisionQueue; /* 0x108 (0x248 bytes) */
};

struct swim_ctrl {
    struct ctrl base;      /* 0x00 */
    struct player *target; /* 0x10 */
    s32 unk_14;            /* 0x14 */
    s32 timer;             /* 0x18 */
    s32 timerMax;          /* 0x1C */
    u8 repeat;             /* 0x20 */
    u8 tilt;               /* 0x21 */
    u8 mode;               /* 0x22 */
    u8 spinCooldown;       /* 0x23 */
    u8 motionX;            /* 0x24 */
    u8 motionY;            /* 0x25 */
    u8 unk_26;             /* 0x26 */
    u8 idleTimer;          /* 0x27 */
    u32 deadline;          /* 0x28 */
    u8 motionXPending;     /* 0x2C */
    u8 motionYPending;     /* 0x2D */
    u8 pad2E[2];
};

struct input_ctrl {
    struct ctrl base;               /* 0x00 */
    struct player *target;          /* 0x10 */
    u8 motionX;                     /* 0x14 */
    u8 motionY;                     /* 0x15 */
    u8 dirState;                    /* 0x16 */
    u8 motionXPending;              /* 0x17 */
    u8 motionYPending;              /* 0x18 */
    u8 motionXKeepSpeed;            /* 0x19 */
    u8 motionYKeepSpeed;            /* 0x1A */
    u8 pad1B;
    struct camera_lead *cameraLead; /* 0x1C */
    u8 flag20;                      /* 0x20 */
    u8 pad21[3];
    s32 timer;                      /* 0x24 */
};

/* player.c */
void Player_Init(struct player *self, u8 isCoco);
struct collision_queue *Player_GetCollisionQueue(struct player *self);
void Player_ClearDead(struct player *self);
void Player_SetDead(struct player *self);
u8 Player_IsDead(struct player *self);
void Player_StartRampX(struct player *self, s32 start, s32 step, s32 target);
void Player_SetRampX(struct player *self, s32 start, s32 step, s32 target);
void Player_DecrementCountdown(struct player *self);
void Player_ClearCountdown(struct player *self);
void Player_IncrementCountdown(struct player *self);
u8 Player_GetCountdown(struct player *self);
s32 Player_IsInvulnerable(struct player *self);
void Player_ClearInvulnerability(struct player *self);
void Player_SetInvulnerable(struct player *self, s32 duration);
void Player_SetControlMode(struct player *self, s32 mode);
s32 Player_GetControlMode(struct player *self);
struct entity *Player_GetStandingOn(struct player *self);
void Player_SetStandingOn(struct player *self, struct entity *ent);
void Player_SetBusy(struct player *self, u8 value);
u8 Player_IsBusy(struct player *self);
void Player_ClearListCount(struct player *self);
void Player_IncrementListCount(struct player *self);
s32 Player_GetListCount(struct player *self);
void Player_ClearListCountAlt(struct player *self);
void Player_IncrementListCountAlt(struct player *self);
s32 Player_GetListCountAlt(struct player *self);
void Player_ClearBounce(struct player *self);
void Player_IncrementBounce(struct player *self);
u8 Player_GetBounce(struct player *self);
void Player_SetBumped(struct player *self, u8 value);
u8 Player_IsBumped(struct player *self);
u8 Player_GetPushRight(struct player *self);
void Player_SetPushRight(struct player *self, u8 value);
u8 Player_GetPushLeft(struct player *self);
void Player_SetPushLeft(struct player *self, u8 value);
u8 Player_IsHanging(struct player *self);
void Player_SetHanging(struct player *self, u8 value);
u8 Player_IsSlippery(struct player *self);
void Player_SetSlippery(struct player *self, u8 value);
s32 Player_GetListEntry(struct player *self, s32 index);
void Player_StoreListEntry(struct player *self, s32 index, s32 value);

/* player_collide.c */
s32 Player_CheckPlayerContact(struct player *self);

/* player_reset.c */
void Player_Reset(struct player *self);
void Player_ResetForRoom(struct player *self);

/* player_update.c */
void Player_TouchPlayer(struct player *self);
void Player_HandleEvent(struct player *self, s32 from, s32 event, s32 arg);
void Player_Draw(struct player *self);
s32 Player_ApplyVelocity(struct player *self);
u8 Player_HasRampYTarget(struct player *self);
void Player_ClearSpeedY(struct player *self);
void Player_StopFalling(struct player *self);
void Player_Update(struct player *self);
u8 Player_TouchesBox(struct player *self, struct aabb *box);
void Player_Destroy(struct player *self);

/* swim_ctrl.c, swim_ctrl_stroke.c, swim_ctrl_drift.c */
void SwimCtrl_CheckTurn(struct swim_ctrl *self);
void SwimCtrl_HandleEvent(struct swim_ctrl *self, s32 from, s32 event, s32 arg);
void SwimCtrl_KillPlayer(struct swim_ctrl *self, s32 anim);
void SwimCtrl_Update(struct swim_ctrl *self, struct moving_sprite *part);
void SwimCtrl_ApplyMotion(struct swim_ctrl *self);
void SwimCtrl_StateIdle(struct swim_ctrl *self);
void SwimCtrl_StateSwim(struct swim_ctrl *self);
void SwimCtrl_StateStroke(struct swim_ctrl *self);
void SwimCtrl_StateSpin(struct swim_ctrl *self);
void SwimCtrl_StateTurn(struct swim_ctrl *self);
void SwimCtrl_StateSwimStart(struct swim_ctrl *self);
void SwimCtrl_StateStop(struct swim_ctrl *self);
void SwimCtrl_StateDead(struct swim_ctrl *self);
void SwimCtrl_Attach(struct swim_ctrl *self, struct moving_sprite *owner);
void SwimCtrl_StartMotionYFromSet(struct swim_ctrl *self, struct player *part, s32 idx);
void SwimCtrl_StartMotionXFromSet(struct swim_ctrl *self, struct player *part, s32 idx);
void SwimCtrl_SetState(struct swim_ctrl *self, s32 newState, s32 newMode, s32 newTimer, s32 newTimerMax);
void SwimCtrl_SetDriftX(s32 start, s32 step, s32 target);
void SwimCtrl_SetDriftY(s32 start, s32 step, s32 target);
s32 SwimCtrl_GetDriftStep(s32 v);
void SwimCtrl_ApplyTilt(struct swim_ctrl *self);
void SwimCtrl_StartSwim(struct swim_ctrl *self);
void SwimCtrl_Destroy(struct swim_ctrl *self);
void SwimCtrl_Init(struct swim_ctrl *self);
void SwimCtrl_ClearUnk14(struct swim_ctrl *self);
void SwimCtrl_SetMotionYPending(struct swim_ctrl *self);
void SwimCtrl_SetMotionXPending(struct swim_ctrl *self);
void SwimCtrl_ClearMotionYPending(struct swim_ctrl *self);
void SwimCtrl_ClearMotionXPending(struct swim_ctrl *self);
u8 SwimCtrl_IsMotionYPending(struct swim_ctrl *self);
u8 SwimCtrl_IsMotionXPending(struct swim_ctrl *self);
void SwimCtrl_QueueMotionY(struct swim_ctrl *self, u8 entry);
void SwimCtrl_QueueMotionX(struct swim_ctrl *self, u8 entry);
void SwimCtrl_Reset(struct swim_ctrl *self);
void SwimCtrl_Restart(struct swim_ctrl *self);
void SwimCtrl_StartStroke(struct swim_ctrl *self);
void SwimCtrl_StartSpin(struct swim_ctrl *self);
void SwimCtrl_ApplySwimDrift(struct swim_ctrl *self);

/* input_ctrl.c, input_ctrl_queue.c */
void InputCtrl_KillPlayer(struct input_ctrl *self, s32 anim);
void InputCtrl_StateStart(struct input_ctrl *self);
void InputCtrl_Update(struct input_ctrl *self, struct moving_sprite *part);
void InputCtrl_ApplyMotion(struct input_ctrl *self);
void InputCtrl_SetModeAnim(struct input_ctrl *self, s32 mode, s32 anim, s32 unused3, s32 unused4);
void InputCtrl_StateDead(struct input_ctrl *self);
void InputCtrl_StateUnusedRide(struct input_ctrl *self);
void InputCtrl_StateRide(struct input_ctrl *self);
void InputCtrl_Restart(struct input_ctrl *self);
void InputCtrl_Reset(struct input_ctrl *self);
void InputCtrl_HandleEvent(struct input_ctrl *self, s32 from, s32 event, s32 arg);
void InputCtrl_Attach(struct input_ctrl *self, struct moving_sprite *owner);
void InputCtrl_Destroy(struct input_ctrl *self);
void InputCtrl_Init(struct input_ctrl *self);
void InputCtrl_SetMotionYPending(struct input_ctrl *self);
void InputCtrl_SetMotionXPending(struct input_ctrl *self);
void InputCtrl_CancelMotionY(struct input_ctrl *self);
void InputCtrl_CancelMotionX(struct input_ctrl *self);
u8 InputCtrl_IsMotionYPending(struct input_ctrl *self);
u8 InputCtrl_IsMotionXPending(struct input_ctrl *self);
void InputCtrl_QueueMotionYKeepSpeed(struct input_ctrl *self, u8 entry);
void InputCtrl_QueueMotionXKeepSpeed(struct input_ctrl *self, u8 entry);
void InputCtrl_QueueMotionY(struct input_ctrl *self, u8 entry);
void InputCtrl_QueueMotionX(struct input_ctrl *self, u8 entry);

#endif /* GUARD_GAME_CRASH_PLAYER_H */
