#include "core.h"
#include "engine/sys/memory.h"
#include "game/entities/entity.h"

/* Implementación de la Clase Base de Entidades (Entity)
 * Gestiona coordenadas en punto fijo Q8, hitboxes base, conversión mundo-a-pantalla
 * y pruebas de visibilidad respecto al viewport de la cámara.
 */

struct camera_view {
    s32 x;
    s32 y;
    struct aabb screenBox;
};

extern struct camera_view *gCamera;
extern s32 gPlayer_TouchesBox(void *player, struct aabb *box);
extern void gPlayer_HandleEvent(void *player, s32 from, s32 event, s32 arg);
extern void *gPlayer;
extern const struct entity_vtable gEntityVtable;

u8 Entity_IsNearCamera(struct entity *self)
{
    struct aabb region;
    struct aabb *cam = &gCamera->screenBox;
    s32 w = cam->w;
    s32 x = cam->x - w / 2;
    s32 h = cam->h;
    s32 y = cam->y - h / 2;

    region.x = x;
    region.y = y;
    region.w = w * 2;
    region.h = h * 2;
    return self->vtable->OverlapsRect(self, &region);
}

s32 Entity_CheckPlayerContact(struct entity *self)
{
    struct aabb box;
    const struct hitbox_quad *quad;

    if (!((self->f.flags >> ENTITY_BIT_CONTACT) & 1))
        return 0;

    quad = self->vtable->GetBounds(self);
    box.x = Q8_TO_INT(self->x) + quad->offX;
    box.y = Q8_TO_INT(self->y) + quad->offY;
    box.w = quad->w;
    box.h = quad->h;

    if (!gPlayer_TouchesBox(gPlayer, &box))
        return 0;

    gPlayer_HandleEvent(gPlayer, 0, self->kind, 0);
    self->f.b.bit3 = 1;
    return 1;
}

void Entity_Draw(struct entity *self)
{
    (void)self;
}

void Entity_Update(struct entity *self)
{
    (void)self;
}

const struct hitbox_quad *Entity_GetBounds(struct entity *self)
{
    return (const struct hitbox_quad *)&self->halfW;
}

void Entity_SetSize(struct entity *self, s32 w, s32 h)
{
    self->rawW = (u8)w;
    self->rawH = (u8)h;
    self->halfW = (s16)(-((u8)w) / 2);
    self->halfH = (s16)(-((u8)h) / 2);
}

s32 Entity_OverlapsRect(struct entity *self, struct aabb *region)
{
    struct aabb box;
    const struct hitbox_quad *quad = self->vtable->GetBounds(self);

    box.x = Q8_TO_INT(self->x) + quad->offX;
    box.y = Q8_TO_INT(self->y) + quad->offY;
    box.w = quad->w;
    box.h = quad->h;
    return AabbOverlaps(&box, region);
}

u8 Entity_IsOnScreen(struct entity *self)
{
    return self->vtable->OverlapsRect(self, &gCamera->screenBox);
}

s32 Entity_IsInsideRect(struct entity *self, struct aabb *box)
{
    s32 px = Q8_TO_INT(self->x);
    s32 py;

    if (px >= box->x && px <= box->x + box->w) {
        py = Q8_TO_INT(self->y);
        if (py >= box->y && py <= box->y + box->h)
            return 1;
    }
    return 0;
}

struct vec2 WorldToScreen(s32 x, s32 y)
{
    struct vec2 out;
    out.x = x - Q8_TO_INT(gCamera->x);
    out.y = y - Q8_TO_INT(gCamera->y);
    return out;
}

struct vec2 WorldPosToScreen(struct vec2 pos)
{
    struct vec2 out;
    out.x = Q8_TO_INT(pos.x - gCamera->x);
    out.y = Q8_TO_INT(pos.y - gCamera->y);
    return out;
}

void Entity_Reset(struct entity *self)
{
    self->x = 0;
    self->y = 0;
    self->id = ENTITY_ID_NONE;
    self->kind = 0;
    self->f.b.gone = 0;
    self->f.b.attacks = 0;
    self->f.b.visible = 1;
    self->f.b.bit3 = 0;
    self->f.b.active = 0;
    self->rawW = 16;
    self->rawH = 16;
    self->halfW = -8;
    self->halfH = -8;
}

struct entity *Entity_Create(u16 id, u16 x, u16 y, u16 unused)
{
    struct entity *self = (struct entity *)mem_alloc(sizeof(struct entity), MEM_HEAP_EWRAM);
    (void)unused;
    if (self != NULL) {
        self->vtable = &gEntityVtable;
        Entity_Reset(self);
        self->id = id;
        self->x = INT_TO_Q8(x);
        self->y = INT_TO_Q8(y);
    }
    return self;
}

s32 Entity_GetClassId(struct entity *self)
{
    (void)self;
    return 0;
}
