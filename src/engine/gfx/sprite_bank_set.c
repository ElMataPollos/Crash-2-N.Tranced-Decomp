#include "core.h"
#include "game/entities/entity.h"

/* Conjunto de Bancos de Sprites del Nivel (SpriteBankSet)
 * Provee acceso indexado a las tablas de animaciones y gráficos de sprites cargadas en el nivel.
 */

const struct sprite_anim *SpriteBankSet_Anims(const struct sprite_bank_set *self, s32 bank)
{
    return self->table->banks[bank].anims;
}

const struct sprite_bank *SpriteBankSet_Bank(const struct sprite_bank_set *self, s32 index)
{
    return &self->table->banks[index];
}

void SpriteBankSet_Init(struct sprite_bank_set *self)
{
    self->table = NULL;
}

void SpriteBankSet_Destroy(struct sprite_bank_set *self)
{
    (void)self;
}
