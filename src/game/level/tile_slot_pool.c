#include "core.h"
#include "engine/sys/vram_dma_queue.h"
#include "game/level/bg_layer.h"

/* Pool Dinámico de Slots de Tiles en VRAM con Conteo de Referencias (TileSlotPool)
 * Mapea hasta 8192 tiles fuente sobre 512 slots físicos de 8bpp en VRAM para la capa principal BG0,
 * encolando transferencias DMA solo cuando un tile entra por primera vez en pantalla.
 */

void TileSlotPool_Reset(struct tile_slot_pool *self)
{
    s32 i;

    self->freeTop = TILE_SLOT_NONE;
    for (i = 0; i < 0x200; i++)
        self->freeSlots[--self->freeTop] = (u16)i;
    for (i = 0; i < 0x2000; i++)
        self->slotForTile[i] = TILE_SLOT_NONE;
    for (i = 0; i < 0x200; i++)
        self->refCount[i] = 0;
}

void TileSlotPool_Upload(struct tile_slot_pool *self, s32 tileId, s32 slot)
{
    VramDmaQueue_Add((const void *)(self->srcBase + tileId * 64),
                     (void *)(self->vramBase + slot * 64), 0x40, 0x10);
}

u16 TileSlotPool_Acquire(struct tile_slot_pool *self, u16 tile)
{
    s32 id = tile & 0x3FFF;
    u16 flip = (tile >> 14) & 3;
    u16 slot;

    if (self->slotForTile[id] != TILE_SLOT_NONE) {
        slot = self->slotForTile[id];
    } else {
        slot = self->freeSlots[self->freeTop++];
        self->slotForTile[id] = slot;
        TileSlotPool_Upload(self, id, slot);
    }
    self->refCount[slot]++;
    return (u16)((slot & 0x3FF) | (flip << 10));
}

void TileSlotPool_Release(struct tile_slot_pool *self, u32 tile)
{
    s32 id = tile & 0x3FFF;
    u16 slot = self->slotForTile[id];

    if (--self->refCount[slot] == 0) {
        self->freeSlots[--self->freeTop] = slot;
        self->slotForTile[id] = TILE_SLOT_NONE;
    }
}

void TileSlotPool_SetSource(struct tile_slot_pool *self, s32 charBase, u32 src)
{
    self->vramBase = VRAM + (charBase << 14);
    self->srcBase = src;
}
