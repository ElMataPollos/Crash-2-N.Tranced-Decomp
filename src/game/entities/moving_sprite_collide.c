#include "core.h"
#include "game/entities/entity.h"

/* Eventos, Clasificación de Contacto y Accesores de Movimiento de MovingSprite
 * Despacha eventos hacia el controlador asociado (`mover`), clasifica impactos entre hitbox de ataque
 * y de cuerpo, y expone los accesores de velocidad, rampas de aceleración y máscara de colisión.
 */

void MovingSprite_HandleEvent(struct moving_sprite *self, s32 from, s32 event, s32 arg)
{
    if (self->mover != NULL) {
        self->mover->vtable->HandleEvent(self->mover, self, from, event, arg);
    }
}

s32 MovingSprite_ClassifyContact(struct moving_sprite *self, struct aabb *region)
{
    struct aabb box = Sprite_GetAttackBox(&self->sprite);
    s32 result;

    if (AabbOverlaps(&box, region) != 0) {
        result = 2;
    } else {
        box = Sprite_GetBodyBox(&self->sprite);
        result = AabbOverlaps(&box, region);
        if (result != 0) {
            s32 vulnerable = (self->sprite.base.f.bytes.flags2 >> ENTITY_BIT2_VULNERABLE) & 1;
            if (!vulnerable)
                result = 2;
        }
    }
    return result;
}

s32 MovingSprite_CheckPlayerContact(struct moving_sprite *self)
{
    self->sprite.base.vtable->TouchPlayer(self);
    return 0;
}

s32 MovingSprite_GetHitMask(struct moving_sprite *self) { return self->hitMask; }
s32 MovingSprite_HasHitMask(struct moving_sprite *self) { return (u32)(-self->hitMask | self->hitMask) >> 31; }
void MovingSprite_ClearHitMask(struct moving_sprite *self) { self->hitMask = 0; }
void MovingSprite_AddHitMask(struct moving_sprite *self, s32 mask) { self->hitMask |= mask; }
void MovingSprite_SetHitAxes(struct moving_sprite *self, u8 value) { self->hitAxes = value; }
u8 MovingSprite_GetHitAxes(struct moving_sprite *self) { return self->hitAxes; }
void MovingSprite_SetSpeedY(struct moving_sprite *self, s32 value) { self->speedY = value; }
void MovingSprite_SetSpeedX(struct moving_sprite *self, s32 value) { self->speedX = value; }
s32 MovingSprite_GetSpeedX(struct moving_sprite *self) { return self->speedX; }
s32 MovingSprite_GetSpeedY(struct moving_sprite *self) { return self->speedY; }
struct ctrl *MovingSprite_GetCtrl(struct moving_sprite *self) { return self->mover; }

void MovingSprite_AttachCtrl(struct moving_sprite *self, struct ctrl *ctrl)
{
    self->mover = ctrl;
    ctrl->vtable->Attach(ctrl, self);
}

void MovingSprite_StartMotionY(struct moving_sprite *self, s32 speed, s32 step, s32 target)
{
    self->speedY = speed;
    self->rampY.start = speed;
    self->rampY.step = step;
    self->rampY.target = target;
}

void MovingSprite_SetMotionY(struct moving_sprite *self, s32 start, s32 step, s32 target)
{
    self->rampY.start = start;
    self->rampY.step = step;
    self->rampY.target = target;
}

void MovingSprite_StartMotionX(struct moving_sprite *self, s32 speed, s32 step, s32 target)
{
    self->speedX = speed;
    self->rampX.start = speed;
    self->rampX.step = step;
    self->rampX.target = target;
}

void MovingSprite_SetMotionX(struct moving_sprite *self, s32 start, s32 step, s32 target)
{
    self->rampX.start = start;
    self->rampX.step = step;
    self->rampX.target = target;
}

u8 MovingSprite_GetProbeTries(struct moving_sprite *self)
{
    return self->probeTries;
}
