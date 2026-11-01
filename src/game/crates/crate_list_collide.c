#include "core.h"
#include "game/crates/crate.h"

/* Colisión de Objetos y Jugador contra la Lista Activa de Cajas (`CrateList_Collide`)
 * Recorre `activeHead` para resolver impactos de objetos móviles o encolar contactos con Crash.
 */

extern void *gPlayer;
extern struct collision_queue gCollisionQueue;

extern void CollisionQueue_Add(struct collision_queue *self, void *entity, struct aabb *box, u8 flags);

void CrateList_Collide(struct crate_list *self, struct aabb box, s32 mask, struct moving_sprite *obj)
{
    struct crate *crate;

    if ((void *)obj == gPlayer) {
        for (crate = self->activeHead; crate != NULL; crate = crate->activeNext) {
            if (!((crate->sprite.base.f.flags >> ENTITY_BIT_CONTACT) & 1) ||
                !(crate->sprite.base.f.bytes.flags2 & 1))
                continue;
            CrateList_CollideWithPlayer(self, &box, crate);
        }
    } else if ((mask & 8) == 0) {
        for (crate = self->activeHead; crate != NULL; crate = crate->activeNext) {
            if (!((crate->sprite.base.f.flags >> ENTITY_BIT_CONTACT) & 1) ||
                !(crate->sprite.base.f.bytes.flags2 & 1))
                continue;
            if (CrateList_CollideWithObject(self, &box, crate, obj) == 1)
                break;
        }
    }
}

void CrateList_CollideWithPlayer(struct crate_list *self, struct aabb *box, struct crate *crate)
{
    struct aabb crateBox;
    (void)self;

    if (crate->state == CRATE_STATE_BROKEN || crate->kind == CRATE_KIND_OUTLINE)
        return;

    crateBox = Sprite_GetAnimBounds(&crate->sprite);
    crateBox.y = Q8_TO_INT(crate->sprite.base.y) - CRATE_HEIGHT_PX;
    crateBox.h = CRATE_HEIGHT_PX;

    if (AabbOverlaps(box, &crateBox)) {
        CollisionQueue_Add(&gCollisionQueue, crate, &crateBox, 0);
    }
}

void CrateList_CollidePlayer(struct crate_list *self)
{
    struct crate *crate;

    for (crate = self->activeHead; crate != NULL; crate = crate->activeNext) {
        if ((crate->sprite.base.f.flags >> ENTITY_BIT_CONTACT) & 1) {
            Crate_CollideWithPlayer(crate);
        }
    }
}
