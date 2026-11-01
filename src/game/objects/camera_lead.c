#include "core.h"
#include "game/objects/platform.h"
#include "game/level/camera.h"
#include "game/level/level_state.h"

/* Objeto Guía de Cámara para Secciones de Vehículo Hover (CameraLead) */

extern struct camera_follow *gCamera;

void CameraLead_SetUnk32(struct camera_lead *self)
{
    ((u8 *)&self->base.base.frame)[2] = 1;
}

void CameraLead_Reset(struct camera_lead *self)
{
    u16 hidden = (self->base.base.base.flags >> (16 + ENTITY_BIT2_HIDDEN)) & 1;
    s32 off = INT_TO_Q8(30);

    if (!hidden)
        Sprite_ToggleHidden(&self->base.base);
    gCamera->target = &self->base.base.base;

    self->base.base.base.x = gPlayer->sprite.base.base.x + off;
    self->base.base.base.y = gPlayer->sprite.base.base.y;
    self->base.base.base.flags |= (1 << ENTITY_BIT_ACTIVE);
    self->targetOffset = off;
    self->offset = off;
}

void CameraLead_Update(struct camera_lead *self)
{
    s32 cur, tgt;

    MovingSprite_Update(&self->base);
    self->base.dir = 1;
    self->base.hitAxes = 0;

    cur = self->offset;
    tgt = self->targetOffset;
    if (cur < tgt) {
        cur += INT_TO_Q8(2);
        self->offset = (cur > tgt) ? tgt : cur;
    } else if (cur > tgt) {
        cur -= INT_TO_Q8(2);
        self->offset = (cur < tgt) ? tgt : cur;
    }

    self->base.base.base.x = gPlayer->sprite.base.base.x + self->offset;
    self->base.base.base.y = gPlayer->sprite.base.base.y;
    self->base.speedX = gPlayer->sprite.speedX;
}

void CameraLead_Destroy(struct camera_lead *self)
{
    gCamera->target = &gPlayer->sprite.base.base;
    MovingSprite_Destroy(&self->base);
}

void CameraLead_Init(struct camera_lead *self)
{
    MovingSprite_Init(&self->base);
    CameraLead_Reset(self);
}

void CameraLead_SetOffset(struct camera_lead *self, s32 v)
{
    if (v > INT_TO_Q8(50))
        v = INT_TO_Q8(50);
    else if (v <= INT_TO_Q8(10) - 1)
        v = INT_TO_Q8(10);
    self->targetOffset = v;
}

s32 CameraLead_GetOffset(struct camera_lead *self)
{
    return self->targetOffset;
}
