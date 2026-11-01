#ifndef GUARD_GAME_CRASH_ACTION_CTRL_H
#define GUARD_GAME_CRASH_ACTION_CTRL_H

#include "core.h"
#include "game/entities/ctrl.h"
#include "game/crash/player.h"
#include "constants/action_states.h"

#define INPUT_HELD(in) (*(u16 *)&(in))
#define INPUT_PRESSED(in) (*(u16 *)((u8 *)&(in) + 2))

struct action_ctrl;
typedef void (*ActionCtrlStateFunc)(struct action_ctrl *self);

struct action_ctrl {
    struct ctrl base;          /* 0x00 (0x10 bytes) */
    struct player *part;       /* 0x10 */
    s32 unk_14;                /* 0x14 */
    s32 frame;                 /* 0x18 */
    s32 frames;                /* 0x1C */
    u8 charge;                 /* 0x20 */
    u8 tornadoVariant;         /* 0x21 */
    u8 tornadoTurn;            /* 0x22 */
    u8 tornadoFallQueued;      /* 0x23 */
    u8 tornadoUnwinding;       /* 0x24 */
    u8 dpadLockTimer;          /* 0x25 */
    u8 spinCooldown;           /* 0x26 */
    u8 motionX;                /* 0x27 */
    u8 motionY;                /* 0x28 */
    u8 turboRun;               /* 0x29 */
    u8 unk_2A;                 /* 0x2A */
    u8 bumpTimer;              /* 0x2B */
    u8 bumpedMotionX;          /* 0x2C */
    u8 prevState;              /* 0x2D */
    u8 prevSlippery;           /* 0x2E */
    u8 motionXPending;         /* 0x2F */
    u8 motionYPending;         /* 0x30 */
    u8 motionXKeepSpeed;       /* 0x31 */
    u8 motionYKeepSpeed;       /* 0x32 */
    u8 idleFidget;             /* 0x33 */
    u8 slamBlocked;            /* 0x34 */
    u8 pad35[3];               /* 0x35 */
};

/* Function Prototypes */

/* action_ctrl.c */
void ActionCtrl_StateNop6(struct action_ctrl *self);
void ActionCtrl_StateTurboRun(struct action_ctrl *self);
void ActionCtrl_StateNop2(struct action_ctrl *self);
void ActionCtrl_StateUnusedIdle(struct action_ctrl *self);
void ActionCtrl_SetModeAnim(struct action_ctrl *self, s32 mode, s32 anim, s32 frame, s32 frames);
s32 ActionCtrl_SetTargetAnim(struct moving_sprite *part, s32 anim);
void ActionCtrl_Restart(struct action_ctrl *self);
void ActionCtrl_Destroy(struct action_ctrl *self);
void ActionCtrl_Init(struct action_ctrl *self);
void ActionCtrl_ClearUnk14(struct action_ctrl *self);
void ActionCtrl_SetMotionYKeepSpeed(struct action_ctrl *self);
void ActionCtrl_SetMotionXKeepSpeed(struct action_ctrl *self);
void ActionCtrl_SetMotionYPending(struct action_ctrl *self);
void ActionCtrl_SetMotionXPending(struct action_ctrl *self);
void ActionCtrl_ClearMotionYPending(struct action_ctrl *self);
void ActionCtrl_ClearMotionXPending(struct action_ctrl *self);
u8 ActionCtrl_IsMotionYPending(struct action_ctrl *self);
u8 ActionCtrl_IsMotionXPending(struct action_ctrl *self);
void ActionCtrl_QueueMotionYKeepSpeed(struct action_ctrl *self, s32 entry);
void ActionCtrl_QueueMotionXKeepSpeed(struct action_ctrl *self, s32 entry);
void ActionCtrl_QueueMotionY(struct action_ctrl *self, s32 entry);
void ActionCtrl_QueueMotionX(struct action_ctrl *self, s32 entry);
u8 ActionCtrl_GetPrevState(struct action_ctrl *self);

/* action_ctrl_update.c */
u8 ActionCtrl_TryDoubleJump(struct action_ctrl *self);
void ActionCtrl_HandleAirInput(struct action_ctrl *self);
void ActionCtrl_Update(struct action_ctrl *self, struct moving_sprite *unused);
void ActionCtrl_Attach(struct action_ctrl *self, struct moving_sprite *owner);
void ActionCtrl_SetMode(struct action_ctrl *self, s32 mode);

/* action_ctrl_event.c */
void ActionCtrl_Reset(struct action_ctrl *self);
void ActionCtrl_HandleEvent(struct action_ctrl *self, s32 from, s32 event, s32 arg);
void ActionCtrl_KillPlayer(struct action_ctrl *self, s32 anim);
void ActionCtrl_UpdateSkidAnim(struct action_ctrl *self);
s32 ActionCtrl_UpdateFacing(struct action_ctrl *self);

/* action_ctrl_land.c */
void ActionCtrl_StateCrawlStandUp(struct action_ctrl *self);
void ActionCtrl_StateBodySlamLand(struct action_ctrl *self);
void ActionCtrl_StateLand(struct action_ctrl *self);

/* action_ctrl_moves.c */
void ActionCtrl_StateLeftGround(struct action_ctrl *self);
void ActionCtrl_StateDying(struct action_ctrl *self);
void ActionCtrl_StateWarpIn(struct action_ctrl *self);
void ActionCtrl_StateHang(struct action_ctrl *self);
void ActionCtrl_StateUnusedHang(struct action_ctrl *self);
void ActionCtrl_ReleaseHang(struct action_ctrl *self);
void ActionCtrl_StateHangMoveStart(struct action_ctrl *self);
void ActionCtrl_StateHangMove(struct action_ctrl *self);
void ActionCtrl_StateHangStop(struct action_ctrl *self);
void ActionCtrl_DoSuperBodySlamShockwave(struct action_ctrl *self);
void ActionCtrl_StartTornadoSpin(struct action_ctrl *self, s32 turnState, s32 endState);
void ActionCtrl_StartTornadoFall(struct action_ctrl *self);
void ActionCtrl_EndSpin(struct action_ctrl *self, u8 mode, s32 flags);
void ActionCtrl_SteerSpin(struct action_ctrl *self, u8 mode);
void ActionCtrl_StartSpin(struct action_ctrl *self);
void ActionCtrl_StartHangSpin(struct action_ctrl *self);
void ActionCtrl_StartRun(struct action_ctrl *self);
void ActionCtrl_StartHighJump(struct action_ctrl *self);
void ActionCtrl_StartMaskHitJump(struct action_ctrl *self);
void ActionCtrl_StateUnusedHangRelease(struct action_ctrl *self);
void ActionCtrl_StateUnusedHangGrab(struct action_ctrl *self);
void ActionCtrl_StateHangSpin(struct action_ctrl *self);
void ActionCtrl_StateHangGrab(struct action_ctrl *self);
void ActionCtrl_StateWarpOut(struct action_ctrl *self);
void ActionCtrl_StateCrawlStop(struct action_ctrl *self);
void ActionCtrl_StateBodySlamStart(struct action_ctrl *self);

/* action_ctrl_states.c */
u8 ActionCtrl_CheckLeftGround(struct action_ctrl *self);
void ActionCtrl_ApplyMotion(struct action_ctrl *self);
void ActionCtrl_StateIdle(struct action_ctrl *self);
void ActionCtrl_StateRun(struct action_ctrl *self);
void ActionCtrl_StateJump(struct action_ctrl *self);
void ActionCtrl_StateAirborne(struct action_ctrl *self);
void ActionCtrl_StateFlipBodySlamStart(struct action_ctrl *self);
void ActionCtrl_StateSlide(struct action_ctrl *self);
void ActionCtrl_StateSpin(struct action_ctrl *self);
void ActionCtrl_StateAirSpin(struct action_ctrl *self);
void ActionCtrl_StateTornadoSpin(struct action_ctrl *self);
void ActionCtrl_StateCrouchDown(struct action_ctrl *self);
void ActionCtrl_StateCrouch(struct action_ctrl *self);
void ActionCtrl_StateStandUp(struct action_ctrl *self);
void ActionCtrl_StateCrawlStart(struct action_ctrl *self);
void ActionCtrl_StateCrawl(struct action_ctrl *self);

#endif /* GUARD_GAME_CRASH_ACTION_CTRL_H */
