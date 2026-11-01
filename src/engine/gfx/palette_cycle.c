#include "core.h"

/* Ciclos Dinámicos de Rotación de Colores de Paleta (PaletteCycles)
 * Permite hasta 3 animaciones simultáneas de rotación de índices de color en BG_PLTT
 * sincronizadas con `gRoomFrameCount`.
 */

struct palette_cycles {
    u8 active;
    u8 pad_01[3];
    s32 fields_e[3];
    u16 *targets[3];
    u16 *lists[3];
    s32 periods[3];
    s32 counts[3];
    s32 count;
    u8 direction;
    u8 pad_45[3];
};

extern u32 gRoomFrameCount;

void PaletteCycles_Tick(struct palette_cycles *self)
{
    s32 i;

    if (!self->active)
        return;

    for (i = 0; i < self->count; i++) {
        u16 *target;
        u16 *list;
        u16 carry;
        s32 j;

        if (gRoomFrameCount % (u32)self->periods[i] != 0)
            continue;

        target = self->targets[i];
        list = self->lists[i];
        if (self->direction) {
            s32 len = self->counts[i];
            carry = target[list[len - 1]];
            for (j = 0; j < len; j++) {
                u16 old = target[list[j]];
                target[list[j]] = carry;
                carry = old;
            }
        } else {
            carry = target[list[0]];
            for (j = self->counts[i] - 1; j >= 0; j--) {
                u16 old = target[list[j]];
                target[list[j]] = carry;
                carry = old;
            }
        }
    }
}

void PaletteCycles_Add(struct palette_cycles *self, u16 *targets, u16 *lists, s32 rate, s32 listCount, u8 direction)
{
    if (targets == NULL || lists == NULL || self->counts == NULL) {
        self->active = 0;
        return;
    }
    self->targets[self->count] = targets;
    self->lists[self->count] = lists;
    self->periods[self->count] = 60 / rate;
    self->active = 1;
    self->fields_e[self->count] = 0;
    self->counts[self->count] = listCount;
    self->count += 1;
    self->direction = direction;
}

void PaletteCycles_Clear(struct palette_cycles *self)
{
    s32 i;

    self->active = 0;
    for (i = 0; i < 3; i++) {
        self->targets[i] = NULL;
        self->lists[i] = NULL;
    }
    self->count = 0;
}

void PaletteCycles_Destroy(struct palette_cycles *self)
{
    (void)self;
}

void PaletteCycles_Init(struct palette_cycles *self)
{
    s32 i;

    self->active = 0;
    for (i = 0; i < 3; i++) {
        self->targets[i] = NULL;
        self->lists[i] = NULL;
    }
}
