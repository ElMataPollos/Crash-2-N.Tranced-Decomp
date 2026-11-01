#include "core.h"
#include "engine/sys/memory.h"
#include "engine/sys/system.h"

/* Gestor de asignación dinámica de memoria (Heap Manager) de Vicarious Visions.
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x080004D0: mem_free_bytes
 *   - 0x08000534: mem_alloc
 *   - 0x080005A0: mem_free
 */

struct mem_heap mem_ewram_heap;
struct mem_heap mem_iwram_heap;
struct mem_heap *mem_iwram_heap_pointer;
struct mem_heap *mem_ewram_heap_pointer;
s32 mem_initial_free_bytes;

/* Calcula los bytes libres disponibles en una sección de heap */
static inline u32 mem_free_bytes_for_heap(struct mem_heap *heap)
{
    struct mem_block *current;
    struct mem_block *end;
    u32 result = 0;

    current = heap->base.nextFreeBlock;
    end = current->tail;

    for (; current != end; current = current->next) {
        if (current->status == MEMORY_STATUS_FREE) {
            result += current->size - sizeof(struct mem_block);
        }
    }

    return result;
}

/* Devuelve el total de bytes libres en IWRAM, EWRAM o ambos */
s32 mem_free_bytes(s32 heaps)
{
    u32 free_bytes = 0;

    if (MEM_HEAP_IWRAM & heaps) {
        free_bytes += mem_free_bytes_for_heap(mem_iwram_heap_pointer);
    }

    if (MEM_HEAP_EWRAM & heaps) {
        free_bytes += mem_free_bytes_for_heap(mem_ewram_heap_pointer);
    }

    return free_bytes;
}

/* Reserva un bloque contiguo de memoria en IWRAM o EWRAM */
void *mem_alloc(u32 requestedSize, u32 flags)
{
    struct mem_block *current;
    struct mem_block *end;
    struct mem_heap *heap;
    u32 alignedSize = requestedSize;
    s32 freeBytesAfterReservation;

    if (MEM_HEAP_IWRAM & flags) {
        heap = mem_iwram_heap_pointer;
    } else {
        heap = mem_ewram_heap_pointer;
    }

    // Alinear tamaño a múltiplo de 4 bytes + tamaño de cabecera (16 bytes)
    alignedSize += 0x13;
    alignedSize &= ~3;

    current = heap->base.nextFreeBlock;
    end = current->tail;

    for (; current->status != MEMORY_STATUS_FREE || (u32)current->size < alignedSize;
         current = current->next) {
        if (current == end) {
            return NULL;
        }
    }

    freeBytesAfterReservation = current->size - alignedSize;

    // Si sobran más de 64 bytes (0x40), dividir el bloque
    if ((u32)freeBytesAfterReservation > 0x40U) {
        struct mem_block *newBlockAfter = (struct mem_block *)((u32)current + alignedSize);
        struct mem_block *nextBlock;

        newBlockAfter->size = freeBytesAfterReservation;
        newBlockAfter->status = MEMORY_STATUS_FREE;
        newBlockAfter->tail = current;
        nextBlock = current->next;
        newBlockAfter->next = nextBlock;
        nextBlock->tail = newBlockAfter;
        current->next = newBlockAfter;
        current->size = alignedSize;
    }

    current->status = MEMORY_STATUS_COLLECT;
    heap->base.nextFreeBlock = current->next;

    return current->buffer;
}

/* Libera un bloque de memoria previamente reservado y fusiona bloques adyacentes */
void mem_free(void *address)
{
    struct mem_heap *heap;
    struct mem_block *current;
    struct mem_block *adjacent;

    if (address == NULL) {
        return;
    }

    if (address < (void *)EWRAM_START) {
        heap = mem_iwram_heap_pointer;
    } else {
        heap = mem_ewram_heap_pointer;
    }

    current = (struct mem_block *)((u8 *)address - sizeof(struct mem_block));
    current->status = MEMORY_STATUS_FREE;

    // Fusionar con el bloque anterior si está libre
    adjacent = current->tail;
    if (adjacent->status == MEMORY_STATUS_FREE) {
        adjacent->size += current->size;
        adjacent->next = current->next;
        current->next->tail = adjacent;
        current = adjacent;

        if (current == heap->base.nextFreeBlock) {
            heap->base.nextFreeBlock = adjacent;
        }
    }

    // Fusionar con el bloque siguiente si está libre
    adjacent = current->next;
    if (adjacent->status == MEMORY_STATUS_FREE) {
        current->size += adjacent->size;
        current->next = adjacent->next;
        adjacent->next->tail = current;

        if (adjacent == heap->base.nextFreeBlock) {
            heap->base.nextFreeBlock = current;
        }
    }
}
