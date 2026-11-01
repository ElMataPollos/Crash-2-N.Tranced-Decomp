#include "core.h"
#include "engine/sys/memory.h"
#include "game/ui/hud.h"

/* Inicialización y Configuración de los 35 Elementos OAM del HUD (`Hud_Init`, `Hud_ConfigureParts`)
 * Reserva el arreglo de 35 `HudPart`s, asigna los bancos de sprites 47 (iconos/dígitos HUD)
 * y 35 (fruta Wumpa giratoria), y reinicia la caché de detección de cambios.
 */

extern struct sprite_bank_set *gSpriteBankSet;
extern struct palette_cache gPaletteCache;
extern const u32 gHudPartAnims[35];
extern const struct vec2 gHudPartPositions[35];
extern void HudPart_Init(struct sprite_obj *self);

void Hud_ConfigureParts(struct hud *self, u8 iconFlag)
{
    s32 i;

    self->iconFlag = iconFlag;
    self->parts[13].bank = SpriteBankSet_Bank(gSpriteBankSet, 35);
    Sprite_SetAnim(&self->parts[13], (u8)gHudPartAnims[13]);
    self->parts[13].palette = Sprite_GetAnimPaletteSlot(&self->parts[13]);

    for (i = 0; i < 35; i++) {
        self->parts[i].palette = Sprite_GetAnimPaletteSlot(&self->parts[i]);
    }

    self->shownLives = -1;
    self->shownWumpa = -1;
    self->shownCrateCount = -1;
    self->shownCrateTotal = -1;
    self->unknown_50[0] = -1;
    self->unknown_50[1] = -1;
    self->unknown_50[2] = -1;
    self->shownPlayerHpPercent = -1;
    self->shownAirshipHpPercent = -1;
}

void Hud_Init(struct hud *self)
{
    s32 i;

    self->parts = (struct sprite_obj *)mem_alloc(35 * sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    self->livesSlide = HUD_SLIDE_STATE_HIDDEN;
    self->crateSlide = HUD_SLIDE_STATE_HIDDEN;
    self->wumpaSlide = HUD_SLIDE_STATE_HIDDEN;
    self->livesSlideTimer = 0;
    self->crateSlideTimer = 0;
    self->wumpaSlideTimer = 0;

    for (i = 0; i < 35; i++) {
        HudPart_Init(&self->parts[i]);
        Sprite_SetPriority(&self->parts[i], 0);
        self->parts[i].bank = SpriteBankSet_Bank(gSpriteBankSet, 47);
        Sprite_SetAnim(&self->parts[i], (u8)gHudPartAnims[i]);
        self->parts[i].base.x = INT_TO_Q8(gHudPartPositions[i].x);
        self->parts[i].base.y = INT_TO_Q8(gHudPartPositions[i].y);
    }

    Hud_ConfigureParts(self, 0);
}
