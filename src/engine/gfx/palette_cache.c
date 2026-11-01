#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"

/* Caché Dinámica de Paletas de Sprites (PaletteCache)
 * Asigna dinámicamente las paletas de 16 colores de los bancos de sprites a los 16 slots hardware de OBJ_PLTT.
 */

void PaletteCache_LoadSlot(struct palette_cache *self, s32 slot, s32 id)
{
    const u8 *src;
    u16 *dst;

    self->slotOf[id] = slot;
    self->dirty = 1;
    src = self->palettes;
    dst = self->slots[0];
    src += id << 5;
    dst += slot * 16;
    DmaCopy16(3, src, dst, PALETTE_SIZE_16);
}

void PaletteCache_BindSlot(struct palette_cache *self, s32 slot, s32 id)
{
    self->slotOf[id] = slot;
    self->isFree[slot] = 0;
}

s32 PaletteCache_ClaimSlot(struct palette_cache *self, s32 slot)
{
    if (self->isFree[slot] == 0)
        return 0;
    self->isFree[slot] = 0;
    return 1;
}

void PaletteCache_Unlock(struct palette_cache *self, s32 id)
{
    if (self->slotOf[id] != 0xFF)
        self->locked[self->slotOf[id]] = 0;
}

void PaletteCache_Lock(struct palette_cache *self, s32 id)
{
    if (self->slotOf[id] != 0xFF)
        self->locked[self->slotOf[id]] = 1;
}

void PaletteCache_UploadSlot(struct palette_cache *self, s32 slot)
{
    DmaCopy16(3, self->slots[slot], (void *)(OBJ_PLTT + (slot << 5)), PALETTE_SIZE_16);
}

void PaletteCache_Upload(struct palette_cache *self)
{
    if (self->dirty) {
        DmaCopy16(3, self->slots, (void *)OBJ_PLTT, OBJ_PLTT_SIZE);
    }
}

u8 PaletteCache_GetSlot(struct palette_cache *self, s32 id)
{
    s32 i;

    if (self->slotOf[id] != 0xFF)
        return self->slotOf[id];
    self->dirty = 1;
    for (i = 0; i <= 15; i++) {
        if (self->isFree[i] != 0) {
            const u8 *src;
            u16 *dst;

            self->isFree[i] = 0;
            self->slotOf[id] = i;
            src = self->palettes;
            dst = self->slots[0];
            src += id << 5;
            dst += i * 16;
            DmaCopy16(3, src, dst, PALETTE_SIZE_16);
            return i;
        }
    }
    return 0;
}

s32 PaletteCache_FreeSlot(struct palette_cache *self, s32 slot)
{
    s32 i;
    s32 result;

    if (self->locked[slot] == 0) {
        self->isFree[slot] = 1;
        for (i = 0; i < self->count; i++) {
            if (self->slotOf[i] == slot)
                self->slotOf[i] = 0xFF;
        }
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void PaletteCache_FreeUnlockedSlots(struct palette_cache *self)
{
    s32 slot;
    s32 i;

    for (slot = 0; slot <= 15; slot++) {
        if (self->locked[slot] == 0) {
            self->isFree[slot] = 1;
            for (i = 0; i < self->count; i++) {
                if (self->slotOf[i] == slot)
                    self->slotOf[i] = 0xFF;
            }
        }
    }
}

void PaletteCache_SetSource(struct palette_cache *self, u16 n, const u8 *records)
{
    s32 i;

    if (self->slotOf != NULL)
        mem_free(self->slotOf);
    self->slotOf = NULL;
    self->count = 0;
    self->palettes = NULL;
    for (i = 0; i <= 15; i++) {
        self->isFree[i] = 1;
        self->locked[i] = 0;
    }
    self->count = n;
    self->palettes = records;
    self->slotOf = (u8 *)mem_alloc(self->count, MEM_HEAP_EWRAM);
    for (i = 0; i < self->count; i++)
        self->slotOf[i] = 0xFF;
}

void PaletteCache_Clear(struct palette_cache *self)
{
    s32 i;

    if (self->slotOf != NULL)
        mem_free(self->slotOf);
    self->slotOf = NULL;
    self->count = 0;
    self->palettes = NULL;
    for (i = 0; i <= 15; i++) {
        self->isFree[i] = 1;
        self->locked[i] = 0;
    }
}

void PaletteCache_Destroy(struct palette_cache *self)
{
    PaletteCache_Clear(self);
}

void PaletteCache_Init(struct palette_cache *self)
{
    self->count = 0;
    self->slotOf = NULL;
    self->palettes = NULL;
    self->dirty = 0;
}
