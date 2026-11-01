#include "core.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_bank_set.h"
#include "game/crash/player.h"

/* Inicializador y Accesores de Estado del Jugador (Player) */

extern struct sprite_bank_set *gSpriteBankSet;

void Player_Init(struct player *self, u8 isCoco)
{
    struct sprite *c;

    GroundSprite_Init(&self->base);
    CollisionQueue_Init(&self->collisionQueue);
    c = (struct sprite *)mem_alloc(sizeof(struct sprite));
    Sprite_Init(c);
    self->child = c;
    c->bank = SpriteBankSet_Bank(gSpriteBankSet, 37);
    Sprite_StartAnim(c, 0);
    c->base.flags |= (1 << ENTITY_BIT_ACTIVE);

    Player_Reset(self);
    if (!isCoco)
        self->base.base.base.bank = SpriteBankSet_Bank(gSpriteBankSet, 0);
    else
        self->base.base.base.bank = SpriteBankSet_Bank(gSpriteBankSet, 3);
    Sprite_StartAnim(&self->base.base.base, 0);
}

struct collision_queue *Player_GetCollisionQueue(struct player *self) { return &self->collisionQueue; }
void Player_ClearDead(struct player *self) { self->dead = 0; }
void Player_SetDead(struct player *self) { self->dead = 1; }
u8 Player_IsDead(struct player *self) { return self->dead; }

void Player_StartRampX(struct player *self, s32 start, s32 step, s32 target)
{
    self->base.base.speedX = start;
    self->base.base.rampX.start = start;
    self->base.base.rampX.step = step;
    self->base.base.rampX.target = target;
}

void Player_SetRampX(struct player *self, s32 start, s32 step, s32 target)
{
    self->base.base.rampX.start = start;
    self->base.base.rampX.step = step;
    self->base.base.rampX.target = target;
}

void Player_DecrementCountdown(struct player *self)
{
    if (self->countdown != 0)
        self->countdown--;
}

void Player_ClearCountdown(struct player *self) { self->countdown = 0; }
void Player_IncrementCountdown(struct player *self) { self->countdown++; }
u8 Player_GetCountdown(struct player *self) { return self->countdown; }

s32 Player_IsInvulnerable(struct player *self)
{
    return (self->deadline > gRoomFrameCount) ? 1 : 0;
}

void Player_ClearInvulnerability(struct player *self) { self->deadline = 0; }
void Player_SetInvulnerable(struct player *self, s32 duration) { self->deadline = gRoomFrameCount + duration; }
void Player_SetControlMode(struct player *self, s32 mode) { self->ctrlMode = mode; }
s32 Player_GetControlMode(struct player *self) { return self->ctrlMode; }
struct entity *Player_GetStandingOn(struct player *self) { return self->carried; }
void Player_SetStandingOn(struct player *self, struct entity *ent) { self->carried = ent; }
void Player_SetBusy(struct player *self, u8 value) { self->busy = value; }
u8 Player_IsBusy(struct player *self) { return self->busy; }
void Player_ClearListCount(struct player *self) { self->listCount = 0; }
void Player_IncrementListCount(struct player *self) { self->listCount++; }
s32 Player_GetListCount(struct player *self) { return self->listCount; }
void Player_ClearListCountAlt(struct player *self) { self->listCountAlt = 0; }
void Player_IncrementListCountAlt(struct player *self) { self->listCountAlt++; }
s32 Player_GetListCountAlt(struct player *self) { return self->listCountAlt; }
void Player_ClearBounce(struct player *self) { self->bounce = 0; }
void Player_IncrementBounce(struct player *self) { self->bounce++; }
u8 Player_GetBounce(struct player *self) { return self->bounce; }
void Player_SetBumped(struct player *self, u8 value) { self->bumped = value; }
u8 Player_IsBumped(struct player *self) { return self->bumped; }
u8 Player_GetPushRight(struct player *self) { return self->pushRight; }
void Player_SetPushRight(struct player *self, u8 value) { self->pushRight = value; }
u8 Player_GetPushLeft(struct player *self) { return self->pushLeft; }
void Player_SetPushLeft(struct player *self, u8 value) { self->pushLeft = value; }
u8 Player_IsHanging(struct player *self) { return self->hanging; }
void Player_SetHanging(struct player *self, u8 value) { self->hanging = value; }
u8 Player_IsSlippery(struct player *self) { return self->slippery; }
void Player_SetSlippery(struct player *self, u8 value) { self->slippery = value; }
s32 Player_GetListEntry(struct player *self, s32 index) { return self->list[index]; }
void Player_StoreListEntry(struct player *self, s32 index, s32 value) { self->list[index] = value; }
