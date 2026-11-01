#ifndef GUARD_VRAM_DMA_QUEUE_H
#define GUARD_VRAM_DMA_QUEUE_H

#include "core.h"

struct dma_queue_entry {
    void *dest;
    const void *src;
    u16 size;
    u16 unit;
};

struct dma_queue {
    struct dma_queue_entry *entries;
    s32 count;
};

#define DMA_QUEUE_MAX_ENTRIES 0x300

extern struct dma_queue gVramDmaQueue;

void VramDmaQueue_Flush(void);
s32 VramDmaQueue_Add(const void *src, void *dest, u16 size, u16 unit);
void VramDmaQueue_Destroy(void);
s32 VramDmaQueue_Init(void);

#endif /* GUARD_VRAM_DMA_QUEUE_H */
