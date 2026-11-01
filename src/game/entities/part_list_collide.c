#include "core.h"
#include "engine/sys/memory.h"
#include "game/entities/entity.h"

/* Gestión de Contenedor y Colisión Entre Objetos de PartList
 * Incluye inicialización/destrucción de listas de sala, inserción, eliminación,
 * culling fuera de cámara y resolución de impactos entre objetos móviles.
 */

#define EVENT_BUMP 4

void PartList_Cull(struct part_list *self)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        struct sprite_obj *part = self->items[i];
        if (!part->base.vtable->IsNearCamera(part) &&
            !((part->base.f.flags >> ENTITY_BIT_ALWAYS_ACTIVE) & 1)) {
            part->base.vtable->Destroy(part, 1);
            self->items[i] = NULL;
        }
    }
}

void PartList_Clear(struct part_list *self)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        struct sprite_obj *part = self->items[i];
        if (part != NULL) {
            part->base.vtable->Destroy(part, 1);
            self->items[i] = NULL;
        }
    }
    self->count = 0;
    self->visibleCount = 0;
}

void PartList_CollideClass(struct part_list *self, s32 classId)
{
    s32 i;

    for (i = 0; i < self->visibleCount; i++) {
        struct sprite_obj *part = self->visible[i];
        if (classId == -1 || part->base.vtable->GetClassId(part) == classId) {
            part->base.vtable->CheckPlayerContact(part);
        }
    }
}

void PartList_CollideWithObject(struct part_list *self, struct aabb box,
                                struct moving_sprite *part, struct moving_sprite *other)
{
    struct aabb partBox = Sprite_GetAnimHitbox(&part->sprite);
    (void)self;

    if (!AabbOverlaps(&box, &partBox))
        return;

    if ((part->sprite.base.f.bytes.flags2 >> ENTITY_BIT2_VULNERABLE) & 1) {
        part->sprite.base.vtable->HandleEvent(part, 1, EVENT_BUMP, (s32)other);
        other->sprite.base.vtable->HandleEvent(other, 1, EVENT_BUMP, (s32)part);
    }
}

void PartList_Draw(struct part_list *self)
{
    s32 i;

    for (i = 0; i < self->visibleCount; i++) {
        struct sprite_obj *part = self->visible[i];
        part->base.vtable->Draw(part);
    }
}

void PartList_Remove(struct part_list *self, struct sprite_obj *part)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->items[i] == part) {
            self->items[i] = NULL;
            break;
        }
    }
}

void PartList_RemoveAt(struct part_list *self, s32 index)
{
    if (index < self->count) {
        self->items[index] = NULL;
    }
}

void PartList_Add(struct part_list *self, struct sprite_obj *part)
{
    if (self->count != self->capacity) {
        self->items[self->count] = part;
        self->count++;
    }
}

void PartList_Destroy(struct part_list *self)
{
    PartList_Clear(self);
    mem_free(self->items);
    mem_free(self->visible);
}

void PartList_Init(struct part_list *self, s32 capacity)
{
    self->capacity = capacity;
    self->count = 0;
    self->visibleCount = 0;
    self->items = (struct sprite_obj **)mem_alloc(capacity * sizeof(struct sprite_obj *), MEM_HEAP_EWRAM);
    self->visible = (struct sprite_obj **)mem_alloc(capacity * sizeof(struct sprite_obj *), MEM_HEAP_EWRAM);
}
