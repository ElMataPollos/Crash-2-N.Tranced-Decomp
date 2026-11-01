#include "core.h"
#include "game/entities/entity.h"

/* Componente Individual de Sprite del HUD (HudPart)
 * Dibuja un dígito o icono del HUD desplazado por `gHudSlideOffset` salvo que esté oculto (`frame == -1`).
 */

extern s16 gHudSlideOffset;

void HudPart_Draw(struct sprite_obj *self, s16 dx, s16 dy)
{
    if (self->frame != -1) {
        Sprite_DrawWithOffset(self, dx, (s16)(dy + gHudSlideOffset));
    }
}

void HudPart_Destroy(struct sprite_obj *self)
{
    (void)self;
}

void HudPart_Init(struct sprite_obj *self)
{
    (void)self;
}
