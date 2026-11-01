#include "core.h"
#include "game/entities/entity.h"

/* Lista Activa de Objetos/Sprites de la Sala (PartList: Update, Collide, CollideWithPlayer)
 * Compacta las entidades eliminadas (`gone`), llena la lista de entidades visibles en cámara
 * y despacha las pruebas de colisión contra el jugador y otros objetos móviles.
 */

extern void *gPlayer;
extern void PartList_CollideWithObject(struct part_list *self, struct aabb box,
                                       struct moving_sprite *part, struct moving_sprite *other);

void PartList_Update(struct part_list *self)
{
    s32 i = 0;

    while (i < self->count) {
        if (self->items[i]->base.f.flags & ENTITY_FLAG_GONE) {
            struct sprite_obj *doomed = self->items[i];
            if (doomed != NULL)
                doomed->base.vtable->Destroy(doomed, 1);
            self->items[i] = NULL;
        }
        i++;
    }

    i = 0;
    self->visibleCount = 0;
    while (i < self->count) {
        if (self->items[i] == NULL) {
            s32 j = i;
            self->count--;
            while (j < self->count) {
                self->items[j] = self->items[j + 1];
                j++;
            }
            self->items[self->count] = NULL;
        } else {
            struct sprite_obj *part = self->items[i];
            if (((part->base.f.flags >> ENTITY_BIT_ALWAYS_ACTIVE) & 1) ||
                part->base.vtable->IsNearCamera(part)) {
                part->base.vtable->Update(part);
                if (part->base.vtable->IsOnScreen(part)) {
                    self->visible[self->visibleCount] = part;
                    self->visibleCount++;
                }
            }
            i++;
        }
    }
}

void PartList_Collide(struct part_list *self, struct aabb box, s32 unused, struct moving_sprite *other)
{
    s32 i;
    (void)unused;

    for (i = 0; i < self->visibleCount; i++) {
        struct sprite_obj *part = self->visible[i];

        if ((struct moving_sprite *)part == other)
            continue;
        if (!((part->base.f.flags >> ENTITY_BIT_CONTACT) & 1) ||
            !(part->base.f.bytes.flags2 & 1))
            continue;
        if (part->base.vtable->GetClassId(part) <= 4)
            continue;

        if ((void *)other == gPlayer) {
            struct aabb copy = box;
            PartList_CollideWithPlayer(self, copy, (struct moving_sprite *)part);
        } else {
            struct aabb copy = box;
            PartList_CollideWithObject(self, copy, (struct moving_sprite *)part, other);
        }
    }
}

void PartList_CollideWithPlayer(struct part_list *self, struct aabb box, struct moving_sprite *part)
{
    struct aabb partBox = Sprite_GetAnimHitbox(&part->sprite);
    (void)self;

    if (AabbOverlaps(&box, &partBox)) {
        part->sprite.base.vtable->TouchPlayer(part);
    }
}
