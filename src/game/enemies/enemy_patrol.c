#include "game/enemies/enemy_ctrl.h"
#include "engine/util/math_util.h"

void EnemyCtrl_UpdatePatrol(struct enemy_ctrl *self)
{
    struct moving_sprite *part;
    s32 t;
    s32 steps;

    switch (self->mode) {
    case ENEMY_MODE_NORMAL:
        if (((s32)(self->target->mirror << 27) < 0 && self->target->x < self->rangeX[0]) ||
            ((s8)(self->target->mirror << 3) >= 0 && self->target->x > self->rangeX[1])) {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_TURN);
            EnemyCtrl_SetMotionX(self, 0);
        }
        break;

    case ENEMY_MODE_TURN:
        if (self->target->animDone) {
            u32 m = self->target->mirrorFlags.mirrorX;
            self->target->mirrorFlags.mirrorX = !m;
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
            EnemyCtrl_SetMotionX(self, 1);
            if (self->kind == ENEMY_KIND_PENGUIN) {
                part = self->target;
                t = 8;
                steps = part->bank->anims[part->tag].frameCount;
                CLAMP_INDEX(t, steps);
                part->frame = t;
            }
        }
        break;

    case ENEMY_MODE_ATTACK:
        if (((s32)(self->target->mirror << 27) < 0 && self->target->x < self->rangeX[0]) ||
            ((s8)(self->target->mirror << 3) >= 0 && self->target->x > self->rangeX[1])) {
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK_TURN);
            EnemyCtrl_SetMotionX(self, 0);
        }
        break;

    case ENEMY_MODE_ATTACK_TURN:
        if (self->target->animDone) {
            u32 m = self->target->mirrorFlags.mirrorX;
            self->target->mirrorFlags.mirrorX = !m;
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK);
            EnemyCtrl_SetMotionX(self, 1);
        }
        break;
    }
}
