#include "core.h"
#include "engine/sys/memory.h"
#include "game/entities/entity.h"

/* Entidad de Sprite Terrestre con Anclaje al Suelo/Techo (GroundSprite)
 * Mantiene el borde inferior o superior del hitbox anclado al suelo/techo cuando cambia el frame
 * de animación, evitando saltos verticales al cambiar la altura del hitbox.
 */

extern void MovingSprite_Update(struct moving_sprite *self);
extern void MovingSprite_Reset(struct moving_sprite *self);
extern void Sprite_Init(struct sprite_obj *self);

static inline void KeepHitboxAnchored(struct ground_sprite *self)
{
    const struct hitbox_quad *box = self->moving.sprite.base.vtable->GetBounds(&self->moving.sprite.base);
    const struct hitbox_quad *prev = self->moving.sprite.lastHitbox;

    if (prev != box && prev != NULL) {
        if (self->moving.hitAxes == PART_DIR_DOWN) {
            s32 prevBottom = prev->offY + prev->h;
            s32 bottom = box->offY + box->h;

            if (prevBottom != bottom)
                self->moving.sprite.base.y += INT_TO_Q8(prevBottom - bottom);
        } else if (self->moving.hitAxes == PART_DIR_UP) {
            s32 prevTop = prev->offY;
            s32 top = box->offY;

            if (prevTop != top)
                self->moving.sprite.base.y += INT_TO_Q8(prevTop - top);
        }
    }
    self->moving.sprite.lastHitbox = box;
}

void GroundSprite_Update(struct ground_sprite *self)
{
    MovingSprite_Update(&self->moving);
    KeepHitboxAnchored(self);
}

void GroundSprite_AnchorHitbox(struct ground_sprite *self)
{
    KeepHitboxAnchored(self);
}

void GroundSprite_Draw(struct ground_sprite *self)
{
    Sprite_Draw(&self->moving.sprite);
}

s32 GroundSprite_GetClassId(struct ground_sprite *self)
{
    (void)self;
    return 6;
}

void GroundSprite_Reset(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.collides = 1;
    self->moving.sprite.base.f.b.vulnerable = 1;
    self->moving.speedX = 0;
    self->moving.speedY = 0;
    self->moving.rampX.start = 0;
    self->moving.rampX.step = 0;
    self->moving.rampX.target = 0;
    self->moving.rampY.start = 0;
    self->moving.rampY.step = 0;
    self->moving.rampY.target = 0;
    self->moving.hitAxes = PART_DIR_DOWN;
    self->moving.sprite.dir = 0;
    self->moving.mover = NULL;
    self->type = 0;
    self->moving.sprite.lastHitbox = NULL;
    self->moving.sprite.base.f.b.floorProbe = 1;
}

void GroundSprite_Init(struct ground_sprite *self)
{
    Sprite_Init(&self->moving.sprite);
    MovingSprite_Reset(&self->moving);
    GroundSprite_Reset(self);
}

struct ground_sprite *GroundSprite_Create(u16 id, u16 x, u16 y, u16 unused)
{
    struct ground_sprite *self = (struct ground_sprite *)mem_alloc(sizeof(struct ground_sprite), MEM_HEAP_EWRAM);
    (void)unused;
    if (self != NULL) {
        GroundSprite_Init(self);
        self->moving.sprite.base.id = id;
        self->moving.sprite.base.x = INT_TO_Q8(x);
        self->moving.sprite.base.y = INT_TO_Q8(y);
    }
    return self;
}

void GroundSprite_Destroy(struct ground_sprite *self)
{
    (void)self;
}

u8 GroundSprite_IsGrounded(struct ground_sprite *self)
{
    return (self->moving.sprite.base.f.bytes.flags2 >> ENTITY_BIT2_GROUNDED) & 1;
}

void GroundSprite_ClearGrounded(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.grounded = 0;
}

void GroundSprite_SetGrounded(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.grounded = 1;
}

u8 GroundSprite_IsFloorProbeEnabled(struct ground_sprite *self)
{
    return self->moving.sprite.base.f.bytes.flags2 & ENTITY_FLAG2_FLOOR_PROBE;
}

void GroundSprite_DisableFloorProbe(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.floorProbe = 0;
}

void GroundSprite_EnableFloorProbe(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.floorProbe = 1;
}

void GroundSprite_ClearFlag5(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.unk_5 = 0;
}

void GroundSprite_SetFlag5(struct ground_sprite *self)
{
    self->moving.sprite.base.f.b.unk_5 = 1;
}

u8 GroundSprite_GetFlag5(struct ground_sprite *self)
{
    return (self->moving.sprite.base.f.flags >> ENTITY_BIT_UNK5) & 1;
}

struct ctrl *GroundSprite_GetMover(struct ground_sprite *self)
{
    return self->moving.mover;
}
