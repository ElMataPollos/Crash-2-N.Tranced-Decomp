#include "core.h"
#include "engine/sys/key_input.h"
#include "engine/gfx/palette_cache.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"

/* Controlador de Natación Submarina de Crash (SwimCtrl) */

struct swim_anim_cell {
    u8 anim;
    u8 pad[3];
};

extern const struct swim_anim_cell gSwimCtrlModeAnimRows[8][13];
extern const struct speed_ramp gSwimCtrlMotionRecords[];
extern void (*const gSwimCtrlStateFuncs[8])(struct swim_ctrl *self);
extern struct key_input *gInput;
extern struct palette_cache *gPaletteCache;

static inline void SetStateNow(struct swim_ctrl *self, s32 newState, s32 newMode, s32 newTimer, s32 newTimerMax)
{
    Ctrl_SetMode(&self->base, newState);
    self->mode = (u8)newMode;
    Ctrl_SetTargetAnim(&self->base, &self->target->base.base, gSwimCtrlModeAnimRows[self->mode][self->tilt].anim);
    if (newTimer != CTRL_KEEP)
        self->timer = newTimer;
    if (newTimerMax != CTRL_KEEP)
        self->timerMax = newTimerMax;
}

static inline void ResetMode(struct swim_ctrl *self)
{
    SwimCtrl_SetState(self, SWIM_STATE_SWIM, SWIM_MODE_SWIM, CTRL_KEEP, 0);
}

static inline void ApplyLevel(struct swim_ctrl *self)
{
    struct sprite *s = &self->target->base.base.base;
    if (s->tag != 0x20 && s->tag != 0x1D && s->tag != 0x1F) {
        u16 frame = s->frame;
        u8 stepTimer = s->stepTimer;
        s->tag = gSwimCtrlModeAnimRows[self->mode][self->tilt].anim;
        Sprite_ResetFrameTimer(s);
        Sprite_ResetFrameIndex(s);
        Sprite_SetAnimDone(s, 0);
        Sprite_SetFrameIndex(s, frame);
        s->stepTimer = stepTimer;
    } else {
        ResetMode(self);
    }
}

void SwimCtrl_CheckTurn(struct swim_ctrl *self)
{
    u8 dir = KeyInput_GetDpadDirection(gInput);
    struct sprite *s = &self->target->base.base.base;

    if (self->base.state <= SWIM_STATE_SPIN ||
        (self->base.state >= SWIM_STATE_STOP && self->base.state <= SWIM_STATE_SWIM_START)) {
        s->mirror &= ~0x20;
        if ((s32)(s->mirror << 27) < 0 && (dir == 4 || dir == 6 || dir == 8)) {
            s->mirror &= ~0x10;
            if (self->base.state != SWIM_STATE_SPIN) {
                SwimCtrl_SetState(self, SWIM_STATE_TURN, SWIM_MODE_TURN_RIGHT, CTRL_KEEP, CTRL_KEEP);
                self->timerMax = 0;
            } else {
                SwimCtrl_SetState(self, SWIM_STATE_TURN, SWIM_MODE_SPIN_TURN_RIGHT, CTRL_KEEP, CTRL_KEEP);
            }
            self->unk_26 = 0;
        } else if (!((s->mirror >> 4) & 1) && (dir == 3 || dir == 5 || dir == 7)) {
            if (self->base.state != SWIM_STATE_SPIN) {
                SwimCtrl_SetState(self, SWIM_STATE_TURN, SWIM_MODE_TURN_LEFT, CTRL_KEEP, CTRL_KEEP);
                self->timerMax = 0;
            } else {
                SwimCtrl_SetState(self, SWIM_STATE_TURN, SWIM_MODE_SPIN_TURN_LEFT, CTRL_KEEP, CTRL_KEEP);
            }
            self->unk_26 = 0;
        }
    }
}

void SwimCtrl_HandleEvent(struct swim_ctrl *self, s32 from, s32 event, s32 arg)
{
    s32 side;
    (void)from;

    switch (event) {
    case EVENT_BUMP:
        side = arg & 3;
        if (side == 2) {
            if ((s32)(self->target->base.base.base.mirror << 27) < 0)
                SwimCtrl_QueueMotionX(self, 0);
        } else if (side == 1) {
            if (!((self->target->base.base.base.mirror >> 4) & 1))
                SwimCtrl_QueueMotionX(self, 0);
        } else {
            break;
        }
        self->target->base.base.speedX = 0;
        break;
    case EVENT_HIT_PUFFERFISH:
        SwimCtrl_KillPlayer(self, 0x2D);
        break;
    case EVENT_HIT_ELECTRIC:
        SwimCtrl_KillPlayer(self, 0x2B);
        break;
    case EVENT_HIT_EXPLOSION:
        SwimCtrl_KillPlayer(self, 0x2C);
        break;
    case EVENT_HIT:
    case EVENT_HIT_BITE:
    case EVENT_HIT_CRUSH:
        SwimCtrl_KillPlayer(self, 0x2E);
        break;
    case EVENT_BOUNCE:
        break;
    }
}

void SwimCtrl_KillPlayer(struct swim_ctrl *self, s32 anim)
{
    struct sprite *s = &self->target->base.base.base;
    Audio_PlaySfx(gAudioContext, 0x14, 0x100);
    Ctrl_SetMode(&self->base, SWIM_STATE_DEAD);
    Ctrl_SetTargetAnim(&self->base, &self->target->base.base, anim);
    s->base.flags &= ~((1 << ENTITY_BIT_COLLIDES) | (1 << ENTITY_BIT_VULNERABLE));
    self->target->dead = 1;
    LevelState_LoseLife(gLevelState);
    PaletteCache_LoadSlot(gPaletteCache, s->palette, s->bank->anims[s->tag].paletteId);
}

void SwimCtrl_Update(struct swim_ctrl *self, struct moving_sprite *part)
{
    (void)part;
    if (self->base.state == SWIM_STATE_DEAD) {
        gSwimCtrlStateFuncs[self->base.state](self);
    } else {
        u16 held = gKeys.held;
        u8 dir = KeyInput_GetDpadDirection(gInput);

        if (self->spinCooldown)
            self->spinCooldown--;

        if (!(held & (DPAD_UP | DPAD_DOWN)) && self->base.state != SWIM_STATE_STROKE) {
            if (self->repeat && self->tilt != 6)
                self->repeat--;
            else
                self->repeat = 3;
            if (self->repeat == 0 && self->tilt != 6) {
                if (self->tilt <= 5) self->tilt++;
                if (self->tilt > 6) self->tilt--;
                if (self->tilt != 6) self->repeat = 3;
                ApplyLevel(self);
            }
        } else if (self->base.state != SWIM_STATE_STROKE || dir != 0) {
            if (self->repeat == 0 || --self->repeat == 0) {
                self->repeat = 3;
                if (held & DPAD_UP) {
                    if (held & (DPAD_LEFT | DPAD_RIGHT)) {
                        if (self->tilt > 3) { self->tilt--; ApplyLevel(self); }
                        else if (self->tilt <= 2) { self->tilt++; ApplyLevel(self); }
                    } else if (self->tilt != 0) {
                        self->tilt--;
                        ApplyLevel(self);
                    }
                } else if (held & DPAD_DOWN) {
                    if (held & (DPAD_LEFT | DPAD_RIGHT)) {
                        if (self->tilt <= 8) { self->tilt++; ApplyLevel(self); }
                        else if (self->tilt > 9) { self->tilt--; ApplyLevel(self); }
                    } else if (self->tilt <= 11) {
                        self->tilt++;
                        ApplyLevel(self);
                    }
                }
            }
        }

        gSwimCtrlStateFuncs[self->base.state](self);
        if (self->target->base.base.hitMask & PART_DIR_X_MASK)
            self->target->base.base.speedX = 0;
        if (self->target->base.base.hitMask & PART_DIR_Y_MASK)
            self->target->base.base.speedY = 0;
        self->target->base.base.hitAxes = 0;
        SwimCtrl_ApplySwimDrift(self);
    }

    if (self->base.state == SWIM_STATE_SPIN || self->mode == SWIM_MODE_SPIN_TURN_RIGHT ||
        self->mode == SWIM_MODE_SPIN_TURN_LEFT)
        self->target->base.base.kind = EVENT_ATTACK_SPIN;
    else
        self->target->base.base.kind = EVENT_HIT;
}

void SwimCtrl_ApplyMotion(struct swim_ctrl *self)
{
    const struct speed_ramp *rec;
    if (self->motionXPending == 1) {
        self->motionXPending = 0;
        rec = &gSwimCtrlMotionRecords[self->base.animSet->entries[self->motionX][0]];
        Ctrl_StartTargetMotionX(&self->target->base.base, &rec->start);
    }
    if (self->motionYPending == 1) {
        self->motionYPending = 0;
        rec = &gSwimCtrlMotionRecords[self->base.animSet->entries[self->motionY][1]];
        Ctrl_StartTargetMotionY(&self->target->base.base, rec);
    }
}

void SwimCtrl_StateIdle(struct swim_ctrl *self)
{
    u8 dir = KeyInput_GetDpadDirection(gInput);
    u8 count = ++self->idleTimer;

    if (count == 30) {
        SwimCtrl_QueueMotionY(self, 1);
    } else if (count > 59) {
        SwimCtrl_QueueMotionY(self, 2);
        self->idleTimer = 0;
    }
    if (self->target->base.base.base.animDone)
        Ctrl_SetTargetAnim(&self->base, &self->target->base.base, 0x1F);
    if (gKeys.pressed & A_BUTTON) {
        SwimCtrl_StartStroke(self);
    } else if (gKeys.pressed & (B_BUTTON | R_BUTTON)) {
        SwimCtrl_StartSpin(self);
    } else if (dir) {
        Ctrl_SetMode(&self->base, SWIM_STATE_SWIM_START);
        Ctrl_SetTargetAnim(&self->base, &self->target->base.base, 0x1D);
        SwimCtrl_QueueMotionX(self, 0xC);
    }
    self->unk_26 = 0;
    SwimCtrl_CheckTurn(self);
}

void SwimCtrl_StateSwim(struct swim_ctrl *self)
{
    u8 dir = KeyInput_GetDpadDirection(gInput);
    if (gKeys.pressed & A_BUTTON) {
        SwimCtrl_StartStroke(self);
        return;
    }
    if (gKeys.pressed & (B_BUTTON | R_BUTTON))
        SwimCtrl_StartSpin(self);
    if (dir == 0 && self->tilt == 6) {
        Ctrl_SetMode(&self->base, SWIM_STATE_STOP);
        Ctrl_SetTargetAnim(&self->base, &self->target->base.base, 0x20);
        self->mode = SWIM_MODE_IDLE;
    }
    SwimCtrl_CheckTurn(self);
}

void SwimCtrl_StateStroke(struct swim_ctrl *self)
{
    if (gKeys.pressed & B_BUTTON) {
        SwimCtrl_StartSpin(self);
        return;
    }
    if (self->target->base.base.base.animDone || gRoomFrameCount > self->deadline) {
        u8 dir = KeyInput_GetDpadDirection(gInput);
        if (gKeys.pressed & A_BUTTON)
            SwimCtrl_StartStroke(self);
        else if (dir)
            ResetMode(self);
        else if (self->tilt == 6) {
            Ctrl_SetMode(&self->base, SWIM_STATE_STOP);
            Ctrl_SetTargetAnim(&self->base, &self->target->base.base, 0x20);
        } else {
            ResetMode(self);
        }
    }
    SwimCtrl_CheckTurn(self);
}

void SwimCtrl_StateSpin(struct swim_ctrl *self)
{
    u8 dir = KeyInput_GetDpadDirection(gInput);
    if (++self->timer >= self->timerMax || self->target->base.base.base.animDone) {
        self->target->bounce = 0;
        self->spinCooldown = 0xC;
        ResetMode(self);
        if (dir == 0)
            self->timerMax = 1;
    }
    SwimCtrl_CheckTurn(self);
}

void SwimCtrl_StateTurn(struct swim_ctrl *self)
{
    struct sprite *s = &self->target->base.base.base;
    u16 frame;

    if (self->timerMax != 0 && ++self->timer >= self->timerMax) {
        self->spinCooldown = 0xC;
        self->timerMax = 0;
        frame = s->frame;
        if (self->mode == SWIM_MODE_SPIN_TURN_LEFT) {
            self->mode = SWIM_MODE_TURN_LEFT;
            Ctrl_SetTargetAnim(&self->base, &self->target->base.base, gSwimCtrlModeAnimRows[SWIM_MODE_TURN_LEFT][self->tilt].anim);
            Sprite_SetFrameIndex(s, frame);
        } else if (self->mode == SWIM_MODE_SPIN_TURN_RIGHT) {
            self->mode = SWIM_MODE_TURN_RIGHT;
            Ctrl_SetTargetAnim(&self->base, &self->target->base.base, gSwimCtrlModeAnimRows[SWIM_MODE_TURN_RIGHT][self->tilt].anim);
            Sprite_SetFrameIndex(s, frame);
        }
    }
    if (gKeys.pressed & (B_BUTTON | R_BUTTON)) {
        if (self->spinCooldown != 0 || self->timerMax != 0)
            return;
        self->timer = 0;
        self->timerMax = 0x18;
        frame = s->frame;
        self->mode = (self->mode == SWIM_MODE_TURN_RIGHT) ? SWIM_MODE_SPIN_TURN_RIGHT : SWIM_MODE_SPIN_TURN_LEFT;
        Ctrl_SetTargetAnim(&self->base, &self->target->base.base, gSwimCtrlModeAnimRows[self->mode][self->tilt].anim);
        SwimCtrl_StartSpin(self);
        Sprite_SetFrameIndex(s, frame);
        return;
    }
    if (gKeys.pressed & A_BUTTON)
        SwimCtrl_StartStroke(self);
    if (s->animDone == 0)
        return;

    switch (self->mode) {
    case SWIM_MODE_TURN_RIGHT:
        s->mirror &= ~0x10;
        ResetMode(self);
        break;
    case SWIM_MODE_TURN_LEFT:
        Sprite_SetFlipX(s, 1);
        ResetMode(self);
        break;
    case SWIM_MODE_SPIN_TURN_RIGHT:
        s->mirror &= ~0x10;
        SetStateNow(self, SWIM_STATE_SPIN, SWIM_MODE_SPIN, CTRL_KEEP, CTRL_KEEP);
        break;
    case SWIM_MODE_SPIN_TURN_LEFT:
        Sprite_SetFlipX(s, 1);
        SetStateNow(self, SWIM_STATE_SPIN, SWIM_MODE_SPIN, CTRL_KEEP, CTRL_KEEP);
        break;
    }
    self->motionXPending = 1;
}

void SwimCtrl_StateSwimStart(struct swim_ctrl *self)
{
    if (gKeys.pressed & B_BUTTON) {
        SwimCtrl_StartSpin(self);
        return;
    }
    if (self->target->base.base.base.animDone) {
        u8 dir = KeyInput_GetDpadDirection(gInput);
        if (gKeys.pressed & A_BUTTON)
            SwimCtrl_StartStroke(self);
        else if (dir)
            ResetMode(self);
        else if (self->tilt == 6) {
            Ctrl_SetMode(&self->base, SWIM_STATE_STOP);
            Ctrl_SetTargetAnim(&self->base, &self->target->base.base, 0x20);
        }
    }
    SwimCtrl_CheckTurn(self);
}

void SwimCtrl_StateStop(struct swim_ctrl *self)
{
    if (gKeys.pressed & A_BUTTON) {
        SwimCtrl_StartStroke(self);
        return;
    }
    if (gKeys.pressed & (B_BUTTON | R_BUTTON)) {
        SwimCtrl_StartSpin(self);
        return;
    }
    if (self->target->base.base.base.animDone) {
        self->mode = SWIM_MODE_IDLE;
        SetStateNow(self, SWIM_STATE_IDLE, SWIM_MODE_IDLE, 0, 0);
    }
    SwimCtrl_CheckTurn(self);
}

void SwimCtrl_StateDead(struct swim_ctrl *self)
{
    SwimCtrl_SetDriftY(0, 5, 0);
    SwimCtrl_SetDriftX(0, 5, 0);
    if (self->target->base.base.base.animDone)
        Entity_MarkGone(&self->target->base.base.base.base);
}

void SwimCtrl_Attach(struct swim_ctrl *self, struct moving_sprite *owner)
{
    self->target = (struct player *)owner;
}

void SwimCtrl_StartMotionYFromSet(struct swim_ctrl *self, struct player *part, s32 idx)
{
    Ctrl_StartTargetMotionY(&part->base.base, &gSwimCtrlMotionRecords[self->base.animSet->entries[idx][1]]);
}

void SwimCtrl_StartMotionXFromSet(struct swim_ctrl *self, struct player *part, s32 idx)
{
    Ctrl_StartTargetMotionX(&part->base.base, &gSwimCtrlMotionRecords[self->base.animSet->entries[idx][0]].start);
}

void SwimCtrl_SetState(struct swim_ctrl *self, s32 newState, s32 newMode, s32 newTimer, s32 newTimerMax)
{
    SetStateNow(self, newState, newMode, newTimer, newTimerMax);
}

void SwimCtrl_SetDriftX(s32 start, s32 step, s32 target)
{
    struct moving_sprite *ms = &gPlayer->sprite;
    s32 v = ms->speedX;
    s32 t = v * v / 0x4000 + 4;
    s32 absV = (v < 0) ? -v : v;
    s32 absC = (target < 0) ? -target : target;

    ms->rampX.start = start;
    if (absV > absC)
        ms->rampX.step = t;
    else if (v * target < 0)
        ms->rampX.step = t + step;
    else
        ms->rampX.step = step;
    ms->rampX.target = target;
}

s32 SwimCtrl_GetDriftStep(s32 v)
{
    return v * v / 0x4000 + 4;
}

void SwimCtrl_ApplyTilt(struct swim_ctrl *self) { ApplyLevel(self); }
void SwimCtrl_StartSwim(struct swim_ctrl *self) { SwimCtrl_SetState(self, SWIM_STATE_SWIM, SWIM_MODE_SWIM, CTRL_KEEP, 0); }
void SwimCtrl_Destroy(struct swim_ctrl *self) { Ctrl_Destroy(&self->base); }
void SwimCtrl_Init(struct swim_ctrl *self) { Ctrl_Init(&self->base); SwimCtrl_Reset(self); }
void SwimCtrl_ClearUnk14(struct swim_ctrl *self) { self->unk_14 = 0; }
void SwimCtrl_SetMotionYPending(struct swim_ctrl *self) { self->motionYPending = 1; }
void SwimCtrl_SetMotionXPending(struct swim_ctrl *self) { self->motionXPending = 1; }
void SwimCtrl_ClearMotionYPending(struct swim_ctrl *self) { self->motionYPending = 0; }
void SwimCtrl_ClearMotionXPending(struct swim_ctrl *self) { self->motionXPending = 0; }
u8 SwimCtrl_IsMotionYPending(struct swim_ctrl *self) { return self->motionYPending; }
u8 SwimCtrl_IsMotionXPending(struct swim_ctrl *self) { return self->motionXPending; }
void SwimCtrl_QueueMotionY(struct swim_ctrl *self, u8 entry) { self->motionYPending = 1; self->motionY = entry; }
void SwimCtrl_QueueMotionX(struct swim_ctrl *self, u8 entry) { self->motionXPending = 1; self->motionX = entry; }
