#include "core.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/entities/entity.h"

/* Métodos Accesores, Consultas de Frame y Ciclo de Vida de SpriteObj
 * Contiene los 58 métodos de estado de animación, espejo, paleta, prioridad y flags de colisión.
 */

extern struct palette_cache *gPaletteCache;
extern const struct entity_vtable gSpriteObjVtable;

struct camera_view_box {
    s32 x;
    s32 y;
    struct aabb screenBox;
};
extern struct camera_view_box *gCamera;

u8 Sprite_IsOnScreen(struct sprite_obj *self)
{
    if (!self->screenSpace)
        return self->base.vtable->OverlapsRect(self, &gCamera->screenBox);
    return 1;
}

u8 Sprite_IsNearCamera(struct sprite_obj *self)
{
    if (!self->screenSpace)
        return Entity_IsNearCamera(&self->base);
    return 1;
}

s32 Sprite_IsInsideRect(struct sprite_obj *self, struct aabb *box)
{
    if (!self->screenSpace)
        return Entity_IsInsideRect(&self->base, box);
    return 1;
}

s32 Sprite_ApplyVelocity(struct sprite_obj *self)
{
    (void)self;
    return 0;
}

const struct sprite_anim *Sprite_GetAnim(struct sprite_obj *self)
{
    return &self->bank->anims[self->tag];
}

const struct sprite_frame *Sprite_GetFrame(struct sprite_obj *self)
{
    const struct sprite_anim *anim = Sprite_GetAnim(self);
    return &anim->frames[self->frame];
}

const struct sprite_point *Sprite_GetFrameAnchor(struct sprite_obj *self)
{
    return &Sprite_GetFrame(self)->anchor;
}

const struct hitbox_quad *Sprite_GetFrameThirdBox(struct sprite_obj *self)
{
    return &Sprite_GetFrame(self)->thirdBox;
}

const struct hitbox_quad *Sprite_GetFrameAttackBox(struct sprite_obj *self)
{
    return &Sprite_GetFrame(self)->attackBox;
}

const struct hitbox_quad *Sprite_GetFrameBodyBox(struct sprite_obj *self)
{
    return &Sprite_GetFrame(self)->bodyBox;
}

const u8 *Sprite_GetTileBase(struct sprite_obj *self)
{
    return self->bank->tiles;
}

s32 Sprite_GetAnimPaletteSlot(struct sprite_obj *self)
{
    s32 pal = self->palette;
    if (pal == 0xF) {
        u8 id = Sprite_GetAnim(self)->paletteId;
        return PaletteCache_GetSlot(gPaletteCache, id);
    }
    return pal;
}

void Sprite_SetFrameIndex(struct sprite_obj *self, s32 step)
{
    u8 count = Sprite_GetAnim(self)->frameCount;
    if (step >= count)
        self->frame = count - 1;
    else
        self->frame = step;
}

s32 Sprite_GetClassId(struct sprite_obj *self)
{
    (void)self;
    return 3;
}

void Sprite_Reset(struct sprite_obj *self)
{
    Entity_Reset(&self->base);
    self->lastHitbox = NULL;
    self->bank = NULL;
    self->dir = 0;
    self->screenSpace = 0;
    self->mirror = 0;
    self->palette = 0xF;
    self->animating = 1;
    self->tag = 0;
    self->frame = 0;
    self->stepTimer = 0;
    self->animDone = 0;
    self->affine = 0;
    self->mirrorBits.priority = 2;
}

void Sprite_Init(struct sprite_obj *self)
{
    self->base.vtable = &gSpriteObjVtable;
    Sprite_Reset(self);
}

void Sprite_Destroy(struct sprite_obj *self)
{
    (void)self;
}

struct sprite_obj *Sprite_Create(u16 id, u16 x, u16 y, u16 unused)
{
    struct sprite_obj *self = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    (void)unused;
    if (self != NULL) {
        Sprite_Init(self);
        self->base.id = id;
        self->base.x = INT_TO_Q8(x);
        self->base.y = INT_TO_Q8(y);
    }
    return self;
}

u8 Sprite_GetScreenSpace(struct sprite_obj *self) { return self->screenSpace; }
void Sprite_SetScreenSpace(struct sprite_obj *self, u8 value) { self->screenSpace = value; }
s32 Sprite_IsHidden(struct sprite_obj *self) { return (self->base.f.flags >> ENTITY_BIT_BLINK) & 1; }
void Sprite_ToggleHidden(struct sprite_obj *self) { self->base.f.bytes.flags0 ^= ENTITY_FLAG_BLINK; }
s32 Sprite_IsSolid(struct sprite_obj *self) { return (self->base.f.bytes.flags2 >> ENTITY_BIT2_SOLID) & 1; }
void Sprite_ClearSolid(struct sprite_obj *self) { self->base.f.b.solid = 0; }
void Sprite_SetSolid(struct sprite_obj *self) { self->base.f.b.solid = 1; }
s32 Sprite_IsVulnerable(struct sprite_obj *self) { return (self->base.f.bytes.flags2 >> ENTITY_BIT2_VULNERABLE) & 1; }
void Sprite_ClearVulnerable(struct sprite_obj *self) { self->base.f.b.vulnerable = 0; }
void Sprite_SetVulnerable(struct sprite_obj *self) { self->base.f.b.vulnerable = 1; }
void Sprite_ResetAnimIndex(struct sprite_obj *self) { self->tag = 0; }
s32 Sprite_IsCollisionEnabled(struct sprite_obj *self) { return self->base.f.bytes.flags2 & 1; }
void Sprite_DisableCollision(struct sprite_obj *self) { self->base.f.b.collides = 0; }
void Sprite_EnableCollision(struct sprite_obj *self) { self->base.f.b.collides = 1; }
u8 Sprite_GetAnimating(struct sprite_obj *self) { return self->animating; }
void Sprite_SetAnimating(struct sprite_obj *self, u8 value) { self->animating = value; }
void Sprite_SetFlipX(struct sprite_obj *self, u8 value) { self->mirrorFlags.mirrorX = value; }
void Sprite_SetFlipY(struct sprite_obj *self, u8 value) { self->mirrorFlags.mirrorY = value; }
void Sprite_SetAnimDone(struct sprite_obj *self, u8 value) { self->animDone = value; }
u8 Sprite_GetAnimPaletteId(struct sprite_obj *self) { return Sprite_GetAnim(self)->paletteId; }
s32 Sprite_GetPalette(struct sprite_obj *self) { return self->palette; }
void Sprite_SetPalette(struct sprite_obj *self, s32 value) { self->palette = (u8)value; }
void Sprite_SetBank(struct sprite_obj *self, const struct sprite_bank *bank) { self->bank = bank; }
const struct sprite_bank *Sprite_GetBank(struct sprite_obj *self) { return self->bank; }
u8 Sprite_IsAnimLooping(struct sprite_obj *self) { return Sprite_GetAnim(self)->looping; }
u8 Sprite_GetAnimFrameCount(struct sprite_obj *self) { return Sprite_GetAnim(self)->frameCount; }
u8 Sprite_GetAnimDuration(struct sprite_obj *self) { return Sprite_GetAnim(self)->duration; }
void Sprite_ResetFrameIndex(struct sprite_obj *self) { self->frame = 0; }
void Sprite_SetFrameTimer(struct sprite_obj *self, s32 value) { self->stepTimer = value; }
void Sprite_ResetFrameTimer(struct sprite_obj *self) { self->stepTimer = 0; }
void Sprite_SetAnimIndex(struct sprite_obj *self, u8 value) { self->tag = value; }

void Sprite_SetAnim(struct sprite_obj *self, u8 index)
{
    self->tag = index;
    self->stepTimer = 0;
    self->frame = 0;
    self->animDone = 0;
}

void Sprite_IncFrameIndex(struct sprite_obj *self) { self->frame++; }
void Sprite_IncFrameTimer(struct sprite_obj *self) { self->stepTimer++; }
void Sprite_SetMoveAxes(struct sprite_obj *self, u8 value) { self->dir = value; }
u8 Sprite_GetMoveAxes(struct sprite_obj *self) { return self->dir; }
s32 Sprite_GetFrameIndex(struct sprite_obj *self) { return self->frame; }
s32 Sprite_GetFrameTimer(struct sprite_obj *self) { return self->stepTimer; }
u8 Sprite_GetAnimIndex(struct sprite_obj *self) { return self->tag; }
s32 Sprite_GetGfxMode(struct sprite_obj *self) { return self->mirrorFlags.gfxMode; }
void Sprite_SetGfxMode(struct sprite_obj *self, s32 value) { self->mirrorFlags.gfxMode = (u8)value; }
s32 Sprite_GetFlipX(struct sprite_obj *self) { return self->mirrorFlags.mirrorX; }
s32 Sprite_GetFlipY(struct sprite_obj *self) { return self->mirrorFlags.mirrorY; }
u8 Sprite_GetAnimDone(struct sprite_obj *self) { return self->animDone; }
s32 Sprite_GetMosaic(struct sprite_obj *self) { return self->mirrorFlags.mosaic; }
s32 Sprite_GetOamPalette(struct sprite_obj *self) { return self->palette; }
s32 Sprite_GetColorMode(struct sprite_obj *self) { return self->mirrorFlags.colorMode; }
u16 Sprite_GetAffine(struct sprite_obj *self) { return self->affine; }
void Sprite_SetAffine(struct sprite_obj *self, u16 value) { self->affine = value; }
void Sprite_SetPriority(struct sprite_obj *self, s32 value) { self->mirrorFlags.priority = (u8)value; }
