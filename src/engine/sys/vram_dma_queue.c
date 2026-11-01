#include "core.h"
#include "engine/sys/memory.h"
#include "engine/sys/vram_dma_queue.h"

/* Cola Diferida de Transferencias DMA a VRAM (VramDmaQueue)
 * Ejecuta durante el VBlank todas las subidas de tiles de sprites y fondos encoladas en el frame.
 */

extern struct dma_queue gVramDmaQueue;

void VramDmaQueue_Flush(void)
{
    s32 i;

    for (i = 0; i < gVramDmaQueue.count; i++) {
        struct dma_queue_entry *entry = &gVramDmaQueue.entries[i];

        if (entry->unit == 0x20) {
            DmaCopy32(3, entry->src, entry->dest, entry->size);
        } else {
            DmaCopy16(3, entry->src, entry->dest, entry->size);
        }
    }
    gVramDmaQueue.count = 0;

    DmaWait(3);
}

s32 VramDmaQueue_Add(const void *src, void *dest, u16 size, u16 unit)
{
    struct dma_queue_entry *entry;

    if (size == 0)
        return 0;
    if (gVramDmaQueue.count > DMA_QUEUE_MAX_ENTRIES - 1)
        return -1;
    entry = &gVramDmaQueue.entries[gVramDmaQueue.count];
    gVramDmaQueue.count++;
    entry->dest = dest;
    entry->src = src;
    entry->size = size;
    entry->unit = unit;
    return 0;
}

void VramDmaQueue_Destroy(void)
{
    if (gVramDmaQueue.entries != NULL) {
        mem_free(gVramDmaQueue.entries);
        gVramDmaQueue.entries = NULL;
    }
}

s32 VramDmaQueue_Init(void)
{
    gVramDmaQueue.entries = (struct dma_queue_entry *)mem_alloc(
        sizeof(struct dma_queue_entry) * DMA_QUEUE_MAX_ENTRIES, MEM_HEAP_EWRAM);
    if (gVramDmaQueue.entries == NULL)
        return -1;
    gVramDmaQueue.count = 0;
    return 0;
}
