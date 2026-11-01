#include "core.h"
#include "engine/sys/memory.h"

/* Asignadores de Montículo (Heap Allocators) en EWRAM y Operadores C++
 * Reconstrucción exacta 1:1 verificada contra baserom.gba en el rango 0x080273C4 - 0x080273F8:
 *   - 0x080273C4: OperatorDeleteArray (liberación de arrays de objetos C++ en heap EWRAM)
 *   - 0x080273D0: OperatorNewArray    (asignación de arrays en heap EWRAM)
 *   - 0x080273E0: OperatorDelete      (liberación de objetos individuales en heap EWRAM)
 *   - 0x080273EC: OperatorNew         (asignación de objetos individuales en heap EWRAM)
 */

void OperatorDeleteArray(void *ptr)
{
    mem_free(ptr);
}

void *OperatorNewArray(u32 size)
{
    return mem_alloc(size, MEM_HEAP_EWRAM);
}

void OperatorDelete(void *ptr)
{
    mem_free(ptr);
}

void *OperatorNew(u32 size)
{
    return mem_alloc(size, MEM_HEAP_EWRAM);
}

/* Alias/wrappers de heap para compatibilidad */
void *HeapAlloc(u32 size)
{
    return OperatorNew(size);
}

void HeapFree(void *ptr)
{
    OperatorDelete(ptr);
}

void *HeapAllocArray(u32 size)
{
    return OperatorNewArray(size);
}

void HeapFreeArray(void *ptr)
{
    OperatorDeleteArray(ptr);
}
