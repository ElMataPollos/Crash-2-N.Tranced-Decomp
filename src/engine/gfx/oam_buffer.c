#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"

/* Buffer Sombra de OAM (OamBuffer)
 * Gestiona las 128 entradas de hardware OAM y las matrices de transformación afín en RAM
 * antes de volcarlas por DMA3 durante el VBlank.
 */

void OamBuffer_SetAffineScales(struct oam_buffer *self, u16 *scales, s32 n)
{
    s32 i;
    u16 zero;

    if (n <= 0)
        return;
    zero = 0;
    i = 0;
    do {
        self->table[i++].attr[3] = scales[0];
        self->table[i++].attr[3] = zero;
        self->table[i++].attr[3] = zero;
        self->table[i++].attr[3] = scales[1];
        scales += 2;
        n--;
    } while (n != 0);
}

void OamBuffer_Append(struct oam_buffer *self, void *entries, s32 n)
{
    if (n == 0)
        return;
    DmaCopy32(3, entries, &self->table[self->count], n * sizeof(self->table[0]));
    self->count += n;
}

void OamBuffer_HideUnused(struct oam_buffer *self)
{
    s32 i = self->count;

    if (i > OAM_ENTRY_COUNT - 1)
        return;
    do {
        self->table[i].attr0.affineMode = OAM_AFFINE_MODE_HIDDEN;
        i++;
    } while (i <= OAM_ENTRY_COUNT - 1);
}

void OamBuffer_Rewind(struct oam_buffer *self)
{
    self->count = self->base;
    self->matrixCount = 0;
}

void OamBuffer_MarkBase(struct oam_buffer *self)
{
    self->base = self->count;
    self->matrixCount = 0;
}

void OamBuffer_Reset(struct oam_buffer *self)
{
    self->count = 0;
    self->matrixCount = 0;
    OamBuffer_MarkBase(self);
    OamBuffer_Rewind(self);
}

void OamBuffer_Commit(struct oam_buffer *self)
{
    DmaCopy32(3, self->table, (void *)OAM, sizeof(self->table));
}

void OamBuffer_Add(struct oam_buffer *self, const void *entry)
{
    s32 n = self->count;

    if (n > OAM_ENTRY_COUNT - 1)
        return;
    u16 saved = self->table[n].attr[3];

    self->table[n] = *(const union oam_shadow_entry *)entry;
    self->table[self->count++].attr[3] = saved;
}

void OamBuffer_Destroy(struct oam_buffer *self)
{
    (void)self;
}

void OamBuffer_Init(struct oam_buffer *self)
{
    OamBuffer_Reset(self);
}
