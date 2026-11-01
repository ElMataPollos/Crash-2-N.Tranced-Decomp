#include "game/enemies/enemy_ctrl.h"
#include "game/crash/player.h"
#include "game/level/spawners.h"
#include "game/level/level.h"
#include "engine/audio/audio.h"
#include "engine/util/util.h"
#include "engine/util/math_util.h"
#include "engine/sys/memory.h"
#include "globals.h"

/* Sound effects constants */
#define SFX_CRUSHER_SLAM 0x08
#define SFX_UNKNOWN_09 0x09
#define SFX_UNKNOWN_23 0x23
#define SFX_FLAMETHROWER 0x24

/*
 * EnemyCtrl implementation for Crash 2: N-Tranced GBA decompilation.
 */

static inline struct moving_sprite *SpawnPart(s32 a, s32 b, s32 c, s32 d, s32 e, struct moving_sprite *f)
{
    struct moving_sprite *obj = EntitySpawner_LaunchEffectPart(gEntitySpawner, a, b, c, d, e, f);
    obj->f.b.visible = 1;
    obj->f.b.vulnerable = 0;
    return obj;
}

void EnemyCtrl_SetMotionY(struct enemy_ctrl *self, s32 mode)
{
    self->modeA = mode;
    Ctrl_StartTargetMotionYFromSet((struct ctrl *)self, (struct moving_sprite *)self->target, mode);
}

void EnemyCtrl_SetMotionX(struct enemy_ctrl *self, s32 mode)
{
    self->modeB = mode;
    Ctrl_StartTargetMotionXFromSet((struct ctrl *)self, (struct moving_sprite *)self->target, mode);
}

void EnemyCtrl_SetAnimMode(struct enemy_ctrl *self, s32 mode)
{
    self->mode = mode;
    Ctrl_SetTargetAnim((struct ctrl *)self, (struct moving_sprite *)self->target, self->anims[mode]);
}

void EnemyCtrl_UpdateOscillateX(struct enemy_ctrl *self)
{
    const s16 *table = gSineTable;
    u32 t = INT_TO_Q8(gRoomFrameCount) / self->period;

    Sprite_SetPos((struct sprite *)self->target,
                  self->baseX + table[(t + 0x100 - self->phase) & 0xff] * self->amplitude,
                  self->target->y);
}

void EnemyCtrl_UpdateBob(struct enemy_ctrl *self)
{
    struct moving_sprite *part = self->target;
    s32 x = part->x;

    Sprite_SetPos((struct sprite *)part, x,
                  self->baseY + gSineTable[(gRoomFrameCount / 2 + 0x100 - self->phase) & 0xff] * self->amplitude);
}

void EnemyCtrl_UpdateOscillateY(struct enemy_ctrl *self)
{
    struct moving_sprite *part = self->target;
    const s16 *table = gSineTable;
    s32 x = part->x;
    u32 t = INT_TO_Q8(gRoomFrameCount) / self->period;

    Sprite_SetPos((struct sprite *)part, x,
                  self->baseY + table[(t + 0x100 - self->phase) & 0xff] * self->amplitude);
}

void EnemyCtrl_Reset(struct enemy_ctrl *self)
{
    self->target = NULL;
    self->anims = NULL;
    self->base.animSet = &gEnemyCtrlMotionSet;
    self->popup = NULL;
}

void EnemyCtrl_SetOscillator(struct enemy_ctrl *self, s32 period, s32 phase, s32 amplitude)
{
    self->period = period;
    self->phase = phase;
    self->amplitude = amplitude;
}

void EnemyCtrl_SetShotPeriod(struct enemy_ctrl *self, s32 period, s32 phase)
{
    self->shotPeriod = period;
    self->shotPhase = phase;
}

void EnemyCtrl_SetAttackTiming(struct enemy_ctrl *self, s32 idleTime, s32 attackTime, s32 cycleOffset)
{
    self->idleTime = idleTime;
    self->attackTime = attackTime;
    self->cycleOffset = cycleOffset;
}

void EnemyCtrl_SetTriggerBox(struct enemy_ctrl *self, s32 l, s32 t, s32 r, s32 b)
{
    self->boxL = l;
    self->boxR = r;
    self->boxT = t;
    self->boxB = b;
}

void EnemyCtrl_SetModeTable(struct enemy_ctrl *self, const s32 *anims)
{
    self->anims = anims;
}

void EnemyCtrl_SetKind(struct enemy_ctrl *self, s32 kind)
{
    self->kind = kind;
}

void EnemyCtrl_Attach(struct enemy_ctrl *self, struct moving_sprite *part)
{
    self->target = part;
}

void EnemyCtrl_UpdateAttackCycle(struct enemy_ctrl *self)
{
    switch (self->mode) {
    case ENEMY_MODE_NORMAL:
        if (self->attackTime > 0 &&
            (gRoomFrameCount + (self->idleTime + self->attackTime) * 2 - self->cycleOffset - self->idleTime) %
             (self->idleTime + self->attackTime) == 0) {
            if (self->anims[ENEMY_MODE_ATTACK_START] != ENEMY_ANIM_NONE)
                EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK_START);
            else
                EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK);

            if (self->kind == ENEMY_KIND_PENGUIN) {
                EnemyCtrl_SetMotionX(self, 0);
            } else if (self->kind == ENEMY_KIND_WOODEN_CRUSHER || self->kind == ENEMY_KIND_PISTON_CRUSHER) {
                self->target->f.b.solid = 0;
            }
        }
        break;

    case ENEMY_MODE_ATTACK:
        if (self->idleTime > 0 &&
            (gRoomFrameCount + self->idleTime + self->attackTime - self->cycleOffset) %
             (self->idleTime + self->attackTime) == 0) {
            if (self->anims[ENEMY_MODE_ATTACK_END] != ENEMY_ANIM_NONE)
                EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK_END);
            else
                EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        }
        break;

    case ENEMY_MODE_ATTACK_START:
        if (self->target->animDone) {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK);
            if (self->kind == ENEMY_KIND_WOODEN_CRUSHER || self->kind == ENEMY_KIND_PISTON_CRUSHER) {
                self->target->f.b.solid = 1;
                PlaySfx(SFX_CRUSHER_SLAM, 0x100);
            } else if (self->kind == ENEMY_KIND_PENGUIN) {
                PlaySfx(SFX_UNKNOWN_09, 0x100);
            }
        }
        if (self->kind == ENEMY_KIND_FLAMETHROWER_LAB_ASSISTANT &&
            self->target->frame == 9 && self->target->stepTimer == 0) {
            SpawnPart(0x17, 4, -0x2d, 2, 0, self->target)->kind = EVENT_HIT_FIRE;
            PlaySfx(SFX_FLAMETHROWER, 0x100);
        }
        break;

    case ENEMY_MODE_ATTACK_END:
        if (self->target->animDone) {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
            if (self->kind != ENEMY_KIND_PENGUIN)
                break;
            EnemyCtrl_SetMotionX(self, 1);
        }
        if (self->kind == ENEMY_KIND_PENGUIN && self->target->frame == 8 && self->target->stepTimer == 0)
            PlaySfx(SFX_UNKNOWN_23, 0x100);
        break;
    }
}

void EnemyCtrl_UpdateTriggerBox(struct enemy_ctrl *self)
{
    s32 m;
    struct aabb box;
    s32 x, y, w, h;

    if (self->kind == ENEMY_KIND_VULTURE) {
        struct moving_sprite *part = self->target;
        if (part->y < self->baseY) {
            Sprite_SetPos((struct sprite *)part, part->x, self->baseY);
            EnemyCtrl_SetMotionY(self, 0);
        }
    }

    switch (m = self->mode) {
    case ENEMY_MODE_NORMAL:
        x = Q8_TO_INT(self->target->x);
        y = Q8_TO_INT(self->target->y);
        w = self->boxR - self->boxL;
        h = self->boxB - self->boxT;
        SetAabbPos(&box, x + self->boxL, y + self->boxT);
        SetAabbSize(&box, w, h);

        if ((s32)(self->target->mirror << 27) < 0)
            box.x = Q8_TO_INT(self->target->x) * 2 - (box.x + box.w);

        if (Player_TouchesBox(gPlayer, &box)) {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_STRIKE);
            if (self->kind == ENEMY_KIND_VULTURE) {
                struct moving_sprite *part = self->target;
                s32 a = INT_TO_Q8(3);
                s32 b = Q8(0.125);
                s32 c;

                part->speedY = a;
                part->rampY.start = a;
                part->rampY.step = b;
                part->rampY.target = m;

                c = -INT_TO_Q8(2);
                part->speedX = m;
                part->rampX.start = m;
                part->rampX.step = b;
                part->rampX.target = c;
            }
        }
        break;

    case ENEMY_MODE_STRIKE:
        if (self->target->animDone)
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;
    }
}

static inline void SetVelX(struct moving_sprite *t, s32 v, s32 w)
{
    t->speedX = v;
    t->rampX.start = v;
    t->rampX.step = w;
    t->rampX.target = v;
}

static inline void SetVelY(struct moving_sprite *t, s32 v, s32 w)
{
    t->speedY = v;
    t->rampY.start = v;
    t->rampY.step = w;
    t->rampY.target = v;
}

void EnemyCtrl_SetState(struct enemy_ctrl *self, s32 newState)
{
    self->state = newState;
    switch (newState) {
    case ENEMY_STATE_FALL:
        {
            struct moving_sprite *part = self->target;
            SetVelX(part, -Q8(1.5), 0);
            SetVelY(part, INT_TO_Q8(4), 0);
            part->f.b.collides = 1;
        }
        break;

    case ENEMY_STATE_BOB:
    case ENEMY_STATE_HOME_X_OSCILLATE:
    case ENEMY_STATE_HOME_Y:
    case ENEMY_STATE_HOME:
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;

    case ENEMY_STATE_PATROL:
    case ENEMY_STATE_PATROL_HOME_Y:
        EnemyCtrl_SetMotionX(self, 1);
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;

    case ENEMY_STATE_PATROL_ATTACK:
    case ENEMY_STATE_SAUCER:
        EnemyCtrl_SetMotionX(self, 1);
        /* fallthrough */
    case ENEMY_STATE_ATTACK_CYCLE:
    case ENEMY_STATE_ATTACK_OSCILLATE:
    case ENEMY_STATE_ATTACK_SHOOT:
        if (self->cycleOffset >= self->idleTime) {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK);
            struct moving_sprite *part = self->target;
            part->frame = part->bank->anims[part->tag].frameCount - 1;
        } else {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
            if (self->kind == ENEMY_KIND_STATIONARY_SPACE_ENEMY) {
                struct moving_sprite *part = self->target;
                part->frame = part->bank->anims[part->tag].frameCount - 1;
            }
        }
        break;

    case ENEMY_STATE_STILL:
    case ENEMY_STATE_TRIGGER:
    case ENEMY_STATE_SWOOP:
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;

    case ENEMY_STATE_HOP:
        EnemyCtrl_SetMotionX(self, 3);
        EnemyCtrl_SetMotionY(self, 3);
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;

    case ENEMY_STATE_FLIP_CYCLE:
        EnemyCtrl_SetMotionX(self, 2);
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        self->counter = 0;
        break;

    case ENEMY_STATE_UNK12:
        break;
    }

    self->baseX = self->target->x;
    self->baseY = self->target->y;
}

void EnemyCtrl_SetRangeXSpeed(struct enemy_ctrl *self, s32 radius, s32 newSpeed, s32 newAccel)
{
    s32 x = self->target->x;
    self->rangeX[0] = x - INT_TO_Q8(radius);
    self->rangeX[1] = self->target->x + INT_TO_Q8(radius);
    self->accel = newAccel;
    self->speed = newSpeed;
}

void EnemyCtrl_SetRangeYSpeed(struct enemy_ctrl *self, s32 radius, s32 newSpeed, s32 newAccel)
{
    s32 y = self->target->y;
    self->rangeY[1] = y - INT_TO_Q8(radius);
    self->rangeY[0] = self->target->y + INT_TO_Q8(radius);
    self->accel = newAccel;
    self->speed = newSpeed;
}

void EnemyCtrl_SetRangeX(struct enemy_ctrl *self, s32 radius)
{
    s32 x = self->target->x;
    self->rangeX[0] = x - INT_TO_Q8(radius);
    self->rangeX[1] = self->target->x + INT_TO_Q8(radius);
}

s32 GetSfxVolumeAt(s32 x, s32 y)
{
    struct player *p = gPlayer;
    s32 dx = ABS_BRANCHLESS(x - Q8_TO_INT(p->x));
    s32 d = ABS_BRANCHLESS(y - Q8_TO_INT(p->y));

    LIMIT_MIN(d, dx);
    d = CLAMP_MIN(d, 0x20);
    LIMIT_MAX(d, 0xa0);
    return 0x100 - (d - 0x20) * 2;
}

struct enemy_ctrl *CreateEnemyCtrl(void)
{
    struct enemy_ctrl *self = (struct enemy_ctrl *)Alloc(sizeof(struct enemy_ctrl));
    if (self) {
        InitCtrl((struct ctrl *)self);
        EnemyCtrl_Reset(self);
    }
    return self;
}

void DestroyEnemyCtrl(struct enemy_ctrl *self)
{
    if (self) {
        DestroyCtrl((struct ctrl *)self);
        Free(self);
    }
}
