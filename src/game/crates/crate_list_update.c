#include "core.h"
#include "engine/sys/memory.h"
#include "game/crates/crate.h"

/* Actualización Espacial y Renderizado de CrateList (`CrateList_Update`)
 * Recorre únicamente las columnas visibles por la cámara más la columna 255 (cajas siempre activas),
 * reconstruyendo la lista activa en cada fotograma.
 */

extern struct vec2 gCameraPos;

void CrateList_Init(struct crate_list *self, s32 capacity)
{
    s32 i;

    self->capacity = capacity;
    self->count = 0;
    self->crates = (struct crate **)mem_alloc(capacity * sizeof(struct crate *), MEM_HEAP_EWRAM);
    self->activeHead = NULL;
    self->activeTail = NULL;
    for (i = 255; i >= 0; i--) {
        self->heads[i] = NULL;
        self->tails[i] = NULL;
    }
}

void CrateList_Unlink(struct crate_list *self, struct crate *crate, s32 col)
{
    if (crate == self->heads[col]) {
        if (crate == self->tails[col]) {
            self->heads[col] = NULL;
            self->tails[col] = NULL;
        } else {
            self->heads[col] = crate->next;
            self->heads[col]->prev = NULL;
        }
    } else if (crate == self->tails[col]) {
        self->tails[col] = crate->prev;
        self->tails[col]->next = NULL;
    } else {
        crate->prev->next = crate->next;
        crate->next->prev = crate->prev;
    }
    crate->prev = NULL;
    crate->next = NULL;
}

void CrateList_LinkActive(struct crate_list *self, struct crate *crate)
{
    if (self->activeHead == NULL) {
        self->activeHead = crate;
        self->activeTail = crate;
        crate->activePrev = NULL;
        crate->activeNext = NULL;
    } else {
        self->activeTail->activeNext = crate;
        crate->activePrev = self->activeTail;
        crate->activeNext = NULL;
        self->activeTail = crate;
    }
}

void CrateList_Update(struct crate_list *self)
{
    struct aabb viewBox;
    s32 startCol, endCol, col;
    struct crate *crate;
    struct crate *next;

    SetAabbPos(&viewBox, Q8_TO_INT(gCameraPos.x) - 32, Q8_TO_INT(gCameraPos.y) - 32);
    SetAabbSize(&viewBox, DISPLAY_WIDTH + 64, DISPLAY_HEIGHT + 64);

    self->activeHead = NULL;
    self->activeTail = NULL;

    startCol = viewBox.x >> 5;
    if (startCol < 0)
        startCol = 0;

    endCol = (viewBox.x + viewBox.w) >> 5;
    if (endCol > 255)
        endCol = 255;

    for (col = startCol; col <= endCol; col++) {
        for (crate = self->heads[col]; crate != NULL; crate = next) {
            next = crate->next;
            if (!((crate->sprite.base.f.flags >> ENTITY_BIT_GONE) & 1)) {
                if ((Q8_TO_INT(crate->sprite.base.f.flags) == 0 || 1) &&
                    (u32)(Q8_TO_INT(crate->sprite.base.y) - viewBox.y) <= (u32)viewBox.h) {
                    Crate_Update(crate);
                    if (!((crate->sprite.base.f.flags >> ENTITY_BIT_GONE) & 1)) {
                        Sprite_Draw(&crate->sprite);
                        CrateList_LinkActive(self, crate);
                    }
                }
            }
        }
    }

    for (crate = self->heads[255]; crate != NULL; crate = next) {
        next = crate->next;
        if (!((crate->sprite.base.f.flags >> ENTITY_BIT_GONE) & 1)) {
            Crate_Update(crate);
            if (!((crate->sprite.base.f.flags >> ENTITY_BIT_GONE) & 1)) {
                Sprite_Draw(&crate->sprite);
                CrateList_LinkActive(self, crate);
            }
        }
    }
}
