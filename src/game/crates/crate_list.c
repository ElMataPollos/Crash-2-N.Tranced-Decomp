#include "core.h"
#include "engine/sys/memory.h"
#include "game/crates/crate.h"

/* Contenedor Espacial de Cajas por Columnas (`CrateList`)
 * Mantiene una rejilla hash de 256 columnas (cada una de 32 píxeles de ancho) más una lista
 * doblemente enlazada de cajas activas en cámara.
 */

s32 CrateList_CollideWithObject(struct crate_list *self, struct aabb *box,
                                struct crate *crate, struct moving_sprite *obj)
{
    struct aabb crateBox;
    const struct hitbox_quad *bounds;
    (void)self;

    if (crate->state == CRATE_STATE_BROKEN || crate->kind == CRATE_KIND_OUTLINE)
        return 0;

    bounds = crate->sprite.base.vtable->GetBounds(crate);
    SetAabbPos(&crateBox,
               Q8_TO_INT(crate->sprite.base.x) + bounds->x1,
               Q8_TO_INT(crate->sprite.base.y) - CRATE_HEIGHT_PX);
    SetAabbSize(&crateBox, bounds->w, CRATE_HEIGHT_PX);

    if (!AabbOverlaps(box, &crateBox))
        return 0;

    obj->sprite.base.vtable->HandleEvent(obj, 3, 4, (s32)crate);
    return 1;
}

void CrateList_Remove(struct crate_list *self, struct crate *crate)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->crates[i] == crate) {
            self->crates[i] = NULL;
            break;
        }
    }
}

void CrateList_RemoveAt(struct crate_list *self, s32 index)
{
    if (index < self->count) {
        self->crates[index] = NULL;
    }
}

void CrateList_AddNode(struct crate_list *self, struct crate *crate)
{
    s32 col = Q8_TO_INT(crate->sprite.base.x) >> 5;
    if (crate->tntTimer != 0 || crate->isFalling)
        col = 255;
    CrateList_Link(self, crate, col);
}

void CrateList_Link(struct crate_list *self, struct crate *crate, s32 col)
{
    if (self->heads[col] == NULL) {
        self->heads[col] = crate;
        self->tails[col] = crate;
        crate->prev = NULL;
        crate->next = NULL;
    } else {
        self->tails[col]->next = crate;
        crate->prev = self->tails[col];
        crate->next = NULL;
        self->tails[col] = crate;
    }
}

s32 CrateList_Add(struct crate_list *self, struct crate *crate)
{
    s32 idx;

    if (self->count == self->capacity)
        return 0xFFFF;

    self->crates[self->count] = crate;
    CrateList_AddNode(self, crate);
    idx = self->count;
    self->count = idx + 1;
    return idx;
}

void CrateList_Destroy(struct crate_list *self)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        struct crate *crate = self->crates[i];
        if (crate != NULL) {
            crate->sprite.base.vtable->Destroy(crate, 1);
            self->crates[i] = NULL;
        }
    }
    self->count = 0;
    CrateList_ResetGrid(self);
    mem_free(self->crates);
}

void CrateList_Append(struct crate_list *self, struct crate *crate)
{
    s32 col = Q8_TO_INT(crate->sprite.base.x) >> 5;
    if (self->heads[col] == NULL) {
        self->heads[col] = crate;
        self->tails[col] = crate;
        crate->prev = NULL;
        crate->next = NULL;
    } else {
        self->tails[col]->next = crate;
        crate->prev = self->tails[col];
        crate->next = NULL;
        self->tails[col] = crate;
    }
}

void CrateList_Detach(struct crate_list *self, struct crate *crate)
{
    s32 col = Q8_TO_INT(crate->sprite.base.x) >> 5;
    if (crate->tntTimer != 0 || crate->isFalling)
        col = 255;
    CrateList_Unlink(self, crate, col);
}

void CrateList_ResetGrid(struct crate_list *self)
{
    s32 i;

    self->activeHead = NULL;
    self->activeTail = NULL;
    for (i = 255; i >= 0; i--) {
        self->heads[i] = NULL;
        self->tails[i] = NULL;
    }
}
