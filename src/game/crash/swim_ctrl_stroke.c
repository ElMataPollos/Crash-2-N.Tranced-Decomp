#include "core.h"
#include "engine/util/rand.h"
#include "engine/sys/key_input.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"

/* Brazada, Giro y Deriva Acuática del Controlador de Natación (swim_ctrl_stroke.c) */

struct speed_table {
    s32 v[8];
};

extern const struct speed_table gSwimCtrlTurnSpeeds;
extern struct key_input *gInput;

#define SIGNED_X(s, v) (((s32)((s)->mirror << 27) < 0) ? -(v) : (v))

void SwimCtrl_Reset(struct swim_ctrl *self)
{
    self->unk_26 = 0;
    self->base.state = SWIM_STATE_IDLE;
    self->motionX = 0;
    self->motionY = 0;
    self->motionXPending = 1;
    self->motionYPending = 1;
    self->unk_14 = 0;
    self->target = NULL;
    self->mode = SWIM_MODE_IDLE;
    self->spinCooldown = 0;
    self->idleTimer = 0;
    self->repeat = 0;
    self->tilt = 6;
    self->timer = 0;
    self->timerMax = 0;
    gPlayer->bounce = 0;
}

void SwimCtrl_Restart(struct swim_ctrl *self)
{
    SwimCtrl_SetState(self, SWIM_STATE_IDLE, SWIM_MODE_IDLE, 0, 0);
    self->idleTimer = 0;
    self->repeat = 0;
    self->tilt = 6;
    self->mode = SWIM_MODE_IDLE;
    gPlayer->bounce = 0;
    self->motionXPending = 1;
    self->motionX = 0;
    self->motionYPending = 1;
    self->motionY = 0;
}

void SwimCtrl_StartStroke(struct swim_ctrl *self)
{
    struct moving_sprite *ms = &self->target->base.base;
    struct sprite *s = &ms->base;

    self->deadline = gRoomFrameCount + 16;
    if (self->base.state == SWIM_STATE_TURN) {
        struct speed_table tbl = gSwimCtrlTurnSpeeds;
        ms->speedX = (self->mode == SWIM_MODE_TURN_LEFT) ? tbl.v[s->frame] : -tbl.v[s->frame];
        return;
    }

    Sprite_StartAnim(s, s->tag);
    SwimCtrl_SetState(self, SWIM_STATE_STROKE, SWIM_MODE_STROKE, CTRL_KEEP, CTRL_KEEP);

    switch (self->tilt) {
    case 1: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED / 4); ms->speedY = -SWIM_STROKE_SPEED; self->tilt = 0; break;
    case 2: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED / 2); ms->speedY = -SWIM_STROKE_SPEED; self->tilt = 3; break;
    case 4: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED); ms->speedY = -(SWIM_STROKE_SPEED / 2); self->tilt = 3; break;
    case 5: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED); ms->speedY = -(SWIM_STROKE_SPEED / 4); self->tilt = 6; break;
    case 7: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED); ms->speedY = SWIM_STROKE_SPEED / 4; self->tilt = 6; break;
    case 8: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED); ms->speedY = SWIM_STROKE_SPEED / 2; self->tilt = 9; break;
    case 10: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED / 2); ms->speedY = SWIM_STROKE_SPEED; self->tilt = 9; break;
    case 11: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED / 4); ms->speedY = SWIM_STROKE_SPEED; self->tilt = 12; break;
    case 6: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED); break;
    case 3: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED * 3 / 4); ms->speedY = -(SWIM_STROKE_SPEED * 3 / 4); break;
    case 0: ms->speedY = -SWIM_STROKE_SPEED; break;
    case 9: ms->speedX = SIGNED_X(s, SWIM_STROKE_SPEED * 3 / 4); ms->speedY = SWIM_STROKE_SPEED * 3 / 4; break;
    case 12: ms->speedY = SWIM_STROKE_SPEED; break;
    }
}

void SwimCtrl_StartSpin(struct swim_ctrl *self)
{
    u16 speed = SWIM_SPIN_SPEED;
    u8 flag = 0;
    struct moving_sprite *ms = &self->target->base.base;
    struct sprite *s = &ms->base;

    if (self->spinCooldown != 0)
        return;

    Audio_PlaySfx(gAudioContext, 9, 256);
    if ((ms->hitAxes & PART_DIR_X_MASK) && KeyInput_GetDpadDirection(gInput) <= 2)
        flag = 1;

    if (self->base.state == SWIM_STATE_TURN) {
        ms->speedX = flag ? 0 : ((self->mode == SWIM_MODE_SPIN_TURN_LEFT) ? -(s32)speed : (s32)speed);
        return;
    }

    SwimCtrl_SetState(self, SWIM_STATE_SPIN, SWIM_MODE_SPIN, 0, 24);
    switch (self->tilt) {
    case 6: ms->speedX = flag ? 0 : SIGNED_X(s, (s32)speed); break;
    case 3: ms->speedX = flag ? 0 : (SIGNED_X(s, (s32)speed) * 3 / 4); ms->speedY = -(s32)speed * 3 / 4; break;
    case 0: ms->speedY = -(s32)speed; break;
    case 9: ms->speedX = flag ? 0 : (SIGNED_X(s, (s32)speed) * 3 / 4); ms->speedY = (s32)speed * 3 / 4; break;
    case 12: ms->speedY = (s32)speed; break;
    }
}

void SwimCtrl_ApplySwimDrift(struct swim_ctrl *self)
{
    u16 mag = 300;
    u8 valB, valA, dir;

    if (self->base.state == SWIM_STATE_STROKE) {
        valB = 20; valA = 30;
    } else if (self->base.state == SWIM_STATE_SPIN) {
        valB = 20; valA = 32;
    } else {
        valB = 15; valA = 5;
    }

    dir = KeyInput_GetDpadDirection(gInput);
    if ((gRoomFrameCount & 0x7F) == 0 && RandRange(2) == 0) {
        struct sprite *s = &self->target->base.base.base;
        struct moving_sprite *obj = EntitySpawner_SpawnEffectPart(
            EntitySpawner_Get(), 40, 4, Q8_TO_INT(s->base.x), Q8_TO_INT(s->base.y) - 20, (s->mirror >> 4) & 1);
        if (obj != NULL)
            obj->base.base.flags &= ~(1 << ENTITY_BIT_VISIBLE);
    }

    switch (dir) {
    case 5: SwimCtrl_SetDriftX(0, valB * 3 / 4, -(s32)mag * 3 / 4); SwimCtrl_SetDriftY(0, valB * 3 / 4, -(s32)mag * 3 / 4); break;
    case 6: SwimCtrl_SetDriftX(0, valB * 3 / 4, mag * 3 / 4); SwimCtrl_SetDriftY(0, valB * 3 / 4, -(s32)mag * 3 / 4); break;
    case 8: SwimCtrl_SetDriftX(0, valB * 3 / 4, mag * 3 / 4); SwimCtrl_SetDriftY(0, valB * 3 / 4, mag * 3 / 4); break;
    case 7: SwimCtrl_SetDriftX(0, valB * 3 / 4, -(s32)mag * 3 / 4); SwimCtrl_SetDriftY(0, valB * 3 / 4, mag * 3 / 4); break;
    case 0: SwimCtrl_SetDriftY(0, valA, 0); SwimCtrl_SetDriftX(0, valA, 0); break;
    case 3: SwimCtrl_SetDriftX(0, valB, -(s32)mag); SwimCtrl_SetDriftY(0, valA, 0); break;
    case 4: SwimCtrl_SetDriftX(0, valB, mag); SwimCtrl_SetDriftY(0, valA, 0); break;
    case 1: SwimCtrl_SetDriftX(0, valA, 0); SwimCtrl_SetDriftY(0, valB, -(s32)mag); break;
    case 2: SwimCtrl_SetDriftX(0, valA, 0); SwimCtrl_SetDriftY(0, valB, mag); break;
    }
}
