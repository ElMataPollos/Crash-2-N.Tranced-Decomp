#include "core.h"
#include "engine/sys/memory.h"
#include "engine/sys/iwram_alloc.h"
#include "engine/util/util.h"

/* IwramFree/IwramAlloc: the IWRAM heap's free/alloc wrappers over
 * mem_free/mem_alloc. */

void IwramFree(void *address)
{
    mem_free(address);
}

void *IwramAlloc(u32 size)
{
    return mem_alloc(size, MEM_HEAP_IWRAM);
}
