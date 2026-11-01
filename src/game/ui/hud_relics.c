/*
 * src/game/ui/hud_relics.c
 *
 * Visualizador y Despliegue HUD de Reliquias y Contrarreloj (Crash Bandicoot 2: N-Tranced GBA)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado Thumb de Ghidra.
 *
 * Mapeo de funciones en ROM:
 *   - 0x080535f4: HudRelics_Draw
 *   - 0x08053668: HudRelics_Update
 *   - 0x080536d4: HudRelics_Destroy
 *   - 0x08053728: HudRelics_Init
 *   - 0x08053778: HudRelics_SetFlags
 *   - 0x080537a8: HudRelics_Create
 *   - 0x08053808: HudRelics_IsVisible
 *   - 0x08053820: HudRelics_SetHidden
 *   - 0x08053824: HudRelic_ResetTimer
 *   - 0x0805382c: HudRelic_UpdateSlide
 *   - 0x08053884: HudRelics_ConstructBase
 *   - 0x080538b0: HudRelics_GetCount
 *   - 0x080538b4: HudRelics_SetCount
 *   - 0x080538b8: HudRelics_AddCount
 */

#include "core.h"
#include "game/entities/entity.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/input.h"

#define HUD_RELICS_HIDDEN_Y (-0x30)
#define HUD_RELICS_HOLD_TIME 0x78

struct hud_relics {
    u32 classId;
    const void *vtable;
    s32 x;
    s32 yOffset;
    s32 spacing;
    s32 timer;
    u8 isHidden;
    u8 pad19[3];
    struct sprite_obj *relicSprite;
    struct sprite_obj *recordSprite;
    struct sprite_obj *crystalSprite;
    s32 relicKind;
    s32 recordFlags;
    s32 crystalFlags;
    void *anim;
    struct sprite_obj *icon;
    u8 pad3c[12];
    s32 count;
    s32 total;
};

extern struct key_input *gKeyInput;
extern void SpriteRenderer_DrawAt(struct sprite_obj *sprite, s32 x, s32 y);
extern void Animation_Step(void *anim);
extern struct sprite_obj *SpriteObj_Create(s32 width, s32 height, s32 priority, s32 flags);
extern void SpriteObj_Destroy(struct sprite_obj *sprite);
extern void Entity_InitBase(void *self);
extern void Entity_DestroyBase(void *self, s32 flag);

/* Declaración de la vtable estática en ROM (0x087fb4e0 / 0x087fb500) */
extern const void * const sHudRelicsVtable;

/* 0x08053824: Reinicia el temporizador de visualización del HUD a 120 fotogramas (2 segs) */
void HudRelic_ResetTimer(struct hud_relics *self)
{
    self->timer = HUD_RELICS_HOLD_TIME;
}

/* 0x0805382c: Actualiza el desplazamiento vertical suave del HUD (-0x30 <-> 0) */
void HudRelic_UpdateSlide(struct hud_relics *self)
{
    s32 targetY;
    s32 curY;

    if (gKeyInput != NULL && (gKeyInput->heldKeys & 4) != 0) {
        HudRelic_ResetTimer(self);
    }

    if (self->timer > 0) {
        self->timer--;
    }

    targetY = 0;
    if (self->timer < 1) {
        targetY = HUD_RELICS_HIDDEN_Y;
    }
    if (self->isHidden != 0) {
        targetY = HUD_RELICS_HIDDEN_Y;
    }

    curY = self->yOffset;
    if (curY != targetY) {
        self->yOffset = curY + (((targetY - curY) >> 31) * 2 + 1) * 2;
    }
}

/* 0x080535f4: Dibuja las reliquias, tiempos y gemas si el panel está en pantalla */
void HudRelics_Draw(struct hud_relics *self)
{
    s32 curX;

    if (self->yOffset <= HUD_RELICS_HIDDEN_Y) {
        return;
    }

    if (self->anim != NULL) {
        Animation_Step(self->anim);
    }

    SpriteRenderer_DrawAt(self->icon, self->x, self->yOffset);

    curX = self->x + self->spacing;

    if (self->relicKind != 0) {
        SpriteRenderer_DrawAt(self->relicSprite, curX, self->yOffset);
        curX += 0x10;
    }

    if (self->recordFlags != 0 || self->relicKind != 0) {
        SpriteRenderer_DrawAt(self->recordSprite, curX, self->yOffset);
        curX += 0x10;
    }

    SpriteRenderer_DrawAt(self->crystalSprite, curX, self->yOffset);
}

/* 0x08053668: Actualización por cuadro del controlador de reliquias */
void HudRelics_Update(struct hud_relics *self)
{
    HudRelic_UpdateSlide(self);
}

/* 0x080536d4: Destruye los sprites secundarios y desvincula la entidad */
void HudRelics_Destroy(struct hud_relics *self, s32 flag)
{
    if (self->relicSprite != NULL) {
        SpriteObj_Destroy(self->relicSprite);
    }
    if (self->recordSprite != NULL) {
        SpriteObj_Destroy(self->recordSprite);
    }
    if (self->crystalSprite != NULL) {
        SpriteObj_Destroy(self->crystalSprite);
    }
    if (self->icon != NULL) {
        SpriteObj_Destroy(self->icon);
    }
    Entity_DestroyBase(self, flag);
}

/* 0x08053728: Inicializa los componentes visuales de reliquias y contrarreloj */
void HudRelics_Init(struct hud_relics *self, s32 x, s32 spacing)
{
    Entity_InitBase(self);
    self->x = x;
    self->spacing = spacing;
    self->yOffset = HUD_RELICS_HIDDEN_Y;
    self->timer = 0;
    self->isHidden = 0;
    self->vtable = (const void *)&sHudRelicsVtable;

    self->relicSprite = SpriteObj_Create(0x10, 0x20, 0, -1);
    self->recordSprite = SpriteObj_Create(0x10, 0x20, 0, -1);
    self->crystalSprite = SpriteObj_Create(0x10, 0x20, 0, -1);

    self->crystalFlags = -1;
    self->recordFlags = -1;
    self->relicKind = -1;
}

/* 0x08053778: Configura los flags de reliquias y registros */
void HudRelics_SetFlags(struct hud_relics *self, s32 relic, s32 record, s32 crystal)
{
    self->relicKind = relic;
    self->recordFlags = record;
    self->crystalFlags = crystal;
}

/* 0x080537a8: Constructor completo del panel de reliquias */
struct hud_relics *HudRelics_Create(struct hud_relics *self, s32 x, s32 spacing)
{
    HudRelics_Init(self, x, spacing);
    return self;
}

/* 0x08053808: Comprueba si el panel de reliquias es visible en pantalla */
s32 HudRelics_IsVisible(struct hud_relics *self)
{
    return self->yOffset > HUD_RELICS_HIDDEN_Y;
}

/* 0x08053820: Oculta o muestra forzosamente el panel de reliquias */
void HudRelics_SetHidden(struct hud_relics *self, u8 hidden)
{
    self->isHidden = hidden;
}

/* 0x08053884: Constructor base de estructura auxiliar */
struct hud_relics *HudRelics_ConstructBase(struct hud_relics *self, s32 x, s32 spacing)
{
    Entity_InitBase(self);
    self->vtable = (const void *)&sHudRelicsVtable;
    self->x = x;
    self->spacing = spacing;
    self->yOffset = HUD_RELICS_HIDDEN_Y;
    self->timer = 0;
    self->isHidden = 0;
    return self;
}

/* 0x080538b0: Obtiene el contador actual de reliquias */
s32 HudRelics_GetCount(struct hud_relics *self)
{
    return self->count;
}

/* 0x080538b4: Establece el contador actual de reliquias */
void HudRelics_SetCount(struct hud_relics *self, s32 count)
{
    self->count = count;
}

/* 0x080538b8: Suma al total acumulado de reliquias */
void HudRelics_AddCount(struct hud_relics *self, s32 delta)
{
    self->total += delta;
}
