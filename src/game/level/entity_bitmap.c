#include "core.h"
#include "game/level/level_state.h"

/* Mapa de Bits de 1024 Entidades por Sala (`entity_bitmap`)
 * Permite marcar hasta 1024 entidades (`32 * 32` bits) como destruidas o activadas.
 */

void Bitmap_ClearAll(struct entity_bitmap *self)
{
    s32 i;
    for (i = 0; i < BITMAP_WORD_COUNT; i++) {
        self->words[i] = 0;
    }
}

void Bitmap_CopyFrom(struct entity_bitmap *self, const struct entity_bitmap *other)
{
    s32 i;
    for (i = 0; i < BITMAP_WORD_COUNT; i++) {
        self->words[i] = other->words[i];
    }
}

s32 Bitmap_Test(const struct entity_bitmap *self, s32 bit)
{
    s32 idx = bit >> 5;
    s32 shift = bit - (idx << 5);
    return (self->words[idx] & (1 << shift)) != 0;
}

void Bitmap_Set(struct entity_bitmap *self, s32 bit)
{
    s32 idx = bit >> 5;
    s32 shift = bit - (idx << 5);
    self->words[idx] |= (1 << shift);
}
