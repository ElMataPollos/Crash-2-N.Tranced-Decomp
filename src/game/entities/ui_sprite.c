#include "core.h"
#include "game/entities/entity.h"

/* Objeto Sprite de Interfaz de Usuario / HUD (UiSprite)
 * A diferencia de un Sprite de mundo (cuya prioridad OAM es fija en 2), UiSprite devuelve
 * su prioridad configurada en el byte mirrorFlags.
 */

extern void Sprite_Init(struct sprite_obj *self);

s32 UiSprite_GetPriority(struct sprite_obj *self)
{
    return self->mirrorFlags.priority;
}

void UiSprite_Init(struct sprite_obj *self)
{
    Sprite_Init(self);
}

void UiSprite_Destroy(struct sprite_obj *self)
{
    (void)self;
}
