#include "core.h"
#include "engine/util/math_util.h"
#include "game/entities/entity.h"

/* Clase Base de Controladores de Movimiento y Animación (Ctrl)
 * Gestiona estados de máquina, tablas de entradas de movimiento (`animSet`) y aplicación
 * de rampas de velocidad escaladas y orientadas a un MovingSprite.
 */

struct entry_set {
    s32 scale;
    const u8 (*entries)[2];
};

struct ctrl_full {
    struct moving_sprite *owner;
    const struct entry_set *animSet;
    s32 state;
    const struct ctrl_vtable *vtable;
};

extern const struct speed_ramp gCtrlMotionRecords[];

void Ctrl_SetMode(struct ctrl_full *self, s32 mode)
{
    self->state = mode;
}

void Ctrl_SetAnimSet(struct ctrl_full *self, const struct entry_set *set)
{
    self->animSet = set;
}

void Ctrl_SetTargetMotionY(struct ctrl_full *self, struct moving_sprite *part, const struct speed_ramp *ramp)
{
    (void)self;
    if ((s32)(part->sprite.mirror << 26) < 0) {
        s32 x = -ramp->start;
        s32 z = -ramp->target;
        s32 y = ramp->step;
        part->rampY.start = x;
        part->rampY.step = y;
        part->rampY.target = z;
    } else {
        part->rampY.start = ramp->start;
        part->rampY.step = ramp->step;
        part->rampY.target = ramp->target;
    }
}

void Ctrl_StartTargetMotionY(struct ctrl_full *self, struct moving_sprite *part, const struct speed_ramp *ramp)
{
    (void)self;
    if ((s32)(part->sprite.mirror << 26) < 0) {
        s32 x = -ramp->start;
        s32 z = -ramp->target;
        s32 y = ramp->step;
        part->speedY = x;
        part->rampY.start = x;
        part->rampY.step = y;
        part->rampY.target = z;
    } else {
        s32 x = ramp->start;
        part->speedY = x;
        part->rampY.start = x;
        part->rampY.step = ramp->step;
        part->rampY.target = ramp->target;
    }
}

void Ctrl_StartTargetMotionYFromSet(struct ctrl_full *self, struct moving_sprite *part, s32 index)
{
    const struct speed_ramp *rec = &gCtrlMotionRecords[self->animSet->entries[index][1]];
    Ctrl_StartTargetMotionY(self, part, rec);
}

void Ctrl_SetTargetMotionX(struct ctrl_full *self, struct moving_sprite *part, const s32 *vec)
{
    if ((s32)(part->sprite.mirror << 27) < 0) {
        part->rampX.start = -FixedMul(vec[0], self->animSet->scale);
        part->rampX.step = FixedMul(vec[1], self->animSet->scale);
        part->rampX.target = -FixedMul(vec[2], self->animSet->scale);
    } else {
        part->rampX.start = FixedMul(vec[0], self->animSet->scale);
        part->rampX.step = FixedMul(vec[1], self->animSet->scale);
        part->rampX.target = FixedMul(vec[2], self->animSet->scale);
    }
}

void Ctrl_StartTargetMotionX(struct ctrl_full *self, struct moving_sprite *part, const s32 *vec)
{
    if ((s32)(part->sprite.mirror << 27) < 0) {
        s32 x = -FixedMul(vec[0], self->animSet->scale);
        part->speedX = x;
        part->rampX.start = x;
        part->rampX.step = FixedMul(vec[1], self->animSet->scale);
        part->rampX.target = -FixedMul(vec[2], self->animSet->scale);
    } else {
        s32 x = FixedMul(vec[0], self->animSet->scale);
        part->speedX = x;
        part->rampX.start = x;
        part->rampX.step = FixedMul(vec[1], self->animSet->scale);
        part->rampX.target = FixedMul(vec[2], self->animSet->scale);
    }
}

void Ctrl_StartTargetMotionXFromSet(struct ctrl_full *self, struct moving_sprite *part, s32 index)
{
    const struct speed_ramp *rec = &gCtrlMotionRecords[self->animSet->entries[index][0]];
    Ctrl_StartTargetMotionX(self, part, &rec->start);
}

void Ctrl_HandleEvent(struct ctrl_full *self, s32 from, s32 event, s32 arg)
{
    (void)self;
    (void)from;
    (void)event;
    (void)arg;
}

s32 Ctrl_SetTargetAnim(struct ctrl_full *self, struct moving_sprite *part, s32 anim)
{
    s32 result = 0;
    (void)self;

    if (part->sprite.tag != anim) {
        part->sprite.tag = (u8)anim;
        part->sprite.stepTimer = 0;
        part->sprite.frame = 0;
        part->sprite.animDone = 0;
        part->sprite.base.f.b.bit3 = 0;
        result = 1;
    }
    return result;
}

void Ctrl_Attach(struct ctrl_full *self, struct moving_sprite *owner)
{
    self->owner = owner;
}

void Ctrl_Destroy(struct ctrl_full *self)
{
    (void)self;
}

void Ctrl_Init(struct ctrl_full *self)
{
    self->state = 0;
}

s32 Ctrl_GetMode(struct ctrl_full *self)
{
    return self->state;
}
