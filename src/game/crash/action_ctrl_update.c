#include "game/crash/action_ctrl.h"
#include "game/entities/sprite_obj.h"
#include "game/crash/player.h"
#include "game/level/level_state.h"
#include "game/level/bg_layer.h"
#include "engine/sys/system.h"
#include "globals.h"

/* Tabla de despacho de los 42 estados de ActionCtrl */
static const ActionCtrlStateFunc sActionCtrlStateFuncs[42] = {
    ActionCtrl_StateIdle,               /* 0 */
    ActionCtrl_StateUnusedIdle,         /* 1 */
    ActionCtrl_StateNop2,               /* 2 */
    ActionCtrl_StateRun,                /* 3 */
    ActionCtrl_StateTurboRun,           /* 4 */
    ActionCtrl_StateJump,               /* 5 */
    ActionCtrl_StateNop6,               /* 6 */
    ActionCtrl_StateAirborne,           /* 7 */
    ActionCtrl_StateBodySlamStart,      /* 8 */
    ActionCtrl_StateAirborne,           /* 9 */
    ActionCtrl_StateFlipBodySlamStart,  /* 10 */
    ActionCtrl_StateAirborne,           /* 11 */
    ActionCtrl_StateSlide,              /* 12 */
    ActionCtrl_StateSpin,               /* 13 */
    ActionCtrl_StateAirSpin,            /* 14 */
    ActionCtrl_StateTornadoSpin,        /* 15 */
    ActionCtrl_StateCrouchDown,         /* 16 */
    ActionCtrl_StateCrouch,             /* 17 */
    ActionCtrl_StateStandUp,            /* 18 */
    ActionCtrl_StateCrawlStart,         /* 19 */
    ActionCtrl_StateCrawl,              /* 20 */
    ActionCtrl_StateCrawlStandUp,       /* 21 */
    ActionCtrl_StateBodySlamLand,       /* 22 */
    ActionCtrl_StateLand,               /* 23 */
    ActionCtrl_StateAirborne,           /* 24 */
    ActionCtrl_StateAirborne,           /* 25 */
    ActionCtrl_StateAirborne,           /* 26 */
    ActionCtrl_StateCrawlStop,          /* 27 */
    ActionCtrl_StateLeftGround,         /* 28 */
    ActionCtrl_StateDying,              /* 29 */
    ActionCtrl_StateWarpOut,            /* 30 */
    ActionCtrl_StateHangGrab,           /* 31 */
    ActionCtrl_StateHang,               /* 32 */
    ActionCtrl_StateHangSpin,           /* 33 */
    ActionCtrl_StateUnusedHang,         /* 34 */
    ActionCtrl_StateUnusedHangGrab,     /* 35 */
    ActionCtrl_ReleaseHang,             /* 36 */
    ActionCtrl_StateHangMoveStart,      /* 37 */
    ActionCtrl_StateHangMove,           /* 38 */
    ActionCtrl_StateUnusedHangRelease,  /* 39 */
    ActionCtrl_StateHangStop,           /* 40 */
    ActionCtrl_StateWarpIn              /* 41 */
};

void ActionCtrl_Attach(struct action_ctrl *self, struct moving_sprite *owner)
{
    self->base.owner = owner;
    self->part = (struct player *)owner;
}

void ActionCtrl_SetMode(struct action_ctrl *self, s32 mode)
{
    self->prevState = self->base.state;
    self->base.state = mode;
}

u8 ActionCtrl_TryDoubleJump(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u16 pressed;
    s32 one;

    if (self->base.state == ACTION_STATE_AIR_SPIN)
        return 0;

    pressed = INPUT_PRESSED(in) & A_BUTTON;
    one = 1;
    if (pressed) {
        s32 jumps = self->frame;

        if (jumps == 0 && LevelState_HasDoubleJump()) {
            if (self->part->base.tag == 6 && self->part->base.frame >= 0) {
                self->frame++;
                gPlayer->slippery = jumps;
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x12);
                ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FLIP_JUMP);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 6);
                self->motionXKeepSpeed = jumps; self->motionXPending = one; self->motionX = 0xD;
                self->motionYKeepSpeed = jumps; self->motionYPending = one; self->motionY = 0xD;
                Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
                return 1;
            } else if (self->part->base.tag == 0xB && self->part->base.frame >= 0) {
                self->frame++;
                ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_HIGH_JUMP);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xA);
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0xE;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0xE;
                Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
                return 1;
            } else if (self->part->base.tag == 0xC) {
                self->frame++;
                ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_HIGH_JUMP);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xA);
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0xC;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0xC;
                Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
                return 1;
            }
        }
    }
    return 0;
}

void ActionCtrl_HandleAirInput(struct action_ctrl *self)
{
    u8 near = 0;
    u32 in;
    struct player *p;

    if (self->part->base.speedY <= Q8(2.5) - 1) {
        near = 1;
        if (ActionCtrl_TryDoubleJump(self))
            return;
    }
    in = gKeys.all;

    if (self->base.state == ACTION_STATE_AIRBORNE_JUMP) {
        p = self->part;
        if (-p->base.speedY > Q8(1.75) - 1)
            goto done;
        if (-p->base.speedY > Q8(1.5) - 1)
            goto done;
        goto hit;
    } else if (self->base.state == ACTION_STATE_AIRBORNE_FLIP_JUMP) {
        p = self->part;
        if (-p->base.speedY > Q8(1.75) - 1)
            goto done;
        if (-p->base.speedY > Q8(0.5) - 1)
            goto done;
        goto hit;
    } else if (self->base.state == ACTION_STATE_AIRBORNE_HIGH_JUMP) {
        p = self->part;
        if (-p->base.speedY > INT_TO_Q8(1) - 1)
            goto done;
        if (-p->base.speedY > Q8(0.125) - 1)
            goto done;
    hit:
        p->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
        ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
    } else if (self->base.state == ACTION_STATE_AIR_SPIN) {
        if (self->tornadoTurn) {
            p = self->part;
            s32 speed = p->base.speedY;
            if (-speed <= Q8(0.5) - 1)
                p->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
            if (speed > 0)
                ActionCtrl_StartTornadoFall(self);
        }
    }
done:
    if (self->base.state != ACTION_STATE_AIR_SPIN && self->base.state != ACTION_STATE_AIRBORNE_HIGH_JUMP &&
        near && (in & R_BUTTON)) {
        u8 blocked = self->slamBlocked;

        if (blocked == 0) {
            u8 prev;

            self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
            prev = self->prevState;
            if (prev == ACTION_STATE_AIRBORNE_FLIP_JUMP || self->base.state == ACTION_STATE_AIRBORNE_FLIP_JUMP) {
                ActionCtrl_SetMode(self, ACTION_STATE_FLIP_BODY_SLAM_START);
                self->motionXKeepSpeed = blocked;
                self->motionXPending = 1;
                self->motionX = blocked;
                self->motionYKeepSpeed = blocked;
                self->motionYPending = 1;
                self->motionY = 0x16;
                ActionCtrl_StateFlipBodySlamStart(self);
                self->unk_2A = blocked;
                return;
            }
            if (prev == ACTION_STATE_AIRBORNE_JUMP) {
                ActionCtrl_SetMode(self, ACTION_STATE_BODY_SLAM_START);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x19);
                self->motionXKeepSpeed = blocked;
                self->motionXPending = 1;
                self->motionX = blocked;
                self->motionYKeepSpeed = blocked;
                self->motionYPending = 1;
                self->motionY = 0x15;
            }
        }
    }
    if (self->base.state == ACTION_STATE_AIRBORNE_JUMP || self->base.state == ACTION_STATE_AIRBORNE_FLIP_JUMP ||
        self->base.state == ACTION_STATE_AIRBORNE_HIGH_JUMP || self->base.state == ACTION_STATE_AIR_SPIN ||
        self->base.state == ACTION_STATE_AIRBORNE_FALL) {
        if (KeyInput_GetDpadDirection() <= KEY_DIR_DOWN) {
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        } else {
            if (self->motionX == 0x1B || self->motionX == 0x1C) {
                self->motionXKeepSpeed = 1; self->motionXPending = 1; self->motionX = 0x1C;
            } else if (self->base.state == ACTION_STATE_AIR_SPIN) {
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 7;
            } else if (self->frame != 0) {
                if (self->motionX != 0xD) {
                    self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0xD;
                }
            } else {
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 7;
            }
        }
        if (gPlayer->slippery)
            self->motionXKeepSpeed = 1;
    }
}

void ActionCtrl_Update(struct action_ctrl *self, struct moving_sprite *unused)
{
    u32 in = gKeys.all;
    struct player *p;
    (void)unused;

    if (self->slamBlocked != 0) {
        u16 held = in & R_BUTTON;
        if (held == 0)
            self->slamBlocked = held;
    }
    if (self->prevSlippery != self->part->slippery)
        ActionCtrl_UpdateSkidAnim(self);
    self->prevSlippery = self->part->slippery;

    p = self->part;
    s32 y = p->base.y;

    if (gLevelLayers && gLevelLayers->layer0 && y > INT_TO_Q8(gLevelLayers->layer0->heightPx) - INT_TO_Q8(20)) {
        p->base.f.flags &= ~ENTITY_FLAG_COLLIDES;

        if (p->slippery == 0)
            p->base.speedX = 0;
        p->base.rampX.start = 0;
        p->base.rampX.step = 0;
        p->base.rampX.target = 0;

        if (p->base.y > INT_TO_Q8(gLevelLayers->layer0->heightPx) + INT_TO_Q8(20)) {
            p->deadline = 0;
            LevelState_SetMaskLevel(MASK_LEVEL_NONE);
            ActionCtrl_HandleEvent(self, 0, EVENT_HIT, 0);
        }
    }
    if (self->spinCooldown)
        self->spinCooldown--;
    if (self->bumpTimer != 0) {
        s32 count = self->part->base.listCount;

        if (count <= 1) {
            u8 left = --self->bumpTimer;

            if (left == 0) {
                if (self->motionX == 0) {
                    u8 entry = self->bumpedMotionX;

                    self->motionXKeepSpeed = left;
                    self->motionXPending = 1;
                    self->motionX = entry;
                    self->bumpedMotionX = left;
                }
                gPlayer->bumped = left;
            }
        }
    }

    if (self->base.state < 42)
        sActionCtrlStateFuncs[self->base.state](self);

    self->part->base.hitAxes &= PART_DIR_DOWN;
    if (self->part->base.hitAxes == PART_DIR_DOWN && (self->motionY == 4 || self->motionY == 5)) {
        self->motionYKeepSpeed = 0;
        self->motionYPending = 1;
        self->motionY = 0;
    }
    ActionCtrl_ApplyMotion(self);

    p = self->part;
    u32 top = p->base.f.flags >> ENTITY_BIT_COLLIDES;

    if (top == 0) {
        if (p->slippery == 0)
            p->base.speedX = top;
        p->base.rampX.start = top;
        p->base.rampX.step = top;
        p->base.rampX.target = top;
    }
    switch (self->base.state) {
    case ACTION_STATE_SPIN:
    case ACTION_STATE_AIR_SPIN:
    case ACTION_STATE_TORNADO_SPIN:
    case ACTION_STATE_HANG_SPIN:
        p->kind = EVENT_ATTACK_SPIN;
        break;
    case ACTION_STATE_SLIDE:
        p->kind = EVENT_ATTACK_SLIDE;
        break;
    case ACTION_STATE_AIRBORNE_BODY_SLAM:
        p->kind = EVENT_ATTACK_BODY_SLAM;
        break;
    case ACTION_STATE_AIRBORNE_SUPER_BODY_SLAM:
        p->kind = EVENT_ATTACK_SUPER_BODY_SLAM;
        break;
    default:
        p->kind = EVENT_HIT;
        break;
    }
}
