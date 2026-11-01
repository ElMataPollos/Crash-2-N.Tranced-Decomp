#include "core.h"
#include "game/crates/crate.h"

/* Detección de Impacto de Animación del Jugador y Resolución de Pila (`crate_hit.c`)
 * Comprueba si una animación candidata del jugador tocaría una caja, evalúa solapamiento
 * con ensanchamiento por rebote (`bumped`) y determina qué caja de una pila recibe el golpe.
 */

extern struct moving_sprite *gPlayer;
extern const u8 gCrateKindExplosive[];

extern void Crate_Explode(struct crate *self, u8 nearPlayer);
extern void Crate_BreakInStack(struct crate *self, u8 flag, u8 once, u32 dir);

u8 Crate_PlayerAnimWouldTouch(struct crate *self, s32 action)
{
    struct aabb a;
    struct aabb b;
    s32 px, py;
    const struct sprite_anim *anim;
    const struct hitbox_quad *q;
    u8 k = self->kind;

    if (k == CRATE_KIND_OUTLINE || k == CRATE_KIND_NITRO)
        return 0;

    anim = &self->sprite.bank->anims[self->sprite.tag];
    q = &anim->box[0];
    px = Q8_TO_INT(self->sprite.base.x);
    py = Q8_TO_INT(self->sprite.base.y);
    SetAabbPos(&a, q->x1 + px, q->y1 + py);
    SetAabbSize(&a, q->w, q->h);

    px = Q8_TO_INT(gPlayer->sprite.base.x);
    py = Q8_TO_INT(gPlayer->sprite.base.y);
    anim = &gPlayer->sprite.bank->anims[gPlayer->sprite.tag];
    q = &anim->box[0];
    SetAabbPos(&b, q->x1 + px, q->y1 + py);
    SetAabbSize(&b, q->w, q->h);

    if (AabbOverlapsInclusiveX(&a, &b))
        return 0;

    q = &gPlayer->sprite.bank->anims[action].box[0];
    SetAabbPos(&b, q->x1 + px, q->y1 + py);
    SetAabbSize(&b, q->w, q->h);

    return AabbOverlapsInclusiveX(&a, &b) == 1;
}

u8 Crate_PlayerHitboxOverlapsAt(struct crate *self, const struct hitbox_quad *quad,
                                struct aabb *box, s32 xOffset, s32 yOffset)
{
    struct aabb b;
    (void)self;

    SetAabbPos(&b, quad->x1 + xOffset, quad->y1 + yOffset);
    SetAabbSize(&b, quad->w, quad->h);
    if (gPlayer->sprite.mirrorBits.flipX < 0)
        b.x = xOffset * 2 - (b.x + b.w);
    if (gPlayer->sprite.mirrorBits.flipY < 0)
        b.y = yOffset * 2 - (b.y + b.h);

    return AabbOverlaps(box, &b) != 0;
}

struct crate *Crate_ResolveStackHit(struct crate *self, struct aabb *box, u8 *foundFlag)
{
    struct crate *hit = self;
    struct crate *next = hit->above;
    struct crate *prev = hit->below;
    const struct hitbox_quad *q;
    struct aabb b;
    s32 px, py;

    if (next == NULL && prev == NULL)
        return hit;

    *foundFlag = 1;
    if (prev == NULL || prev->state == CRATE_STATE_BROKEN)
        return hit;

    q = &prev->sprite.bank->anims[prev->sprite.tag].box[0];
    px = Q8_TO_INT(prev->sprite.base.x);
    py = Q8_TO_INT(prev->sprite.base.y);
    SetAabbPos(&b, q->x1 + px, q->y1 + py);
    SetAabbSize(&b, q->w, q->h);
    if (AabbOverlaps(&b, box))
        hit = prev;

    return hit;
}

void Crate_BreakIfTouchedByPlayer(struct crate *self)
{
    struct aabb a;
    struct aabb b;
    const struct hitbox_quad *q;
    s32 px, py;

    if (self->state == CRATE_STATE_BROKEN)
        return;

    q = &self->sprite.bank->anims[self->sprite.tag].box[0];
    px = Q8_TO_INT(self->sprite.base.x);
    py = Q8_TO_INT(self->sprite.base.y);
    SetAabbPos(&a, q->x1 + px, q->y1 + py);
    SetAabbSize(&a, q->w, q->h);

    px = Q8_TO_INT(gPlayer->sprite.base.x);
    py = Q8_TO_INT(gPlayer->sprite.base.y);
    q = &gPlayer->sprite.bank->anims[gPlayer->sprite.tag].box[0];
    SetAabbPos(&b, q->x1 + px, q->y1 + py);
    SetAabbSize(&b, q->w, q->h);

    if (AabbOverlaps(&a, &b)) {
        if (gCrateKindExplosive[self->kind] == 1)
            Crate_Explode(self, 1);
        else
            Crate_BreakInStack(self, 0, 0, 0);
    }
}
