#include "core.h"
#include "game/crates/crate.h"

/* Accesores de Campos de Crate, Premios Especiales (Aku Aku / Vida) y Colisión Jugador
 * Incluye la apertura de cajas de máscara Aku Aku (normal o dorada) y vidas extra,
 * consulta de destructibilidad por tipo y encolado de colisión sólida con Crash.
 */

extern void *gPlayer;
extern void *gLevelState;
extern struct collision_queue gCollisionQueue;
extern const u8 gCrateBreakableByKind[];

extern u8 LevelState_GetTimeTrialState(void *state);
extern void *LevelState_GetHud(void *state);
extern void Hud_FlyInSlide(void *hud, s32 index);
extern s32 Player_GiveMask(void *player);
extern void SpawnFloatingSprite(s32 x, s32 y, s32 vx, s32 vy, u8 type);
extern void SpawnPickupItem(s32 x, s32 y, u8 type);
extern void PlaySfx(u32 sfxId);
extern void CollisionQueue_Add(struct collision_queue *self, void *entity, struct aabb *box, u8 flags);

s32 Crate_OpenAkuAku(struct crate *self)
{
    u8 maskType;

    if (LevelState_GetTimeTrialState(gLevelState))
        return 0;

    switch (Player_GiveMask(gPlayer)) {
    case 1:
        maskType = 9;
        break;
    case 2:
        maskType = 19;
        break;
    default:
        return 0;
    }

    SpawnFloatingSprite(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), 0, -0x200, maskType);
    PlaySfx(0x2E);
    return 1;
}

void Crate_OpenLife(struct crate *self)
{
    if (!LevelState_GetTimeTrialState(gLevelState)) {
        SpawnPickupItem(Q8_TO_INT(self->sprite.base.x), Q8_TO_INT(self->sprite.base.y), 7);
        Hud_FlyInSlide(LevelState_GetHud(gLevelState), 1);
    }
}

s32 Crate_IsKindBreakable(u8 kind)
{
    return gCrateBreakableByKind[kind];
}

s32 Crate_GetTop(struct crate *self)
{
    return Q8_TO_INT(self->sprite.base.y) - CRATE_HEIGHT_PX;
}

s32 Crate_GetBottom(struct crate *self)
{
    return Q8_TO_INT(self->sprite.base.y);
}

void Crate_CollideWithPlayer(struct crate *self)
{
    if (self->state != CRATE_STATE_BROKEN && self->kind != CRATE_KIND_OUTLINE) {
        struct aabb box = Sprite_GetAnimBounds(&self->sprite);
        box.y = Crate_GetTop(self);
        box.h = CRATE_HEIGHT_PX;
        CollisionQueue_Add(&gCollisionQueue, self, &box, 0);
    }
}

u8 Crate_GetSlotKind(struct crate *self) { return self->slotKind; }
void Crate_SetSlotKind(struct crate *self, u8 val) { self->slotKind = val; }
u8 Crate_GetSlotTimer(struct crate *self) { return self->slotTimer; }
void Crate_DecSlotTimer(struct crate *self) { self->slotTimer--; }
void Crate_SetSlotTimer(struct crate *self, u8 val) { self->slotTimer = val; }
u8 Crate_GetSlotChoiceIdx(struct crate *self) { return self->slotChoiceIdx; }
void Crate_IncSlotChoiceIdx(struct crate *self) { self->slotChoiceIdx++; }
void Crate_ResetSlotChoiceIdx(struct crate *self) { self->slotChoiceIdx = 0; }
u8 Crate_GetSlotCycleCount(struct crate *self) { return self->slotCycleCount; }
void Crate_IncSlotCycleCount(struct crate *self) { self->slotCycleCount++; }
void Crate_ResetSlotCycleCount(struct crate *self) { self->slotCycleCount = 0; }
u8 Crate_GetSlotSubState(struct crate *self) { return self->slotSubState; }
void Crate_IncSlotSubState(struct crate *self) { self->slotSubState++; }
void Crate_SetSlotSubState(struct crate *self, u8 val) { self->slotSubState = val; }
u8 Crate_GetTntTimer(struct crate *self) { return self->tntTimer; }
void Crate_SetTntTimer(struct crate *self, u8 val) { self->tntTimer = val; }
s32 Crate_GetFallOffset(struct crate *self) { return self->fallOffset; }
void Crate_AddFallOffset(struct crate *self, s32 delta) { self->fallOffset += delta; }
void Crate_ResetFallOffset(struct crate *self) { self->fallOffset = 0; }

void Crate_StartFall(struct crate *self, s32 speed, s32 accel, s32 target)
{
    self->fallSpeed = speed;
    self->fallAccel = accel;
    self->fallTarget = target;
}

s32 Crate_GetFallSpeed(struct crate *self) { return self->fallSpeed; }
u8 Crate_IsFalling(struct crate *self) { return self->isFalling; }
void Crate_SetFalling(struct crate *self, u8 val) { self->isFalling = val; }
u8 Crate_GetPrizeCount(struct crate *self) { return self->prizeCount; }
void Crate_DecPrizeCount(struct crate *self) { self->prizeCount--; }
void Crate_SetPrizeCount(struct crate *self, u8 val) { self->prizeCount = val; }
s8 Crate_GetHitsLeft(struct crate *self) { return self->hitsLeft; }
void Crate_DecHitsLeft(struct crate *self) { self->hitsLeft--; }
void Crate_SetHitsLeft(struct crate *self, s8 val) { self->hitsLeft = val; }
u8 Crate_GetBreakDelay(struct crate *self) { return self->breakDelay; }
void Crate_DecBreakDelay(struct crate *self) { self->breakDelay--; }
void Crate_SetBreakDelay(struct crate *self, u8 val) { self->breakDelay = val; }
u8 Crate_GetKind(struct crate *self) { return self->kind; }
void Crate_SetKind(struct crate *self, u8 val) { self->kind = val; }
u8 Crate_GetState(struct crate *self) { return self->state; }
void Crate_SetState(struct crate *self, u8 val) { self->state = val; }
u16 Crate_GetEntityIndex(struct crate *self) { return self->entityIndex; }
void Crate_SetEntityIndex(struct crate *self, u16 val) { self->entityIndex = val; }
