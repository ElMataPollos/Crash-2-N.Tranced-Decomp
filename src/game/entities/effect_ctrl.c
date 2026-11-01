#include "core.h"
#include "game/entities/entity.h"

/* Controlador de Partículas y Efectos Efímeros (EffectCtrl)
 * Marca el sprite como eliminado (`gone`) cuando sale de pantalla, es tocado o termina su animación.
 */

extern u8 Sprite_IsOnScreen(struct sprite_obj *self);

void EffectCtrl_Update(void *self, struct moving_sprite *part)
{
    (void)self;
    if (!Sprite_IsOnScreen(&part->sprite))
        part->sprite.base.f.b.gone = 1;
    if ((part->sprite.base.f.flags >> ENTITY_BIT_TOUCHED) & 1)
        part->sprite.base.f.b.gone = 1;
    if (part->sprite.animDone)
        part->sprite.base.f.b.gone = 1;
}

void EffectCtrl_HandleEvent(void *self, s32 from, s32 event, s32 arg)
{
    (void)self;
    (void)from;
    (void)event;
    (void)arg;
}

void EffectCtrl_Reset(void *self)
{
    (void)self;
}

void EffectCtrl_Destroy(void *self)
{
    (void)self;
}

void EffectCtrl_Init(void *self)
{
    EffectCtrl_Reset(self);
}
