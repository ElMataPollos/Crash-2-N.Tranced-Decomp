#include "game/crash/action_ctrl.h"
#include "game/entities/sprite_obj.h"
#include "game/crash/player.h"
#include "game/level/level_state.h"
#include "engine/sys/system.h"
#include "engine/gfx/gfx.h"
#include "globals.h"

/* ActionCtrl: Reset, Event Handler, Hurt/Kill, Skidding, Facing */

void ActionCtrl_Reset(struct action_ctrl *self)
{
    self->turboRun = 0;
    self->base.state = ACTION_STATE_IDLE;
    self->bumpedMotionX = 0;
    self->motionX = 0;
    self->motionY = 0;
    self->motionXPending = 1;
    self->motionYPending = 1;
    self->unk_14 = 0;
    self->part = 0;
    self->spinCooldown = 0;
    self->unk_2A = 0;
    self->dpadLockTimer = 0;
    self->bumpTimer = 0;
    self->frame = 0;
    self->frames = 0;
    self->idleFidget = 0;
    self->slamBlocked = 0;
}

static inline void SetHanging(struct player *p, s32 hanging)
{
    p->hanging = hanging;
}

static inline void SetBumped(struct player *p, s32 bumped)
{
    p->bumped = bumped;
}

static inline void SetSpeedY(struct player *p, s32 speed, s32 step, s32 target)
{
    p->base.speedY = speed;
    p->base.rampY.start = speed;
    p->base.rampY.step = step;
    p->base.rampY.target = target;
}

void ActionCtrl_HandleEvent(struct action_ctrl *self, s32 from, s32 event, s32 arg)
{
    s32 m;
    u8 *f;
    (void)from;

    if (self->base.state == ACTION_STATE_DYING)
        return;

    switch (event) {
    case EVENT_HANG_GRAB:
        {
            const struct sprite_point *fromPt = Sprite_GetFrameAnchor((struct sprite *)self->part);
            const struct sprite_point *toPt;

            SetHanging(self->part, 1);
            ActionCtrl_SetModeAnim(self, ACTION_STATE_HANG_GRAB, 0x1D, 0, 0);
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
            self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
            toPt = Sprite_GetFrameAnchor((struct sprite *)self->part);

            s32 d = toPt->y - fromPt->y;
            s32 y = self->part->base.y;

            self->part->base.y = y - INT_TO_Q8(d);
        }
        break;
    case EVENT_HANG_RELEASE:
        self->part->hanging = 0;
        ActionCtrl_SetModeAnim(self, ACTION_STATE_AIRBORNE_FALL, 0x1B, CTRL_KEEP, CTRL_KEEP);
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 4;
        break;
    case EVENT_BUMP:
        if (self->base.state == ACTION_STATE_IDLE) {
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
            self->bumpedMotionX = 0;
            self->part->base.hitAxes |= arg;
            self->part->base.speedX = 0;
            break;
        }
        m = arg & 3;

        if (m == 2) {
            if (self->motionX != 0 && (s8)(gPlayer->base.mirror << 3) < 0) {
                self->bumpedMotionX = self->motionX;
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
                self->part->base.speedX = 0;
            }
        } else if (m == 1) {
            if (self->motionX != 0 && !((u32)(gPlayer->base.mirror << 27) >> 31)) {
                self->bumpedMotionX = self->motionX;
                self->motionXKeepSpeed = 0; self->motionXPending = m; self->motionX = 0;
                self->part->base.speedX = 0;
            }
        } else {
            goto check_slide;
        }

        if (self->base.state == ACTION_STATE_SLIDE)
            m = 0;
        self->bumpTimer = 3;
        SetBumped(self->part, 1);
    check_slide:
        if (self->base.state == ACTION_STATE_SLIDE && gPlayer->base.frame != 0) {
            struct player *pl = gPlayer;

            self->frame = self->frames;
            self->bumpTimer = 0;
            pl->base.frame = pl->base.bank->anims[pl->base.tag].frameCount - 1;
            break;
        }
        self->part->base.hitAxes |= arg;
        self->part->base.speedX = 0;
        break;
    case EVENT_BOUNCE:
        {
            u32 in = gKeys.all;

            if (INPUT_HELD(in) & R_BUTTON)
                self->slamBlocked = 1;
            if (INPUT_HELD(in) & A_BUTTON) {
                ActionCtrl_SetModeAnim(self, ACTION_STATE_JUMP, 0x13, CTRL_KEEP, CTRL_KEEP);
                self->part->base.speedY = 0;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x10;
            } else {
                ActionCtrl_SetModeAnim(self, ACTION_STATE_JUMP, 0x13, CTRL_KEEP, CTRL_KEEP);
                self->part->base.speedY = 0;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x0F;
            }
        }
        self->frame = 0;
        break;
    case EVENT_BOUNCE_HIGH:
        {
            u32 in = gKeys.all;

            if (INPUT_HELD(in) & R_BUTTON)
                self->slamBlocked = 1;
            if (INPUT_HELD(in) & A_BUTTON) {
                ActionCtrl_SetModeAnim(self, ACTION_STATE_JUMP, 0x13, CTRL_KEEP, CTRL_KEEP);
                self->part->base.speedY = 0;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x12;
            } else {
                ActionCtrl_SetModeAnim(self, ACTION_STATE_JUMP, 0x13, CTRL_KEEP, CTRL_KEEP);
                self->part->base.speedY = 0;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x11;
            }
        }
        self->frame = 0;
        break;
    case EVENT_LAUNCH_PAD:
        {
            u32 in = gKeys.all;

            Audio_PlaySfx(SFX_SPIN, 0x100);
            if (INPUT_HELD(in) & A_BUTTON) {
                ActionCtrl_SetModeAnim(self, ACTION_STATE_AIR_SPIN, 0x10, 0, 0x18);
                self->tornadoTurn = 0;
                self->tornadoFallQueued = 0;
                self->tornadoUnwinding = 0;
                self->charge = 3;
                self->part->base.speedY = 0;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x14;
            } else {
                ActionCtrl_SetModeAnim(self, ACTION_STATE_AIR_SPIN, 0x10, 0, 0x18);
                self->tornadoTurn = 0;
                self->tornadoFallQueued = 0;
                self->tornadoUnwinding = 0;
                self->charge = 3;
                self->part->base.speedY = 0;
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x13;
            }
            ActionCtrl_ApplyMotion(self);
        }
        self->frame = 0;
        break;
    case EVENT_WARP_BONUS_ROUND:
        Audio_FadeOutMusic(0);
        /* fallthrough */
    case EVENT_WARP_GEM_PATH:
    case EVENT_WARP_EXIT:
        Audio_PlaySfx(SFX_WARP, 0x100);
        f = (u8 *)&gPlayer->base.f.flags;

        *f &= ~ENTITY_FLAG_COLLIDES;
        ActionCtrl_SetModeAnim(self, ACTION_STATE_WARP_OUT, 0x24, CTRL_KEEP, CTRL_KEEP);
        PaletteCache_LoadSlot(self->part->base.palette, self->part->base.bank->anims[self->part->base.tag].paletteId);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
        break;
    case EVENT_HIT_FIRE:
        ActionCtrl_KillPlayer(self, 0x2E);
        break;
    case EVENT_HIT_ELECTRIC:
        ActionCtrl_KillPlayer(self, 0x2C);
        break;
    case EVENT_HIT_FROG:
        ActionCtrl_KillPlayer(self, 0x2B);
        break;
    case EVENT_HIT_DART:
        ActionCtrl_KillPlayer(self, 0x2F);
        break;
    case EVENT_HIT_CORTEX_SHOT:
        ActionCtrl_KillPlayer(self, 0x2D);
        break;
    case EVENT_HIT:
    case EVENT_HIT_EXPLOSION:
    case EVENT_HIT_BITE:
        {
            struct player *p;
            s32 z;

            ActionCtrl_KillPlayer(self, 0x1C);
            p = self->part;
            z = 0;
            if (p->slippery == 0)
                p->base.speedX = z;
            p->base.rampX.start = z;
            p->base.rampX.step = z;
            p->base.rampX.target = z;
            SetSpeedY(self->part, -INT_TO_Q8(1), 0, -INT_TO_Q8(1));
            gCamera.mode = CAMERA_MODE_STILL;
        }
        break;
    case EVENT_HIT_CRUSH:
        ActionCtrl_KillPlayer(self, 0x2A);
        break;
    case EVENT_MASK_HIT:
        if ((gPlayer->base.hitAxes & PART_DIR_DOWN) && Player_HasRoomForAnim(self->part, 0xB) == 1) {
            self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
            self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
            ActionCtrl_StartMaskHitJump(self);
        }
        break;
    }
}

void ActionCtrl_KillPlayer(struct action_ctrl *self, s32 anim)
{
    Audio_PlaySfx(SFX_PLAYER_HURT, 0x100);
    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, anim);
    ActionCtrl_SetMode(self, ACTION_STATE_DYING);
    self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
    self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
    ActionCtrl_ApplyMotion(self);
    self->part->slippery = 0;
    self->part->pushLeft = 0;
    self->part->pushRight = 0;
    self->part->base.f.b.collides = 0;
    self->part->base.f.b.vulnerable = 0;
    self->part->dead = 1;
    LevelState_LoseLife();
    PaletteCache_LoadSlot(self->part->base.palette, self->part->base.bank->anims[self->part->base.tag].paletteId);
}

void ActionCtrl_UpdateSkidAnim(struct action_ctrl *self)
{
    struct player *player = gPlayer;
    s32 slippery = player->slippery;

    if (slippery) {
        u8 *tagp = &player->base.tag;
        s32 tag = *tagp;
        u8 tagCopy = tag;

        if (tag == 0x12)
            goto idle;
        if (tag > 0x12)
            goto above;
        if (tag == 0xD)
            goto run;
        return;
    above:
        if (tagCopy == 0x18)
            goto run;
        return;
    idle:
        if (player->base.speedX == 0)
            return;
        *tagp = 0x25;
        goto restart;
    run:
        player = gPlayer;
        tag = 0x26;
        player->base.tag = tag;
    restart:
        player->base.stepTimer = 0;
        player->base.frame = 0;
        player->base.f.b.animDone = 0;
    } else {
        s32 tag = player->base.tag;

        if (tag == 0x25 || tag == 0x26) {
            Audio_StopSfx(SFX_SKID);
            ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, slippery);
        }
    }
}

static inline void FaceLeft(struct action_ctrl *ctrl, struct player *p, s32 turboRun)
{
    p->base.mirrorFlags.mirrorX = 0;
    ctrl->motionXPending = 1;
    ctrl->turboRun = turboRun;
}

static inline void FaceRight(struct action_ctrl *ctrl, struct player *p, s32 pending)
{
    u8 *mirror = &p->base.mirror;
    s32 m = ~0x10;

    m &= *mirror;
    m |= 0x10;
    *mirror = m;
    ctrl->motionXPending = pending;
    ctrl->turboRun = 0;
}

s32 ActionCtrl_UpdateFacing(struct action_ctrl *self)
{
    s32 dir = KeyInput_GetDpadDirection();
    s32 turned = 0;

    switch (self->base.state) {
    case ACTION_STATE_IDLE:
    case ACTION_STATE_RUN:
    case ACTION_STATE_TURBO_RUN:
    case ACTION_STATE_JUMP:
    case ACTION_STATE_AIRBORNE_JUMP:
    case ACTION_STATE_AIRBORNE_FLIP_JUMP:
    case ACTION_STATE_AIRBORNE_HIGH_JUMP:
    case ACTION_STATE_SPIN:
    case ACTION_STATE_AIR_SPIN:
    case ACTION_STATE_TORNADO_SPIN:
    case ACTION_STATE_CRAWL:
    case ACTION_STATE_AIRBORNE_FALL:
    case ACTION_STATE_HANG:
    case ACTION_STATE_HANG_SPIN:
    case ACTION_STATE_HANG_MOVE_START:
    case ACTION_STATE_HANG_MOVE:
        break;
    default:
        goto done;
    }
    self->part->base.mirrorFlags.mirrorY = 0;
    if (self->part->base.mirrorBits.flipX < 0 &&
        (dir == KEY_DIR_RIGHT || dir == KEY_DIR_UP_RIGHT || dir == KEY_DIR_DOWN_RIGHT)) {
        FaceLeft(self, self->part, 0);
    } else if ((s32)(self->part->base.mirror << 27) >= 0 &&
               (dir == KEY_DIR_LEFT || dir == KEY_DIR_UP_LEFT || dir == KEY_DIR_DOWN_LEFT)) {
        FaceRight(self, self->part, 1);
    } else {
        goto done;
    }
    turned = 1;
done:
    return turned;
}
