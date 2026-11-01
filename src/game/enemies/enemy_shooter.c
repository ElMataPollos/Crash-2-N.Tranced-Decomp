#include "game/enemies/enemy_ctrl.h"
#include "game/level/spawners.h"
#include "globals.h"

void EnemyCtrl_UpdateShooter(struct enemy_ctrl *self)
{
    struct moving_sprite *part;
    struct moving_sprite *shot;

    if ((gRoomFrameCount + self->shotPeriod - self->shotPhase) % self->shotPeriod == 0) {
        switch (self->mode) {
        case ENEMY_MODE_NORMAL:
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_STRIKE);
            break;
        case ENEMY_MODE_ATTACK:
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK_STRIKE);
            break;
        }
        return;
    }

    part = self->target;
    if (part->animDone != 0) {
        switch (self->mode) {
        case ENEMY_MODE_STRIKE:
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
            break;
        case ENEMY_MODE_ATTACK_STRIKE:
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK);
            break;
        }
        return;
    }

    shot = NULL;
    switch (self->mode) {
    case ENEMY_MODE_STRIKE:
        if (part->frame == 0xa && part->stepTimer == 0) {
            shot = EntitySpawner_LaunchEffectPart(gEntitySpawner, 0xc, 6, 0, -0xa, 0x400, part);
            shot->f.flags |= ENTITY_FLAG_CONTACT;
            shot->f.flags &= ~ENTITY_FLAG_VULNERABLE;
        }
        break;
    case ENEMY_MODE_ATTACK_STRIKE:
        if (part->frame == 8 && part->stepTimer == 0) {
            shot = EntitySpawner_LaunchEffectPart(gEntitySpawner, 0xc, 6, 0, 8, 0x400, part);
            shot->f.flags |= ENTITY_FLAG_CONTACT;
            shot->f.flags &= ~ENTITY_FLAG_VULNERABLE;
        }
        break;
    }
    if (shot != NULL)
        shot->kind = EVENT_HIT_DART;
}
