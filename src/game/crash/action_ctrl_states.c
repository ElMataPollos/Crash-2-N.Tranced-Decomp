#include "game/crash/action_ctrl.h"
#include "game/entities/sprite_obj.h"
#include "game/crash/player.h"
#include "game/level/level_state.h"
#include "game/level/entity_spawner.h"
#include "engine/sys/system.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* ActionCtrl: Estados primarios de animación y física en suelo y aire */

u8 ActionCtrl_CheckLeftGround(struct action_ctrl *self)
{
    if ((self->part->base.hitAxes & PART_DIR_DOWN) == 0) {
        if (self->part->base.probeTries > 2) {
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1B);
        } else {
            ActionCtrl_SetMode(self, ACTION_STATE_LEFT_GROUND);
        }
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 4;
        return 1;
    }
    return 0;
}

void ActionCtrl_ApplyMotion(struct action_ctrl *self)
{
    struct speed_ramp rec;
    struct player *p = gPlayer;

    if (p->pushLeft == 0 && p->pushRight == 0)
        goto skip;

    if (self->part->base.hitAxes == PART_DIR_DOWN) {
        if (p->pushLeft)
            p->base.x -= INT_TO_Q8(1);
        else if (p->pushRight)
            p->base.x += INT_TO_Q8(1);
        MovingSprite_SetPrevPos((struct moving_sprite *)gPlayer, gPlayer->base.x, gPlayer->base.y);
    }
skip:
    if (self->base.state == ACTION_STATE_IDLE) {
        struct player *pl = gPlayer;

        if (pl->base.speedX == 0 && pl->base.bank->animCount != 0x12 && self->idleFidget == 0) {
            Audio_StopSfx(SFX_SKID);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)gPlayer, 0x12);
        }
    }
    if (self->base.state == ACTION_STATE_IDLE || self->base.state == ACTION_STATE_CROUCH) {
        struct player *pl = gPlayer;

        if (pl->base.speedX != 0 && pl->slippery == 0) {
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        }
    }

    u8 pending = self->motionXPending;
    if (pending == 1) {
        struct player *q = gPlayer;

        rec = gCtrlMotionRecords[self->base.animSet->entries[self->motionX][0]];
        if (q->slippery && self->part->base.hitAxes == PART_DIR_DOWN && q->base.speedX != 0) {
            self->motionXKeepSpeed = pending;
            rec.target = FixedMul(rec.target, 0x180);
            rec.step /= 2;
        }
        if (self->motionX == 0x1E) {
            self->motionXKeepSpeed = 0;
            if (gPlayer->slippery) {
                rec.step = FixedMul(rec.step, 0x200);
                rec.start = FixedMul(rec.start, 0x180);
            }
        }
        if (self->motionXKeepSpeed)
            Ctrl_SetTargetMotionX((struct moving_sprite *)self->part, &rec.start);
        else
            Ctrl_StartTargetMotionX((struct moving_sprite *)self->part, &rec.start);
        self->motionXPending = 0;
    }
    if (self->motionYPending == 1) {
        rec = gCtrlMotionRecords[self->base.animSet->entries[self->motionY][1]];
        if (self->motionYKeepSpeed)
            Ctrl_SetTargetMotionY((struct moving_sprite *)self->part, &rec);
        else
            Ctrl_StartTargetMotionY((struct moving_sprite *)self->part, &rec);
        self->motionYPending = 0;
    }
}

void ActionCtrl_StateIdle(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 dir = KeyInput_GetDpadDirection();
    s32 count;
    struct player *p;

    if (self->dpadLockTimer != 0) {
        self->dpadLockTimer--;
        if (dir == KEY_DIR_NONE)
            self->dpadLockTimer = dir;
    }
    p = self->part;
    if (p->base.f.b.animDone) {
        ActionCtrl_SetTargetAnim((struct moving_sprite *)p, 0x12);
        self->idleFidget = 0;
    }
    count = ++self->frames;
    p = self->part;
    if (p->base.tag == 0x12 && p->base.frame == 0) {
        if (count > 0x708) {
            ActionCtrl_SetTargetAnim((struct moving_sprite *)p, 0x1A);
            self->frames = 0;
        } else if (count >= 0x49D && count <= 0x4C3) {
            ActionCtrl_SetTargetAnim((struct moving_sprite *)p, 5);
            self->frames = 0x4C4;
        } else if (count >= 0x1E1 && count <= 0x207) {
            ActionCtrl_SetTargetAnim((struct moving_sprite *)p, 0xE);
            self->frames = 0x208;
        } else {
            goto skip_fidget;
        }
        self->idleFidget = 1;
    }
skip_fidget:
    {
        u8 left = ActionCtrl_CheckLeftGround(self);
        u16 held;

        if (left)
            return;
        if (INPUT_PRESSED(in) & A_BUTTON) {
            Audio_PlaySfx(SFX_JUMP, 0x100);
            ActionCtrl_SetMode(self, ACTION_STATE_JUMP);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x13);
            self->frame = left;
            self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 7;
        } else {
            u16 alt = INPUT_PRESSED(in) & B_BUTTON;

            if (alt) {
                ActionCtrl_StartSpin(self);
            } else {
                if ((held = INPUT_HELD(in) & R_BUTTON) == 0)
                    goto other;
                ActionCtrl_SetMode(self, ACTION_STATE_CROUCH_DOWN);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 3);
                self->frames = alt;
            }
        }
        ActionCtrl_UpdateFacing(self);
        return;
    other:
        self->turboRun = held;
        if (dir == KEY_DIR_NONE) {
            struct player *q = self->part;

            if (q->slippery && self->motionX != 0x1F && q->base.speedX != 0) {
                self->motionXKeepSpeed = 1; self->motionXPending = 1; self->motionX = 0x1F;
            }
        } else {
            u8 wait = self->dpadLockTimer;

            if (wait == 0) {
                switch (dir) {
                case KEY_DIR_LEFT ... KEY_DIR_DOWN_RIGHT:
                    if ((INPUT_HELD(in) & L_BUTTON) && LevelState_HasTurboRun()) {
                        self->turboRun = 1;
                        ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
                        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x18);
                        self->motionXKeepSpeed = wait; self->motionXPending = 1; self->motionX = 0x1B;
                    } else {
                        ActionCtrl_StartRun(self);
                    }
                    break;
                case KEY_DIR_DOWN:
                    ActionCtrl_SetMode(self, ACTION_STATE_CROUCH_DOWN);
                    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 3);
                    self->frames = wait;
                    break;
                }
            }
        }
        ActionCtrl_UpdateFacing(self);
    }
}

void ActionCtrl_StateRun(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 busy = ActionCtrl_CheckLeftGround(self);

    if (busy)
        return;
    if (INPUT_PRESSED(in) & A_BUTTON) {
        Audio_PlaySfx(SFX_JUMP, 0x100);
        ActionCtrl_SetMode(self, ACTION_STATE_JUMP);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x13);
        self->frame = busy;
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 7;
        return;
    }

    u16 alt = INPUT_PRESSED(in) & B_BUTTON;
    if (alt) {
        ActionCtrl_StartSpin(self);
        return;
    }
    if (INPUT_PRESSED(in) & R_BUTTON) {
        s32 frames;
        struct moving_sprite *obj;

        Audio_PlaySfx(SFX_SLIDE, 0x100);
        frames = 0x10;
        ActionCtrl_SetMode(self, ACTION_STATE_SLIDE);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xF);
        self->frame = alt;
        self->frames = frames;
        self->motionXKeepSpeed = alt; self->motionXPending = 1; self->motionX = 0x1E;
        gPlayer->base.listCount = alt;
        gPlayer->base.listCount = alt;
        obj = EntitySpawner_LaunchEffectPart(0x29, 1, 0, 0xA, alt, (struct moving_sprite *)gPlayer);
        if (obj) {
            obj->f.b.visible = 0;
            obj->mirrorBits.gfxMode = OAM_OBJ_MODE_SEMI_TRANSPARENT;
        }
    }

    u8 dir = KeyInput_GetDpadDirection();
    switch (dir) {
    case KEY_DIR_NONE:
        ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, dir);
        self->motionXKeepSpeed = dir; self->motionXPending = 1; self->motionX = dir;
        self->motionYKeepSpeed = dir; self->motionYPending = 1; self->motionY = dir;
        self->motionXKeepSpeed = dir; self->motionXPending = 1; self->motionX = 0x1D;
        break;
    case KEY_DIR_DOWN:
    case KEY_DIR_DOWN_LEFT:
    case KEY_DIR_DOWN_RIGHT:
        {
            s32 zero = 0;

            ActionCtrl_SetMode(self, ACTION_STATE_CROUCH_DOWN);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 3);
            self->frames = zero;
            self->motionXKeepSpeed = zero; self->motionXPending = 1; self->motionX = 0x1D;
        }
        break;
    }

    s32 held = (u16)(INPUT_HELD(in) & L_BUTTON);
    if (held) {
        if (self->base.state == ACTION_STATE_RUN && LevelState_HasTurboRun()) {
            self->turboRun = 1;
            ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x18);
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0x1B;
        }
    } else if (self->base.state == ACTION_STATE_TURBO_RUN) {
        self->turboRun = held;
        ActionCtrl_StartRun(self);
    } else if (self->frame != 0) {
        self->frame = held;
    }
    ActionCtrl_UpdateFacing(self);
}

void ActionCtrl_StateJump(struct action_ctrl *self)
{
    self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
    self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;

    if (self->part->base.hitAxes & PART_DIR_UP) {
        struct player *p;
        s32 frame;
        s32 count;

        ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x15);
        p = self->part;
        frame = 2;
        count = p->base.bank->anims[p->base.tag].frameCount;
        CLAMP_INDEX(frame, count);
        p->base.frame = frame;
        p->base.speedY = 0;
        self->part->base.hitAxes = 0;
        return;
    }

    u32 in = gKeys.all;
    u8 busy = self->spinCooldown;

    if (busy == 0 && (INPUT_PRESSED(in) & B_BUTTON)) {
        s32 frames;

        Audio_PlaySfx(SFX_SPIN, 0x100);
        frames = 0x18;
        ActionCtrl_SetMode(self, ACTION_STATE_AIR_SPIN);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x10);
        self->frame = busy;
        self->frames = frames;
        self->tornadoVariant = busy;
        self->charge = busy;
        self->tornadoTurn = busy;
        self->tornadoFallQueued = busy;
        self->tornadoUnwinding = busy;
        gPlayer->bounce = busy;
        return;
    }

    struct player *p = self->part;
    if (p->base.f.b.animDone) {
        u32 cur = gKeys.all;

        if ((cur & A_BUTTON) && (cur & DPAD_SIDEWAYS)) {
            if (p->base.tag == 6) {
                ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FLIP_JUMP);
            } else {
                ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FLIP_JUMP);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 6);
            }
            if (self->motionY == 7) {
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0xA;
            }
        } else {
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_JUMP);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0xC);

            if (self->motionY == 7) {
                if (INPUT_HELD(cur) & A_BUTTON) {
                    self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 9;
                } else {
                    self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 8;
                }
            }
        }
    }
    if (KeyInput_GetDpadDirection() <= KEY_DIR_DOWN) {
        if (gPlayer->slippery == 0) {
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        }
    } else {
        if (self->motionX == 0x1B || self->motionX == 0x1C) {
            self->motionXKeepSpeed = 1; self->motionXPending = 1; self->motionX = 0x1C;
        } else if (self->frame != 0) {
            if (self->motionX != 0xD) {
                self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0xD;
            }
        } else if (gPlayer->slippery == 0) {
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 7;
        }
    }
    ActionCtrl_UpdateFacing(self);
}

void ActionCtrl_StateAirborne(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 contact = self->part->base.hitAxes;
    u8 dir = KeyInput_GetDpadDirection();
    s32 state = self->base.state;

    if (state != ACTION_STATE_AIR_SPIN) {
        u8 busy = self->spinCooldown;

        if (busy == 0 && (INPUT_PRESSED(in) & B_BUTTON) && (u32)(state - ACTION_STATE_AIRBORNE_BODY_SLAM) > 1) {
            s32 frames;

            Audio_PlaySfx(SFX_SPIN, 0x100);
            frames = 0x18;
            ActionCtrl_SetMode(self, ACTION_STATE_AIR_SPIN);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x10);
            self->frame = busy;
            self->frames = frames;
            self->tornadoVariant = busy;
            self->charge = busy;
            self->tornadoTurn = busy;
            self->tornadoFallQueued = busy;
            self->tornadoUnwinding = busy;
            gPlayer->bounce = busy;
        }
    }
    if (contact == 0) {
        ActionCtrl_UpdateFacing(self);
        if (self->dpadLockTimer != 0) {
            self->dpadLockTimer--;
            if (dir == KEY_DIR_NONE)
                self->dpadLockTimer = contact;
            return;
        }
        ActionCtrl_HandleAirInput(self);
        if (self->base.state == ACTION_STATE_AIRBORNE_FALL) {
            if (self->motionY == 0) {
                self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 4;
            }
        }
        return;
    }

    u8 bit4 = contact & PART_DIR_UP;
    if (bit4) {
        if (self->base.state != ACTION_STATE_AIRBORNE_FALL) {
            self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
            self->slamBlocked = 0;
            if (self->base.state != ACTION_STATE_AIR_SPIN) {
                struct player *p;
                s32 frame;
                s32 count;

                ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x15);
                p = self->part;
                frame = 2;
                count = p->base.bank->anims[p->base.tag].frameCount;
                CLAMP_INDEX(frame, count);
                p->base.frame = frame;
            }
            self->part->base.speedY = 0;
        }
        ActionCtrl_UpdateFacing(self);
        ActionCtrl_HandleAirInput(self);
        self->part->base.hitAxes = 0;
        return;
    }
    if (contact == PART_DIR_RIGHT || contact == PART_DIR_LEFT) {
        ActionCtrl_UpdateFacing(self);
        ActionCtrl_HandleAirInput(self);
        self->part->base.hitAxes = bit4;
        return;
    }
    if ((contact & PART_DIR_DOWN) && self->part->base.speedY >= 0) {
        s32 st;

        self->part->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
        self->slamBlocked = bit4;
        st = self->base.state;
        if ((u32)(st - ACTION_STATE_AIRBORNE_BODY_SLAM) <= 1) {
            struct moving_sprite *obj;
            s32 x;
            s32 y;
            s32 frame;
            s32 count;

            x = Q8_TO_INT(gPlayer->base.x) + 0x14;
            y = Q8_TO_INT(gPlayer->base.y) + 0xC;
            obj = EntitySpawner_SpawnEffectPart(0x29, 1, x, y, 1);
            if (obj) {
                obj->mirrorBits.gfxMode = OAM_OBJ_MODE_SEMI_TRANSPARENT;
                obj->f.b.visible = 0;
                obj->mirror = (obj->mirror & -0x11) | 0x10;
                frame = 3;
                count = obj->bank->anims[obj->tag].frameCount;
                CLAMP_INDEX(frame, count);
                obj->frame = frame;
            }

            x = Q8_TO_INT(gPlayer->base.x) - 0x14;
            y = Q8_TO_INT(gPlayer->base.y) + 0xC;
            obj = EntitySpawner_SpawnEffectPart(0x29, 1, x, y, bit4);
            if (obj) {
                obj->mirrorBits.gfxMode = OAM_OBJ_MODE_SEMI_TRANSPARENT;
                obj->f.b.visible = 0;
                obj->mirror &= -0x11;
                frame = 3;
                count = obj->bank->anims[obj->tag].frameCount;
                CLAMP_INDEX(frame, count);
                obj->frame = frame;
            }

            if (self->base.state == ACTION_STATE_AIRBORNE_SUPER_BODY_SLAM)
                ActionCtrl_DoSuperBodySlamShockwave(self);
            if (self->base.state != ACTION_STATE_DYING) {
                Audio_PlaySfx(SFX_BODY_SLAM_LAND, 0x100);
                ActionCtrl_SetMode(self, ACTION_STATE_BODY_SLAM_LAND);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x11);
                self->motionYKeepSpeed = bit4;
                self->motionYPending = 1;
                self->motionY = bit4;
            }
            return;
        }
        if (st == ACTION_STATE_AIR_SPIN) {
            u16 held = INPUT_HELD(in) & DPAD_SIDEWAYS;

            if (held) {
                self->motionXKeepSpeed = bit4; self->motionXPending = 1; self->motionX = 1;
            } else {
                self->motionXKeepSpeed = held;
                self->motionXPending = 1;
                self->motionX = held;
            }
            self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
            if (self->tornadoTurn)
                ActionCtrl_SetMode(self, ACTION_STATE_TORNADO_SPIN);
            else
                ActionCtrl_SetMode(self, ACTION_STATE_SPIN);
            return;
        }

        ActionCtrl_SetMode(self, ACTION_STATE_LAND);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x16);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 0;
        return;
    }
    self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
}

void ActionCtrl_StateFlipBodySlamStart(struct action_ctrl *self)
{
    struct player *p = self->part;

    if (p->base.tag == 6) {
        s32 frame = p->base.frame;

        if (frame == 3)
            ActionCtrl_SetTargetAnim((struct moving_sprite *)p, 9);
        else if (frame > 3 || p->base.f.b.animDone)
            ActionCtrl_SetTargetAnim((struct moving_sprite *)p, 8);
    } else if (p->base.f.b.animDone) {
        if (LevelState_HasSuperBodySlam()) {
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_SUPER_BODY_SLAM);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 7);
        } else {
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_BODY_SLAM);
        }
    }
}

void ActionCtrl_StateSlide(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    struct player *p = self->part;

    if (p->base.hitAxes == 0) {
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 5;
    } else if (INPUT_HELD(in) & A_BUTTON) {
        if (Player_HasRoomForAnim(p, 0xB) == 1) {
            Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
            self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
            self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
            ActionCtrl_StartHighJump(self);
            return;
        }
    } else if (INPUT_PRESSED(in) & B_BUTTON) {
        if (Player_HasRoomForAnim(p, 0x10) == 1) {
            ActionCtrl_StartSpin(self);
            self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 1;
            return;
        }
    }

    if (++self->frame < self->frames) {
        s32 frame;
        s32 count;

        p->base.stepTimer = 0;
        frame = 3;
        count = p->base.bank->anims[p->base.tag].frameCount;
        CLAMP_INDEX(frame, count);
        p->base.frame = frame;
        return;
    }

    if (!p->base.f.b.animDone)
        return;
    if (p->base.hitAxes == 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x1B);
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 4;
        return;
    }

    u16 held = INPUT_HELD(in) & R_BUTTON;
    if (held) {
        s32 zero = 0;

        ActionCtrl_SetMode(self, ACTION_STATE_CRAWL);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0);
        self->frames = zero;
        self->motionXKeepSpeed = zero; self->motionXPending = 1; self->motionX = 3;
        ActionCtrl_StateCrawl(self);
        return;
    }

    u8 dir = KeyInput_GetDpadDirection();
    if (dir != KEY_DIR_NONE && Player_HasRoomForAnim(self->part, 2)) {
        switch (dir) {
        case KEY_DIR_LEFT ... KEY_DIR_RIGHT:
            if ((INPUT_HELD(in) & L_BUTTON) && LevelState_HasTurboRun()) {
                self->turboRun = 1;
                ActionCtrl_SetMode(self, ACTION_STATE_TURBO_RUN);
                ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x18);
                self->motionXKeepSpeed = held; self->motionXPending = 1; self->motionX = 0x1B;
                return;
            }
            ActionCtrl_StartRun(self);
            return;
        }
        ActionCtrl_SetMode(self, ACTION_STATE_STAND_UP);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 2);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        return;
    } else {
        u8 hit = Player_HasRoomForAnim(self->part, 2);

        if (hit == 1) {
            ActionCtrl_SetMode(self, ACTION_STATE_STAND_UP);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 2);
            self->motionXKeepSpeed = 0; self->motionXPending = hit; self->motionX = 0;
            return;
        }
        ActionCtrl_SetMode(self, ACTION_STATE_CROUCH);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 4);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
    }
}

void ActionCtrl_StateSpin(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 dir = KeyInput_GetDpadDirection();

    if (self->part->base.hitAxes == 0) {
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 5;
    }
    if ((INPUT_PRESSED(in) & A_BUTTON) && (self->part->base.hitAxes & PART_DIR_DOWN)) {
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
        ActionCtrl_SetMode(self, ACTION_STATE_AIR_SPIN);
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 7;
        self->tornadoTurn = 0;
        self->tornadoFallQueued = 0;
        self->part->base.hitAxes = 0;
        return;
    }
    if (LevelState_HasTornadoSpin() && (INPUT_PRESSED(in) & B_BUTTON) && self->spinCooldown == 0) {
        if (++self->charge > 3)
            self->charge = 3;
    }
    ActionCtrl_SteerSpin(self, dir);
    if (++self->frame >= self->frames || self->part->base.f.b.animDone) {
        if (self->charge)
            ActionCtrl_StartTornadoSpin(self, ACTION_STATE_TORNADO_SPIN, ACTION_STATE_SPIN);
        else
            ActionCtrl_EndSpin(self, dir, in);
    }
}

void ActionCtrl_StateAirSpin(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    struct player *p = self->part;

    if ((p->base.hitAxes & PART_DIR_DOWN) && p->base.speedY > 0) {
        p->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
        self->slamBlocked = 0;
        ActionCtrl_SetMode(self, ACTION_STATE_SPIN);
        self->motionYKeepSpeed = 0;
        self->motionYPending = 1;
        self->motionY = 0;
        ActionCtrl_StateSpin(self);
        return;
    }
    if (LevelState_HasTornadoSpin() && (INPUT_PRESSED(in) & B_BUTTON) && self->spinCooldown == 0) {
        if (++self->charge > 3)
            self->charge = 3;
    }

    s32 frame = ++self->frame;
    s32 frames = self->frames;

    p = self->part;
    if (frame >= frames || p->base.f.b.animDone) {
        u8 charge;

        p->base.f.bytes.flags2 |= ENTITY_FLAG2_FLOOR_PROBE;
        charge = self->charge;
        if (charge) {
            ActionCtrl_StartTornadoSpin(self, ACTION_STATE_AIR_SPIN, ACTION_STATE_AIR_SPIN);
        } else {
            self->spinCooldown = 0xC;
            ActionCtrl_SetMode(self, ACTION_STATE_AIRBORNE_FALL);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x15);
            self->frame = charge;
            self->frames = charge;
        }
    }
    ActionCtrl_StateAirborne(self);
}

void ActionCtrl_StateTornadoSpin(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 dir = KeyInput_GetDpadDirection();

    if (self->part->base.hitAxes == 0) {
        if (self->tornadoTurn)
            ActionCtrl_StartTornadoFall(self);
        else {
            self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 5;
        }
    }
    if ((INPUT_PRESSED(in) & A_BUTTON) && (self->part->base.hitAxes & PART_DIR_DOWN)) {
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
        ActionCtrl_SetMode(self, ACTION_STATE_AIR_SPIN);
        self->motionYKeepSpeed = 0; self->motionYPending = 1; self->motionY = 7;
        self->tornadoFallQueued = 0;
        self->part->base.hitAxes = 0;
        return;
    }
    if (LevelState_HasTornadoSpin() && (INPUT_PRESSED(in) & B_BUTTON) && self->spinCooldown == 0) {
        if (++self->charge > 3)
            self->charge = 3;
    }
    ActionCtrl_SteerSpin(self, dir);
    if (++self->frame >= self->frames || self->part->base.f.b.animDone)
        ActionCtrl_StartTornadoSpin(self, ACTION_STATE_TORNADO_SPIN, ACTION_STATE_SPIN);
}

void ActionCtrl_StateCrouchDown(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    s32 fire = INPUT_PRESSED(in) & A_BUTTON;

    if (fire) {
        Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
        ActionCtrl_StartHighJump(self);
        return;
    }
    if (self->part->base.hitAxes == PART_DIR_DOWN && (u8)(self->motionY - 4) <= 1) {
        self->motionYKeepSpeed = fire;
        self->motionYPending = 1;
        self->motionY = fire;
    }
    if (self->part->base.f.b.animDone) {
        ActionCtrl_SetMode(self, ACTION_STATE_CROUCH);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 4);
    }
}

void ActionCtrl_StateCrouch(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 dir = KeyInput_GetDpadDirection();
    s32 turned;
    s32 moved;

    if ((INPUT_PRESSED(in) & A_BUTTON) && Player_HasRoomForAnim(self->part, 0xB) == 1) {
        Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
        ActionCtrl_StartHighJump(self);
        return;
    }
    if (ActionCtrl_CheckLeftGround(self))
        return;

    turned = 0;
    if ((s32)(self->part->base.mirror << 27) < 0 &&
        (dir == KEY_DIR_RIGHT || dir == KEY_DIR_UP_RIGHT || dir == KEY_DIR_DOWN_RIGHT)) {
        self->part->base.mirror &= -0x11;
        self->motionXPending = 1;
        turned = 1;
        goto turn_done;
    }
    if ((s8)(self->part->base.mirror << 3) >= 0 &&
        (dir == KEY_DIR_LEFT || dir == KEY_DIR_UP_LEFT || dir == KEY_DIR_DOWN_LEFT)) {
        u8 *mirror = &self->part->base.mirror;
        *mirror = (*mirror & ~0x10) | 0x10;
        self->motionXPending = 1;
        turned = 1;
    }
turn_done:
    moved = 0;
    if (!turned) {
        switch (KeyInput_GetDpadDirection()) {
        case KEY_DIR_LEFT:
        case KEY_DIR_RIGHT:
        case KEY_DIR_DOWN_LEFT:
        case KEY_DIR_DOWN_RIGHT:
            ActionCtrl_SetMode(self, ACTION_STATE_CRAWL_START);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0x14);
            self->motionXKeepSpeed = moved; self->motionXPending = 1; self->motionX = 3;
            moved = 1;
            break;
        }
    }

    s32 held = INPUT_HELD(in) & (DPAD_DOWN | R_BUTTON);
    if (held == 0) {
        u8 hit = Player_HasRoomForAnim(self->part, 2);

        if (hit == 1) {
            ActionCtrl_SetMode(self, ACTION_STATE_STAND_UP);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 2);
            self->motionXKeepSpeed = held;
            self->motionXPending = hit;
            self->motionX = held;
        } else if (!moved) {
            ActionCtrl_SetMode(self, ACTION_STATE_CROUCH);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 4);
            self->motionXKeepSpeed = moved;
            self->motionXPending = 1;
            self->motionX = moved;
            self->motionYKeepSpeed = moved;
            self->motionYPending = 1;
            self->motionY = moved;
        }
    }
}

void ActionCtrl_StateStandUp(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, 0);
        self->motionXKeepSpeed = 0;
        self->motionXPending = 1;
        self->motionX = 0;
        self->motionYKeepSpeed = 0;
        self->motionYPending = 1;
        self->motionY = 0;
    }
}

void ActionCtrl_StateCrawlStart(struct action_ctrl *self)
{
    u32 in = gKeys.all;

    if ((INPUT_PRESSED(in) & A_BUTTON) != 0 && Player_HasRoomForAnim(self->part, 0xB) == 1) {
        Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
        ActionCtrl_StartHighJump(self);
        return;
    }
    if (self->part->base.f.b.animDone != 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_CRAWL);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 0);
        ActionCtrl_StateCrawl(self);
    }
}

void ActionCtrl_StateCrawl(struct action_ctrl *self)
{
    u32 in = gKeys.all;
    u8 busy;
    u8 dir;
    u8 hit;
    u32 held;

    if ((INPUT_PRESSED(in) & A_BUTTON) && Player_HasRoomForAnim(self->part, 0xB) == 1) {
        Audio_PlaySfx(SFX_HIGH_JUMP, 0x100);
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_FLOOR_PROBE;
        self->part->base.f.bytes.flags2 &= ~ENTITY_FLAG2_GROUNDED;
        ActionCtrl_StartHighJump(self);
        return;
    }
    busy = ActionCtrl_CheckLeftGround(self);
    if (busy != 0)
        return;
    dir = KeyInput_GetDpadDirection();
    switch (dir) {
    case KEY_DIR_NONE:
    case KEY_DIR_DOWN:
        ActionCtrl_SetMode(self, ACTION_STATE_CRAWL_STOP);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 1);
        self->motionXKeepSpeed = 0; self->motionXPending = 1; self->motionX = 0;
        break;
    case KEY_DIR_UP:
        if (Player_HasRoomForAnim(self->part, 2) == 1) {
            ActionCtrl_SetMode(self, ACTION_STATE_CRAWL_STAND_UP);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 2);
            self->motionXKeepSpeed = busy; self->motionXPending = dir; self->motionX = busy;
            break;
        }
        ActionCtrl_SetMode(self, ACTION_STATE_CROUCH);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 4);
        self->motionXKeepSpeed = busy; self->motionXPending = dir; self->motionX = busy;
        break;
    }
    held = INPUT_HELD(in) & (DPAD_DOWN | R_BUTTON);
    if (held == 0 && (hit = Player_HasRoomForAnim(self->part, 2)) == 1) {
        ActionCtrl_SetMode(self, ACTION_STATE_STAND_UP);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 2);
        self->motionXKeepSpeed = held; self->motionXPending = hit; self->motionX = held;
    }
    ActionCtrl_UpdateFacing(self);
}
