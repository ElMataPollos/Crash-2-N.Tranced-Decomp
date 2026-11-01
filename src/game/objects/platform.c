#include "core.h"
#include "game/objects/platform.h"

/* Métodos Base de Plataforma (Platform) */

void Platform_Update(struct platform *self)
{
    MovingSprite_Update(&self->base);
    self->base.hitAxes = 0;
}

u8 Platform_GetExitMirror(struct platform *self)
{
    return self->exitMirror;
}

void Platform_SetExitMirror(struct platform *self, u8 value)
{
    self->exitMirror = value;
}

s32 Platform_GetClassId(struct platform *self)
{
    (void)self;
    return 4;
}

void Platform_Destroy(struct platform *self)
{
    MovingSprite_Destroy(&self->base);
}

void Platform_ClearVulnerable(struct platform *self)
{
    self->base.base.base.flags &= ~(1 << ENTITY_BIT_VULNERABLE);
}

void Platform_Init(struct platform *self)
{
    MovingSprite_Init(&self->base);
    Platform_ClearVulnerable(self);
}
