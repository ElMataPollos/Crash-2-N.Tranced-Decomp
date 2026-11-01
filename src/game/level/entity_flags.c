#include "core.h"
#include "game/level/level_state.h"

/* Persistencia de Flags de Entidades para Checkpoints (`LevelEntityFlags`)
 * Mantiene dos mapas de bits (`bits0` = entidad recogida/rota, `bits1` = interruptor activado)
 * junto con sus copias de respaldo al tocar una caja Checkpoint.
 */

void LevelEntityFlags_SetFlag1(struct level_entity_flags *self, s32 bit)
{
    Bitmap_Set(&self->bits1, bit);
}

s32 LevelEntityFlags_TestFlag1(const struct level_entity_flags *self, s32 bit)
{
    return Bitmap_Test(&self->bits1, bit);
}

void LevelEntityFlags_SetFlag0(struct level_entity_flags *self, s32 bit)
{
    Bitmap_Set(&self->bits0, bit);
}

s32 LevelEntityFlags_TestFlag0(const struct level_entity_flags *self, s32 bit)
{
    return Bitmap_Test(&self->bits0, bit);
}

void LevelEntityFlags_Restore(struct level_entity_flags *self)
{
    if (self->dirty) {
        Bitmap_CopyFrom(&self->bits0, &self->bits0Copy);
        Bitmap_CopyFrom(&self->bits1, &self->bits1Copy);
    }
}

void LevelEntityFlags_Save(struct level_entity_flags *self)
{
    Bitmap_CopyFrom(&self->bits0Copy, &self->bits0);
    Bitmap_CopyFrom(&self->bits1Copy, &self->bits1);
    self->dirty = 1;
}

void LevelEntityFlags_Reset(struct level_entity_flags *self)
{
    Bitmap_ClearAll(&self->bits0);
    Bitmap_ClearAll(&self->bits0Copy);
    Bitmap_ClearAll(&self->bits1);
    Bitmap_ClearAll(&self->bits1Copy);
    self->state = 0;
    self->dirty = 0;
}

void LevelEntityFlags_Destroy(struct level_entity_flags *self)
{
    (void)self;
}

void LevelEntityFlags_Init(struct level_entity_flags *self)
{
    LevelEntityFlags_Reset(self);
}
