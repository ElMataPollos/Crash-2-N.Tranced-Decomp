#include "core.h"
#include "engine/sys/memory.h"
#include "game/entities/entity.h"

/* Entidad de Sprite Móvil con Rampas de Velocidad y Controlador (MovingSprite)
 * Gestiona aceleración por ejes (rampX, rampY), contacto de cajas de ataque/cuerpo con el jugador,
 * resolución según nivel de máscara Aku Aku y actualización delegada a su controlador (Ctrl).
 */

#define MASK_LEVEL_NONE       0
#define MASK_LEVEL_ONE        1
#define MASK_LEVEL_TWO        2
#define MASK_LEVEL_INVINCIBLE 3
#define EVENT_HIT             2

struct level_state_stub {
    s32 maskLevel;
};

extern struct level_state_stub *gLevelState;
extern void *gPlayer;
extern u32 gRoomFrameCount;
extern s32 gLastSpriteVelY;
extern u8 gPlayer_IsInvulnerable(void *player);
extern s32 gPlayer_TouchesBox(void *player, struct aabb *box);
extern void gPlayer_HandleEvent(void *player, s32 from, s32 event, s32 arg);
extern void Sprite_Init(struct sprite_obj *self);

void MovingSprite_ResolvePlayerContact(struct moving_sprite *self)
{
    self->sprite.base.f.b.bit3 = 1;
    switch (gLevelState->maskLevel) {
    case MASK_LEVEL_NONE:
        gPlayer_HandleEvent(gPlayer, 0, self->sprite.base.kind, 0);
        break;
    case MASK_LEVEL_ONE:
    case MASK_LEVEL_TWO:
        gPlayer_HandleEvent(gPlayer, 0, self->sprite.base.kind, 0);
        self->sprite.base.vtable->HandleEvent(self, 1, EVENT_HIT, 0);
        break;
    case MASK_LEVEL_INVINCIBLE:
        self->sprite.base.vtable->HandleEvent(self, 1, EVENT_HIT, 0);
        break;
    }
}

void MovingSprite_TouchPlayer(struct moving_sprite *self)
{
    s32 contact = (self->sprite.base.f.flags >> ENTITY_BIT_CONTACT) & 1;
    struct aabb box;
    struct aabb box2;

    if (!contact ||
        (gPlayer_IsInvulnerable(gPlayer) && gLevelState->maskLevel != MASK_LEVEL_INVINCIBLE) ||
        ((self->sprite.base.f.bytes.flags2 >> ENTITY_BIT2_SOLID) & 1)) {
        s32 solid = (self->sprite.base.f.bytes.flags2 >> ENTITY_BIT2_SOLID) & 1;
        if (!solid)
            return;
        if (gLevelState->maskLevel != MASK_LEVEL_INVINCIBLE)
            return;
    }

    box = Sprite_GetAttackBox(&self->sprite);
    if (box.w != 0 && gPlayer_TouchesBox(gPlayer, &box)) {
        MovingSprite_ResolvePlayerContact(self);
        return;
    }

    box2 = Sprite_GetBodyBox(&self->sprite);
    if (box2.w != 0 && gPlayer_TouchesBox(gPlayer, &box2)) {
        MovingSprite_ResolvePlayerContact(self);
    }
}

s32 MovingSprite_ApplyVelocity(struct moving_sprite *self)
{
    if (self->speedX < self->rampX.target) {
        self->speedX += self->rampX.step;
        if (self->speedX > self->rampX.target)
            self->speedX = self->rampX.target;
    } else if (self->speedX > self->rampX.target) {
        self->speedX -= self->rampX.step;
        if (self->speedX < self->rampX.target)
            self->speedX = self->rampX.target;
    }

    if (self->speedY < self->rampY.target) {
        self->speedY += self->rampY.step;
        if (self->speedY > self->rampY.target)
            self->speedY = self->rampY.target;
    } else if (self->speedY > self->rampY.target) {
        self->speedY -= self->rampY.step;
        if (self->speedY < self->rampY.target)
            self->speedY = self->rampY.target;
    }

    self->sprite.dir = 0;
    if (self->speedX > 0)
        self->sprite.dir = PART_DIR_RIGHT;
    else if (self->speedX < 0)
        self->sprite.dir = PART_DIR_LEFT;

    if (self->speedY > 0)
        self->sprite.dir |= PART_DIR_DOWN;
    else if (self->speedY < 0)
        self->sprite.dir |= PART_DIR_UP;

    self->prevX = self->sprite.base.x;
    self->prevY = self->sprite.base.y;
    self->sprite.base.x += self->speedX;
    self->sprite.base.y += self->speedY;

    if (gLastSpriteVelY != 0 && self->speedY == 0)
        gLastSpriteVelY = self->speedY;
    gLastSpriteVelY = self->speedY;

    return self->speedX != 0 || self->speedY != 0;
}

void MovingSprite_SetPrevPos(struct moving_sprite *self, s32 px, s32 py)
{
    self->prevX = px;
    self->prevY = py;
}

struct vec2 MovingSprite_GetPrevPos(struct moving_sprite *self)
{
    struct vec2 out;
    out.x = self->prevX;
    out.y = self->prevY;
    return out;
}

s32 MovingSprite_GetPrevY(struct moving_sprite *self)
{
    return Q8_TO_INT(self->prevY);
}

s32 MovingSprite_GetPrevX(struct moving_sprite *self)
{
    return Q8_TO_INT(self->prevX);
}

s32 MovingSprite_GetClassId(struct moving_sprite *self)
{
    (void)self;
    return 5;
}

void MovingSprite_Reset(struct moving_sprite *self)
{
    self->sprite.base.f.b.vulnerable = 1;
    self->sprite.base.f.b.solid = 0;
    self->speedX = 0;
    self->speedY = 0;
    self->rampX.start = 0;
    self->rampX.step = 0;
    self->rampX.target = 0;
    self->rampY.start = 0;
    self->rampY.step = 0;
    self->rampY.target = 0;
    self->hitAxes = PART_DIR_DOWN;
    self->sprite.dir = 0;
    self->probeTries = 0;
    self->mover = NULL;
    self->unk_40 = 0;
}

struct moving_sprite *MovingSprite_Create(u16 id, u16 x, u16 y, u16 unused)
{
    struct moving_sprite *self = (struct moving_sprite *)mem_alloc(sizeof(struct moving_sprite), MEM_HEAP_EWRAM);
    (void)unused;
    if (self != NULL) {
        Sprite_Init(&self->sprite);
        MovingSprite_Reset(self);
        self->sprite.base.id = id;
        self->sprite.base.x = INT_TO_Q8(x);
        self->sprite.base.y = INT_TO_Q8(y);
    }
    return self;
}

void MovingSprite_Destroy(struct moving_sprite *self)
{
    if (self->mover != NULL) {
        self->mover->vtable->Destroy(self->mover, 1);
    }
}

void MovingSprite_Update(struct moving_sprite *self)
{
    Sprite_Update(&self->sprite);
    if (self->mover != NULL) {
        self->mover->vtable->Update(self->mover, self);
    }
}
