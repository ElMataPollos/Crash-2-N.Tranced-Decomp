#include "game/enemies/enemy_ctrl.h"
#include "game/crash/player.h"
#include "engine/audio/audio.h"
#include "globals.h"

#define SFX_ENEMY_HOP 0x18

#define SET_VEL(v, a_, b_) \
    {                      \
        s32 a = (a_);      \
        s32 b = (b_);      \
        (v).start = a;     \
        (v).step = b;      \
        (v).target = a;    \
    }

void EnemyCtrl_UpdateHomingX(struct enemy_ctrl *self)
{
    struct moving_sprite *part = self->target;
    s32 x = part->x;
    s32 d = x - gPlayer->x;

    if (d > 20) {
        if (x < self->rangeX[0])
            SET_VEL(part->rampX, 0, 0x10)
        else
            SET_VEL(part->rampX, -self->speed, self->accel)
    } else if (d < -20) {
        if (x > self->rangeX[1])
            SET_VEL(part->rampX, 0, 0x10)
        else
            SET_VEL(part->rampX, self->speed, self->accel)
    } else {
        SET_VEL(part->rampX, 0, self->accel)
    }
}

void EnemyCtrl_UpdateHomingY(struct enemy_ctrl *self)
{
    struct moving_sprite *part = self->target;
    s32 y = part->y;
    s32 d = y - gPlayer->y;

    if (d > 20) {
        if (y < self->rangeY[1])
            SET_VEL(part->rampY, 0, 0x10)
        else
            SET_VEL(part->rampY, -self->speed, self->accel)
    } else if (d < -20) {
        if (y > self->rangeY[0])
            SET_VEL(part->rampY, 0, 0x10)
        else
            SET_VEL(part->rampY, self->speed, self->accel)
    } else {
        SET_VEL(part->rampY, 0, self->accel)
    }
}

void EnemyCtrl_UpdateHop(struct enemy_ctrl *self)
{
    struct moving_sprite *t;

    if (self->target->y < self->baseY)
        return;

    EnemyCtrl_SetMotionX(self, 0);
    EnemyCtrl_SetMotionY(self, 0);
    t = self->target;
    Sprite_SetPos((struct sprite *)t, t->x, self->baseY);

    if (t->animDone) {
        switch (self->mode) {
        case ENEMY_MODE_NORMAL:
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_TURN);
            break;
        case ENEMY_MODE_TURN:
            {
                u32 m = t->mirrorFlags.mirrorX;
                t->mirrorFlags.mirrorX = !m;
            }
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
            break;
        }
    } else if (t->frame == 8 && t->stepTimer == 0) {
        switch (self->mode) {
        case ENEMY_MODE_NORMAL:
            EnemyCtrl_SetMotionX(self, 3);
            EnemyCtrl_SetMotionY(self, 3);
            PlaySfx(SFX_ENEMY_HOP, 0x100);
            break;
        case ENEMY_MODE_TURN:
            EnemyCtrl_SetMotionX(self, 0);
            EnemyCtrl_SetMotionY(self, 3);
            PlaySfx(SFX_ENEMY_HOP, 0x100);
            break;
        }
    }
}

void EnemyCtrl_UpdateFlipCycle(struct enemy_ctrl *self)
{
    struct moving_sprite *part = self->target;

    if (!part->animDone)
        return;

    switch (self->mode) {
    case ENEMY_MODE_NORMAL:
        if (self->counter & 1) {
            u32 m = part->mirrorFlags.mirrorX;
            part->mirrorFlags.mirrorX = !m;
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_TURN);
        } else {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK_TURN);
        }
        EnemyCtrl_SetMotionX(self, 0);
        EnemyCtrl_SetMotionY(self, 0);
        break;

    case ENEMY_MODE_TURN:
        self->counter = (self->counter + 1) % 4;
        EnemyCtrl_SetMotionX(self, 2);
        EnemyCtrl_SetMotionY(self, 2);
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;

    case ENEMY_MODE_ATTACK_TURN:
        {
            u32 m = part->mirrorFlags.mirrorY;
            part->mirrorFlags.mirrorY = !m;
        }
        self->counter = (self->counter + 1) % 4;
        EnemyCtrl_SetMotionX(self, 2);
        EnemyCtrl_SetMotionY(self, 2);
        EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
        break;
    }
}
