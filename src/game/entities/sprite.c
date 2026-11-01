#include "core.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/entities/entity.h"

/* Lógica Principal de Animación, Hitboxes Orientados y Dibujo de Sprites (Sprite)
 * Resuelve la orientación horizontal/vertical de los cuadros de colisión (cuerpo, ataque y animación)
 * según los bits de espejo (flipX/flipY) y avanza el temporizador de frames.
 */

extern void *gPlayer;
extern s32 gPlayer_TouchesBox(void *player, struct aabb *box);
extern void gPlayer_HandleEvent(void *player, s32 from, s32 event, s32 arg);
extern void *gSpriteRenderer;
extern void SpriteRenderer_DrawPieces(void *renderer, struct sprite_obj *part, s32 *pos);
extern void SpriteRenderer_DrawAffinePieces(void *renderer, struct sprite_obj *part, s32 *pos);

static inline struct aabb OrientedQuadBox(struct sprite_obj *self, const struct hitbox_quad *quad)
{
    struct aabb box;

    if (self->mirrorBits.flipX < 0)
        box.x = Q8_TO_INT(self->base.x) - quad->offX - quad->w;
    else
        box.x = Q8_TO_INT(self->base.x) + quad->offX;

    if (self->mirrorBits.flipY < 0)
        box.y = Q8_TO_INT(self->base.y) - quad->offY - quad->h;
    else
        box.y = Q8_TO_INT(self->base.y) + quad->offY;

    box.w = quad->w;
    box.h = quad->h;
    return box;
}

s32 Sprite_CheckPlayerContact(struct sprite_obj *self)
{
    struct aabb box;

    if (!((self->base.f.flags >> ENTITY_BIT_CONTACT) & 1))
        return 0;

    box = Sprite_GetAnimHitbox(self);
    if (!gPlayer_TouchesBox(gPlayer, &box))
        return 0;

    gPlayer_HandleEvent(gPlayer, 0, self->base.kind, 0);
    self->base.f.b.bit3 = 1;
    return 1;
}

const struct hitbox_quad *Sprite_GetBounds(struct sprite_obj *self)
{
    const struct sprite_anim *anim = Sprite_GetAnim(self);
    return &anim->hitboxes[0];
}

struct aabb Sprite_GetAnimBounds(struct sprite_obj *self)
{
    const struct sprite_anim *anim = Sprite_GetAnim(self);
    return OrientedQuadBox(self, &anim->hitboxes[1]);
}

struct aabb Sprite_GetAnimHitbox(struct sprite_obj *self)
{
    const struct hitbox_quad *quad = self->base.vtable->GetBounds(self);
    return OrientedQuadBox(self, quad);
}

struct aabb Sprite_GetAttackBox(struct sprite_obj *self)
{
    const struct hitbox_quad *quad = Sprite_GetFrameAttackBox(self);
    return OrientedQuadBox(self, quad);
}

struct aabb Sprite_GetBodyBox(struct sprite_obj *self)
{
    const struct hitbox_quad *quad = Sprite_GetFrameBodyBox(self);
    return OrientedQuadBox(self, quad);
}

s32 Sprite_GetPriority(struct sprite_obj *self)
{
    (void)self;
    return 2;
}

void Sprite_DrawWithOffset(struct sprite_obj *self, s16 dx, s16 dy)
{
    s32 pos[2];

    if (self->base.f.b.blink)
        return;

    if (!self->screenSpace) {
        struct vec2 scr = WorldToScreen(Q8_TO_INT(self->base.x), Q8_TO_INT(self->base.y));
        pos[0] = scr.x;
        pos[1] = scr.y;
    } else {
        pos[0] = Q8_TO_INT(self->base.x);
        pos[1] = Q8_TO_INT(self->base.y);
    }
    pos[0] += dx;
    pos[1] += dy;

    if (!self->affine)
        SpriteRenderer_DrawPieces(gSpriteRenderer, self, pos);
    else
        SpriteRenderer_DrawAffinePieces(gSpriteRenderer, self, pos);
}

void Sprite_Draw(struct sprite_obj *self)
{
    Sprite_DrawWithOffset(self, 0, 0);
}

void Sprite_AdvanceAnim(struct sprite_obj *self)
{
    u8 duration;

    if (!self->animating)
        return;

    duration = Sprite_GetAnim(self)->duration;
    if (duration != 0) {
        self->stepTimer++;
        if (self->stepTimer >= duration) {
            self->frame++;
            if (self->frame >= Sprite_GetAnim(self)->frameCount) {
                if (Sprite_GetAnim(self)->looping) {
                    self->frame = 0;
                } else {
                    self->frame--;
                    self->animDone = 1;
                }
            }
            self->stepTimer = 0;
        }
    }
}

void Sprite_Update(struct sprite_obj *self)
{
    Sprite_AdvanceAnim(self);
}

s32 Sprite_HitboxOverlaps(struct sprite_obj *self, struct aabb *region)
{
    struct aabb box = Sprite_GetAnimHitbox(self);
    return AabbOverlaps(&box, region);
}

s32 Sprite_OverlapsRect(struct sprite_obj *self, struct aabb *region)
{
    struct aabb box = Sprite_GetAnimBounds(self);
    return AabbOverlaps(&box, region);
}
