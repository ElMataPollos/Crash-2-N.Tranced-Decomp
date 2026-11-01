#include "core.h"
#include "game/crates/crate.h"

/* Clase Base de Cajas (Crate) y Resolución de Colisiones con el Jugador
 * Gestiona la jerarquía vertical de cajas apiladas (`above`/`below`), límites de cámara
 * y coordina las colisiones del jugador contra cajas, partes de escenario y enemigos.
 */

extern struct vec2 gCameraPos;
extern void *gPlayer;
extern struct crate_list *gCrateList;
extern struct part_list *gPartList;
extern struct collision_queue gCollisionQueue;

extern void Player_UpdateContacts(void *player);
extern void CollisionQueue_Resolve(struct collision_queue *self);

s32 Crate_IsInsideRect(struct crate *self, const struct aabb *rect)
{
    return (u32)(Q8_TO_INT(self->sprite.base.x) - rect->x) <= (u32)rect->w &&
           (u32)(Q8_TO_INT(self->sprite.base.y) - rect->y) <= (u32)rect->h;
}

void ResolvePlayerCollisions(void)
{
    CrateList_CollidePlayer(gCrateList);
    PartList_CollideClass(gPartList, 4);
    PartList_CollideClass(gPartList, 2);
    Player_UpdateContacts(gPlayer);
    CollisionQueue_Resolve(&gCollisionQueue);
}

struct crate *Crate_GetBelow(struct crate *self) { return self->below; }
struct crate *Crate_GetAbove(struct crate *self) { return self->above; }
void Crate_SetBelow(struct crate *self, struct crate *below) { self->below = below; }
void Crate_SetAbove(struct crate *self, struct crate *above) { self->above = above; }
s32 Crate_GetClassId(struct crate *self) { (void)self; return 3; }

void Crate_Destroy(struct crate *self)
{
    Sprite_Destroy(&self->sprite);
}

void Crate_Init(struct crate *self)
{
    Sprite_Init(&self->sprite);
}
