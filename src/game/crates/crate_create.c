#include "core.h"
#include "engine/sys/memory.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"

/* Constructor Dinámico e Inicialización por Tipo de Caja (`Crate_Create`, `Crate_Draw`)
 * Configura el banco de sprites 31, la animación inicial según el tipo de caja, el estado
 * previamente activado (checkpoints o cajas contorno) e inserta la caja en `gCrateList`.
 */

extern struct level_state *gLevelState;
extern struct crate_list *gCrateList;
extern struct sprite_bank_set *gSpriteBankSet;
extern struct sprite_renderer *gSpriteRenderer;
extern const u8 gCrateIdleAnims[];

extern void Crate_Reset(struct crate *self);

struct crate *Crate_Create(u16 id, u16 x, u16 y, u16 slot, u8 type)
{
    struct crate *self = (struct crate *)mem_alloc(sizeof(struct crate), MEM_HEAP_EWRAM);
    (void)slot;

    Crate_Init(self);
    Crate_Reset(self);
    self->entityIndex = id;

    if (type == CRATE_KIND_LIFE && id != 0xFFFF &&
        LevelEntityFlags_TestFlag1(gLevelState->entityFlags, id)) {
        type = CRATE_KIND_BASIC;
    } else if (type == CRATE_KIND_IRON_SWITCH && id != 0xFFFF &&
               LevelEntityFlags_TestFlag1(gLevelState->entityFlags, id)) {
        type = CRATE_KIND_IRON;
    }

    type = Crate_ConvertForTimeTrial(type);
    self->kind = type;
    self->sprite.bank = SpriteBankSet_Bank(gSpriteBankSet, 31);
    Sprite_SetAnim(&self->sprite, gCrateIdleAnims[type]);
    self->sprite.mirrorBits.flipX = 0;
    self->sprite.mirrorBits.flipY = 0;
    self->sprite.palette = Sprite_GetAnimPaletteSlot(&self->sprite);
    self->sprite.base.x = INT_TO_Q8(x);
    self->sprite.base.y = INT_TO_Q8(y);

    if (type == CRATE_KIND_CHECKPOINT && id != 0xFFFF &&
        LevelEntityFlags_TestFlag1(gLevelState->entityFlags, id)) {
        Sprite_SetAnim(&self->sprite, 0x1B);
        self->state = CRATE_STATE_BROKEN;
    } else if (type == CRATE_KIND_OUTLINE && id != 0xFFFF &&
               LevelEntityFlags_TestFlag1(gLevelState->entityFlags, id)) {
        Crate_SolidifyOutline(self);
    }

    CrateList_Add(gCrateList, self);
    return self;
}

void Crate_Draw(struct crate *self)
{
    if (self->state == CRATE_STATE_ACTIVE) {
        self->sprite.animDone = 0;
    }
    SpriteRenderer_Draw(gSpriteRenderer, &self->sprite);
    if (self->sprite.animDone != 0) {
        self->sprite.base.f.b.bit3 = 0;
    }
}
