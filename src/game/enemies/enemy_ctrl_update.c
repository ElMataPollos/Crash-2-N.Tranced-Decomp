#include "game/enemies/enemy_ctrl.h"
#include "game/crash/player.h"
#include "game/level/spawners.h"
#include "game/level/level.h"
#include "game/level/bg_layer.h"
#include "engine/audio/audio.h"
#include "engine/util/util.h"
#include "engine/util/math_util.h"
#include "globals.h"

#define SFX_UNKNOWN_13 0x13
#define SFX_SAUCER_HUM 0x14
#define SFX_SAUCER_ATTACK 0x15
#define SFX_EXPLOSION 0x16
#define SFX_UNKNOWN_5A 0x5A
#define SFX_ENEMY_KNOCKED_AWAY 0x5B

s32 gHomingEnemyX;
s32 gHomingEnemyXSaved;
s32 gHomingEnemyY;
s32 gHomingEnemyYSaved;

static inline void MarkGone(struct moving_sprite *t)
{
    ENTITY_MARK_GONE(t->f.b.gone, t->id);
}

static inline void SetVelX(struct moving_sprite *t, s32 a, s32 b, s32 c)
{
    t->speedX = a;
    t->rampX.start = a;
    t->rampX.step = b;
    t->rampX.target = c;
}

static inline void SetVelY(struct moving_sprite *t, s32 a, s32 b, s32 c)
{
    t->speedY = a;
    t->rampY.start = a;
    t->rampY.step = b;
    t->rampY.target = c;
}

static inline void SetPos(struct moving_sprite *t, s32 x, s32 y)
{
    t->x = x;
    t->y = y;
}

static inline u32 TargetHit(struct moving_sprite *t)
{
    return Sprite_IsTouched((struct sprite *)t);
}

static inline struct moving_sprite *SpawnAt(s32 kind, s32 x, s32 y)
{
    return EntitySpawner_SpawnEffectPart(gEntitySpawner, kind, 2, x, y, 0);
}

void EnemyCtrl_Update(struct enemy_ctrl *self, struct moving_sprite *part)
{
    (void)part;

    switch (self->state) {
    case ENEMY_STATE_STILL:
    case ENEMY_STATE_UNK12:
        break;

    case ENEMY_STATE_SWOOP:
        if (self->target->y >= self->baseY) {
            if (self->target->speedX == 0 && self->target->speedY != 0) {
                EnemyCtrl_SetMotionY(self, 0);
            } else if (self->target->speedX < 0) {
                if (self->target->animDone)
                    EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
                if (Sprite_IsOnScreen((struct sprite *)self->target) == 0) {
                    struct moving_sprite *t;
                    SetPos(self->target, self->baseX, self->baseY - INT_TO_Q8(100));
                    EnemyCtrl_SetMotionX(self, 0);
                    t = self->target;
                    SetVelY(t, 0x80, 0, 0x80);
                    t->f.b.active = 1;
                }
            } else {
                EnemyCtrl_UpdateTriggerBox(self);
            }
        }
        if (self->target->frame == 0 && self->target->stepTimer == 0 && Sprite_IsOnScreen((struct sprite *)self->target))
            PlaySfx(SFX_UNKNOWN_13, 0x100);
        break;

    case ENEMY_STATE_FALL:
        {
            struct moving_sprite *t = self->target;
            s32 y = t->y;

            if (y > INT_TO_Q8(gLevelLayers->layer0->heightPx) - INT_TO_Q8(30)) {
                t->f.b.collides = 0;
                struct moving_sprite *t2 = self->target;
                y = t2->y;
                if (y > INT_TO_Q8(gLevelLayers->layer0->heightPx) + INT_TO_Q8(30))
                    MarkGone(t2);
            } else if (t->hitAxes == PART_DIR_DOWN) {
                SetVelY(t, 0, 0, 0);
            } else {
                SetVelY(t, INT_TO_Q8(4), 0, INT_TO_Q8(4));
            }
        }
        break;

    case ENEMY_STATE_SAUCER:
        {
            struct moving_sprite *t = self->target;
            s32 x = Q8_TO_INT(t->x);
            s32 y = Q8_TO_INT(t->y);
            struct player *p = gPlayer;
            s32 dx = ABS_BRANCHLESS(x - Q8_TO_INT(p->x));
            s32 d = ABS_BRANCHLESS(y - Q8_TO_INT(p->y));
            s32 vol;

            LIMIT_MIN(d, dx);
            d = CLAMP_MIN(d, 0x20);
            LIMIT_MAX(d, 0xa0);
            vol = 0x100 - (d - 0x20) * 2;
            PlayAmbientSfx(SFX_SAUCER_HUM, 8, vol, FALSE);
        }
        {
            struct moving_sprite *t = self->target;
            if (t->animDone && self->mode == ENEMY_MODE_ATTACK_START) {
                struct moving_sprite *pop = EntitySpawner_LaunchEffectPart(gEntitySpawner, 0x1d, 0, 0, 0x2b, 0, t);
                pop->f.flags |= ENTITY_FLAG_CONTACT;
                pop->f.flags &= ~ENTITY_FLAG_VULNERABLE;
                self->popup = pop;
                pop->kind = EVENT_HIT_ELECTRIC;
                PlaySfx(SFX_SAUCER_ATTACK, 0x100);
            } else if (self->target->animDone && self->mode == ENEMY_MODE_ATTACK_END) {
                if (self->popup) {
                    MarkGone(self->popup);
                    self->popup = NULL;
                }
            }
        }
        EnemyCtrl_UpdatePatrol(self);
        EnemyCtrl_UpdateAttackCycle(self);
        if (self->mode == ENEMY_MODE_TURN) {
            struct moving_sprite *t = self->target;
            u32 m = t->mirrorFlags.mirrorX;
            t->mirrorFlags.mirrorX = !m;
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_NORMAL);
            EnemyCtrl_SetMotionX(self, 1);
        } else if (self->mode == ENEMY_MODE_ATTACK_TURN) {
            struct moving_sprite *t = self->target;
            u32 m = t->mirrorFlags.mirrorX;
            t->mirrorFlags.mirrorX = !m;
            EnemyCtrl_SetAnimMode(self, ENEMY_MODE_ATTACK);
            struct moving_sprite *t2 = self->target;
            t2->frame = t2->bank->anims[t2->tag].frameCount - 1;
            EnemyCtrl_SetMotionX(self, 1);
        }
        if (self->popup)
            self->popup->x = self->target->x;
        break;

    case ENEMY_STATE_TRIGGER:
        EnemyCtrl_UpdateTriggerBox(self);
        break;

    case ENEMY_STATE_PATROL:
        EnemyCtrl_UpdatePatrol(self);
        break;

    case ENEMY_STATE_PATROL_ATTACK:
        EnemyCtrl_UpdatePatrol(self);
        /* fallthrough */
    case ENEMY_STATE_ATTACK_CYCLE:
        EnemyCtrl_UpdateAttackCycle(self);
        break;

    case ENEMY_STATE_ATTACK_OSCILLATE:
        EnemyCtrl_UpdateAttackCycle(self);
        EnemyCtrl_UpdateOscillateY(self);
        break;

    case ENEMY_STATE_BOB:
        EnemyCtrl_UpdateBob(self);
        break;

    case ENEMY_STATE_FLIP_CYCLE:
        EnemyCtrl_UpdateFlipCycle(self);
        break;

    case ENEMY_STATE_HOP:
        EnemyCtrl_UpdateHop(self);
        break;

    case ENEMY_STATE_HOME_X_OSCILLATE:
        if (!gHomingEnemyXSaved) {
            s32 x = self->target->x;
            gHomingEnemyX = x;
            gHomingEnemyXSaved = 1;
        }
        if (!gHomingEnemyYSaved) {
            s32 y = self->target->y;
            gHomingEnemyY = y;
            gHomingEnemyYSaved = 1;
        }
        EnemyCtrl_UpdateHomingX(self);
        EnemyCtrl_UpdateOscillateX(self);
        {
            struct moving_sprite *t = self->target;
            s32 x, y;
            x = t->x;
            gHomingEnemyX = x;
            y = t->y;
            gHomingEnemyY = y;
        }
        break;

    case ENEMY_STATE_HOME:
        EnemyCtrl_UpdateHomingX(self);
        EnemyCtrl_UpdateHomingY(self);
        if (TargetHit(self->target) && self->kind == ENEMY_KIND_SEA_MINE) {
            EnemyCtrl_HandleEvent(self, 0, EVENT_HIT, 0);
            PlaySfx(SFX_EXPLOSION, 0x100);
        }
        break;

    case ENEMY_STATE_PATROL_HOME_Y:
        EnemyCtrl_UpdatePatrol(self);
        /* fallthrough */
    case ENEMY_STATE_HOME_Y:
        EnemyCtrl_UpdateHomingY(self);
        break;

    case ENEMY_STATE_ATTACK_SHOOT:
        EnemyCtrl_UpdateAttackCycle(self);
        EnemyCtrl_UpdateShooter(self);
        break;
    }
}

void EnemyCtrl_HandleEvent(struct enemy_ctrl *self, s32 from, s32 event, s32 arg)
{
    (void)from;
    (void)arg;

    if (gPlayer->ctrlMode == PLAYER_CTRL_MODE_SWIM) {
        MarkGone(self->target);
        SpawnAt(0x28, Q8_TO_INT(self->target->x), Q8_TO_INT(self->target->y));
        PlaySfx(SFX_UNKNOWN_5A, 0x80);
        return;
    }

    if (self->popup) {
        MarkGone(self->popup);
        self->popup = NULL;
    }

    switch (event) {
    case EVENT_ATTACK_SPIN:
    case EVENT_ATTACK_SLIDE:
        {
            struct knocked_enemy_ctrl *knocked = CreateKnockedEnemyCtrl();
            struct moving_sprite *part = self->target;
            struct moving_sprite *t;
            s32 a, v;

            part->mover = (struct ctrl *)knocked;
            knocked->base.owner = (struct sprite_obj *)part;
            self->target->f.b.collides = 0;
            t = self->target;

            if ((a = t->x) > gPlayer->x)
                SetVelX(t, INT_TO_Q8(16), 0, INT_TO_Q8(24));
            else
                SetVelX(t, -INT_TO_Q8(16), 0, -INT_TO_Q8(24));

            v = (RandRange(3) << 9) - 0x200;
            struct moving_sprite *t2 = self->target;
            SetVelY(t2, v, 0, v);
            t2->f.b.visible = 0;
            PlaySfx(SFX_ENEMY_KNOCKED_AWAY, 0x80);
            DestroyEnemyCtrl(self);
        }
        break;

    case EVENT_HIT:
    case EVENT_ATTACK_BODY_SLAM:
    case EVENT_ATTACK_SUPER_BODY_SLAM:
        {
            struct moving_sprite *obj = SpawnAt(0x29, Q8_TO_INT(self->target->x), Q8_TO_INT(self->target->y));
            s32 mode = OAM_OBJ_MODE_SEMI_TRANSPARENT;
            obj->f.b.visible = 0;
            obj->mirrorFlags.gfxMode = mode;
            Entity_MarkGone((struct entity *)self->target);
        }
        break;
    }
}
