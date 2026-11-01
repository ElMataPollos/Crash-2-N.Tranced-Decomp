#ifndef GUARD_IWRAM_ALLOC_H
#define GUARD_IWRAM_ALLOC_H

#include "core.h"

/* src/engine/sys/iwram_alloc.c */
void IwramFree(void *address);
void *IwramAlloc(u32 size);

#endif /* GUARD_IWRAM_ALLOC_H */
