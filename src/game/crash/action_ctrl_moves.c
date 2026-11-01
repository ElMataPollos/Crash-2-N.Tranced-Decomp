#include "game/crash/action_ctrl.h"
#include "game/entities/sprite_obj.h"
#include "game/crash/player.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"
#include "engine/sys/system.h"
#include "globals.h"

/* ActionCtrl: Movimientos especiales, giros tornado, colgado de rejas y shockwaves */

void ActionCtrl_StateLeftGround(struct action_ctrl *self)
{
    u8 hit;

    if ((hit = self->part->base.hitAxes & PART_DIR_DOWN) != 0) {
        u8 tag;
        u8 z = 0;

        self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
        self->slamBlocked = z;

        tag = self->part->base.tag;
        switch (tag) {
        case 0xD:
        case 0x18:
            if (tag == 0xD) {
                if (self->turboRun) {
                    self->frame = 0;
                    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x18);
                    ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
                    self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x1B;
                } else {
                    self->frame = 0;
                    ActionCtrl_SetMode(self, ACTION_STATE_RUN);
                    if (self->motionX != 1) {
                        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 1;
                    }
                }
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
            } else if (tag == 0x18) {
                ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
                self->turboRun = 1;
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x1B;
            }
            break;
        default:
            if (self->base.state == ACTION_STATE_AIR_SPIN) {
                if (gKeys.all & DPAD_SIDEWAYS) {
                    self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 1;
                } else {
                    self->motionXKeepSpeed = z; self->motionXPending = 1; self->motionX = z;
                }
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
                ActionCtrl_SetMode(self, ACTION_STATE_SPIN);
            } else {
                ActionCtrl_SetMode(self, ACTION_STATE_IDLE);
                self->motionYKeepSpeed = z; self->motionYPending = 1; self->motionY = 0;
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
            }
            break;
        }
        return;
    }

    u32 in = gKeys.all;
    u16 p = INPUT_PRESSED(in);
    s32 fire = p & 1;

    if (fire) {
        ActionCtrl_SetMode(self, ACTION_STATE_JUMP);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x13);
        self->frame = hit;
        self->motionYKeepSpeed = hit; self->motionYPending = 1; self->motionY = 7;
    } else {
        s32 t = 2;
        u16 alt = t & p;

        if (alt) {
            self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
            self->slamBlocked = fire;
            if (gKeys.all & DPAD_SIDEWAYS) {
                self->motionXKeepSpeed = fire; self->motionXPending = 1; self->motionX = 1;
            } else {
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
            }
            if ((u32)(self->base.state - ACTION_STATE_SPIN) > 1)
                ActionCtrl_StartSpin(self);
            else
                ActionCtrl_SetMode(self, ACTION_STATE_SPIN);
        } else if (INPUT_HELD(in) & R_BUTTON) {
            self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
            self->slamBlocked = alt;
            ActionCtrl_SetMode(self, ACTION_STATE_CROUCH_DOWN);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 3);
            self->frames = alt;
            self->motionXKeepSpeed = alt; self->motionXPending = 1; self->motionX = alt;
        }
    }

    u8 dir = KeyInput_GetDpadDirection();
    if (dir == 0) {
        self->motionXKeepSpeed = dir; self->motionXPending = 1; self->motionX = dir;
    }
}

void ActionCtrl_StateDying(struct action_ctrl *self)
{
    struct player *p = self->part;

    if (p->base.tag == 0x2F && p->base.frame == 3 && p->base.stepTimer == 0)
        Audio_PlaySfx(SFX_UNKNOWN_2E, 0x100);
    p = self->part;
    if (p->base.f.b.animDone)
        p->base.f.b.dead = 1;
}

void ActionCtrl_StateWarpIn(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone) {
        gPlayer->base.f.b.collides = 1;
        ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, 0);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
        PaletteCache_LoadSlot(self->part->base.palette, self->part->base.bank->anims[self->part->base.tag].paletteId);
    }
}

void ActionCtrl_ReleaseHang(struct action_ctrl *self)
{
    struct player *p;

    self->part->hanging = 0;
    self->part->base.y += INT_TO_Q8(6);
    ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1B);
    p = self->part;
    p->base.frame = p->base.bank->anims[p->base.tag].frameCount - 1;
    self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 4;
}

void ActionCtrl_StateHang(struct action_ctrl *self)
{
    u8 dir = KeyInput_GetDpadDirection();
    u32 in = gKeys.all;

    if (dir != 0) {
        switch (dir) {
        case 3 ... 8:
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x20;
            ActionCtrl_SetMode(self, ACTION_STATE_HANG_MOVE_START);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x20);
            break;
        }
    }
    if (INPUT_PRESSED(in) & A_BUTTON) {
        Audio_PlaySfx(SFX_JUMP, 0x100);
        ActionCtrl_ReleaseHang(self);
        return;
    }
    if (INPUT_PRESSED(in) & B_BUTTON) {
        ActionCtrl_StartHangSpin(self);
        ActionCtrl_UpdateFacing(self);
    } else {
        ActionCtrl_UpdateFacing(self);
    }
}

void ActionCtrl_StateUnusedHang(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    s32 fire = INPUT_PRESSED(in) & A_BUTTON;

    if (fire) {
        Audio_PlaySfx(SFX_JUMP, 0x100);
        ActionCtrl_ReleaseHang(self);
        return;
    }
    if (INPUT_PRESSED(in) & B_BUTTON) {
        ActionCtrl_StartHangSpin(self);
        ActionCtrl_UpdateFacing(self);
        self->motionXKeepSpeed = fire; self->motionXPending = 1; self->motionX = fire;
    }
}

void ActionCtrl_StateHangMoveStart(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    s32 v = INPUT_PRESSED(in) & A_BUTTON;

    if (v) {
        Audio_PlaySfx(SFX_JUMP, 0x100);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        ActionCtrl_ReleaseHang(self);
        return;
    }
    if (INPUT_PRESSED(in) & B_BUTTON) {
        ActionCtrl_StartHangSpin(self);
        ActionCtrl_UpdateFacing(self);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        return;
    }
    v = KeyInput_GetDpadDirection();
    if (v == 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_HANG_STOP);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x22);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        return;
    }

    u8 cur = self->motionX;
    if (cur == 0) {
        switch (v) {
        case 3 ... 8:
            self->motionXKeepSpeed = cur; self->motionXPending = 1; self->motionX = 0x20;
            break;
        }
    }
    if (self->part->base.f.b.animDone) {
        struct player *p;
        s32 zero = 0;
        s32 frame;
        s32 count;

        ActionCtrl_SetMode(self, ACTION_STATE_HANG_MOVE);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x21);
        self->frame = zero;
        p = self->part;
        frame = 5;
        count = p->base.bank->anims[p->base.tag].frameCount;
        CLAMP_INDEX(frame, count);
        p->base.frame = frame;
        self->motionXKeepSpeed = zero; self->motionXPending = 1; self->motionX = 0x20;
    }
    ActionCtrl_UpdateFacing(self);
}

void ActionCtrl_StateHangMove(struct action_ctrl *self)
{
    u8 dir = KeyInput_GetDpadDirection();
    u32 in = gKeys.all;
    struct player *p = self->part;
    s32 fire;
    u16 alt;

    if (p->base.f.b.animDone) {
        p->base.stepTimer = 0;
        p->base.frame = 0;
        p->base.f.b.animDone = 0;
    }
    fire = INPUT_PRESSED(in) & A_BUTTON;
    if (fire) {
        Audio_PlaySfx(SFX_JUMP, 0x100);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        ActionCtrl_ReleaseHang(self);
        return;
    }
    alt = INPUT_PRESSED(in) & B_BUTTON;
    if (alt) {
        ActionCtrl_StartHangSpin(self);
        ActionCtrl_UpdateFacing(self);
        self->motionXKeepSpeed = fire; self->motionXPending = 1; self->motionX = fire;
        return;
    }
    if (dir == 0) {
        if (++self->frame > 3) {
            s32 f;

            self->frame = alt;
            f = self->part->base.frame;
            if (f == 0 || f > 9) {
                ActionCtrl_SetMode(self, ACTION_STATE_HANG_STOP);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x22);
            } else if (f <= 4) {
                ActionCtrl_SetMode(self, ACTION_STATE_HANG_STOP);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x23);
            }
            self->motionXKeepSpeed = alt; self->motionXPending = 1; self->motionX = alt;
        }
    } else {
        self->frame = alt;
        self->motionXKeepSpeed = alt; self->motionXPending = 1; self->motionX = 0x20;
    }
    if ((u8)ActionCtrl_UpdateFacing(self)) {
        const struct sprite_point *info = Sprite_GetFrameAnchor((struct sprite *)self->part);
        s32 x = Q8_TO_INT(self->part->base.x);
        s32 y = self->part->base.y;

        if ((s8)(self->part->base.mirror << 3) < 0)
            x += info->x;
        else
            x -= info->x;
        self->part->base.x = INT_TO_Q8(x);
        self->part->base.y = y;
    }
}

void ActionCtrl_StateHangStop(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    s32 fire = INPUT_PRESSED(in) & A_BUTTON;
    u16 alt;

    if (fire) {
        Audio_PlaySfx(SFX_JUMP, 0x100);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        ActionCtrl_ReleaseHang(self);
        return;
    }
    alt = INPUT_PRESSED(in) & B_BUTTON;
    if (alt) {
        ActionCtrl_StartHangSpin(self);
        ActionCtrl_UpdateFacing(self);
        self->motionXKeepSpeed = fire; self->motionXPending = 1; self->motionX = fire;
        return;
    }
    if (self->part->base.f.b.animDone) {
        ActionCtrl_SetMode(self, ACTION_STATE_HANG);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1F);
        self->frame = alt;
        self->frames = alt;
    }
}

void ActionCtrl_DoSuperBodySlamShockwave(struct action_ctrl *self)
{
    struct player *p = self->part;
    s32 range = 0x40;
    s32 px = Q8_TO_INT(p->base.x);
    s32 py = Q8_TO_INT(p->base.y);
    s32 i = 0;

    Crate_BreakInArea(px, py, 0x40, 0x12);
    while (i < gCollidableList.count) {
        struct moving_sprite *other = (struct moving_sprite *)gCollidableList.items[i];
        if (other && other->classId > 4) {
            s32 dx = ABS(Q8_TO_INT(other->x) - px);
            s32 dy = ABS(Q8_TO_INT(other->y) - py);
            if (dx + dy <= range && ((other->f.flags >> ENTITY_BIT_VULNERABLE) & 1) != 0 && dy <= 0x11)
                other->f.vtable->HandleEvent(other, 0, EVENT_ATTACK_SUPER_BODY_SLAM, 0);
        }
        i++;
    }
}

void ActionCtrl_StartTornadoSpin(struct action_ctrl *self, s32 turnState, s32 endState)
{
    if (self->tornadoUnwinding == 0) {
        s32 idx = 0x17;
        s32 zero = 0;
        s32 wait = 0x14;

        self->tornadoVariant = 0;
        if (self->tornadoTurn == 1) {
            idx = 0x28;
            self->tornadoVariant = 1;
        } else if (self->tornadoTurn == 2) {
            idx = 0x27;
            self->tornadoVariant = 2;
        }
        ActionCtrl_SetMode(self, turnState);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, idx);
        self->frame = zero;
        self->frames = wait;
        Audio_PlaySfx(self->tornadoVariant + SFX_TORNADO_SPIN, 0x100);
        if (++self->tornadoTurn >= self->charge) {
            self->tornadoUnwinding = 1;
            if (self->tornadoTurn > 1)
                self->tornadoTurn = 1;
            else
                self->tornadoTurn = zero;
        }
    } else {
        if (self->tornadoTurn > 0xF0) {
            s32 idx = 0x17;
            s32 zero = 0;
            s32 wait = 0x14;

            self->tornadoVariant = 0;
            if (self->tornadoTurn == 1) {
                idx = 0x28;
                self->tornadoVariant = 1;
            } else if (self->tornadoTurn == 2) {
                idx = 0x27;
                self->tornadoVariant = 2;
            }
            ActionCtrl_SetMode(self, turnState);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, idx);
            self->frame = zero;
            self->frames = wait;
            Audio_PlaySfx(self->tornadoVariant + SFX_TORNADO_SPIN, 0x100);
        } else {
            self->tornadoVariant = 0;
            self->charge = 0;
            ActionCtrl_SetMode(self, endState);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x10);
            self->frame = 0;
            self->frames = 0x18;
            Audio_PlaySfx(SFX_SPIN, 0x100);
            self->spinCooldown = 0x63;
        }
        self->tornadoTurn--;
    }
    self->tornadoFallQueued = 0;
}

void ActionCtrl_StartTornadoFall(struct action_ctrl *self)
{
    if (self->tornadoFallQueued != 0)
        return;
    self->tornadoFallQueued = 1;
    switch (self->tornadoTurn) {
    case 0:
    case 1:
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x18;
        break;
    case 2:
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x19;
        break;
    case 3:
    case 4:
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0x1A;
        break;
    }
    self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
    self->slamBlocked = 0;
}

void ActionCtrl_EndSpin(struct action_ctrl *self, u8 mode, s32 flags)
{
    self->spinCooldown = 0xC;
    switch (mode) {
    case KEY_DIR_LEFT:
    case KEY_DIR_RIGHT:
        {
            u16 turbo = flags & L_BUTTON;

            if (turbo && LevelState_HasTurboRun()) {
                self->turboRun = 1;
                ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x18);
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x1B;
            } else {
                ActionCtrl_StartRun(self);
            }
        }
        break;
    default:
        ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, 0);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
        break;
    }
}

void ActionCtrl_SteerSpin(struct action_ctrl *self, u8 mode)
{
    if (self->motionX == 0 && self->bumpTimer == 0) {
        switch (mode) {
        case KEY_DIR_LEFT:
        case KEY_DIR_RIGHT:
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x17;
            break;
        }
    }
    if (mode <= KEY_DIR_DOWN) {
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
    }
    ActionCtrl_UpdateFacing(self);
}

void ActionCtrl_StartSpin(struct action_ctrl *self)
{
    if (self->spinCooldown == 0) {
        Audio_PlaySfx(SFX_SPIN, 0x100);
        self->frame = 0;
        self->frames = 0x18;
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x10);
        ActionCtrl_SetMode(self, ACTION_STATE_SPIN);
        self->tornadoVariant = 0;
        self->charge = 0;
        self->tornadoTurn = 0;
        self->tornadoFallQueued = 0;
        self->tornadoUnwinding = 0;
    }
}

void ActionCtrl_StartHangSpin(struct action_ctrl *self)
{
    if (self->spinCooldown == 0) {
        Audio_PlaySfx(SFX_SPIN, 0x100);
        self->frame = 0;
        self->frames = 0x18;
        self->tornadoVariant = 0;
        self->charge = 0;
        self->tornadoTurn = 0;
        self->tornadoFallQueued = 0;
        self->tornadoUnwinding = 0;
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1E);
        ActionCtrl_SetMode(self, ACTION_STATE_HANG_SPIN);
    }
}

void ActionCtrl_StartRun(struct action_ctrl *self)
{
    if (self->turboRun != 0) {
        self->frame = 0;
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x18);
        ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x1B;
        if (self->part->slippery != 0)
            self->motionXKeepSpeed = 1;
    } else {
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xD);
        self->frame = 0;
        ActionCtrl_SetMode(self, ACTION_STATE_RUN);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 1;
        if (self->part->slippery != 0)
            self->motionXKeepSpeed = 1;
    }
}

void ActionCtrl_StartHighJump(struct action_ctrl *self)
{
    ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_HIGH_JUMP);
    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xB);
    self->frame = 0;
    self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0xB;
    self->part->base.hitAxes = 0;
}

void ActionCtrl_StartMaskHitJump(struct action_ctrl *self)
{
    ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_HIGH_JUMP);
    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xB);
    self->frame = 0;
    self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 7;
    self->part->base.hitAxes = 0;
}

void ActionCtrl_StateUnusedHangRelease(struct action_ctrl *self)
{
    ActionCtrl_ReleaseHang(self);
}

void ActionCtrl_StateUnusedHangGrab(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_HANG);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1F);
        self->frame = 0;
        self->frames = 0;
    }
}

void ActionCtrl_StateHangSpin(struct action_ctrl *self)
{
    self->frame += 1;
    if (self->frame >= self->frames || self->part->base.f.b.animDone != 0) {
        self->spinCooldown = 0xC;
        ActionCtrl_SetMode(self, ACTION_STATE_HANG);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1F);
        self->frame = 0;
        self->frames = 0;
    }
    ActionCtrl_UpdateFacing(self);
}

void ActionCtrl_StateHangGrab(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_HANG);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1F);
        self->frame = 0;
        self->frames = 0;
    }
}

void ActionCtrl_StateWarpOut(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        gPlayer->base.f.flags |= ENTITY_FLAG_COLLIDES;
        LevelProgress_RequestRoomExit();
    }
}

void ActionCtrl_StateCrawlStop(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_CROUCH);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 4);
    }
}

void ActionCtrl_StateBodySlamStart(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        if (LevelState_HasSuperBodySlam()) {
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_SUPER_BODY_SLAM);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 7);
        } else {
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_BODY_SLAM);
        }
    }
}
