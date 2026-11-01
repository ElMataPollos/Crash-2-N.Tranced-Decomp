#include "game/enemies/enemy_ctrl.h"
#include "game/crash/player.h"
#include "engine/sys/memory.h"
#include "globals.h"

void PeriodicSpawner_Update(struct periodic_spawner *self)
{
    s32 selfX = Q8_TO_INT(self->base.x);
    s32 cameraX = Q8_TO_INT(gPlayer->x);

    if ((u32)(selfX - cameraX - 0xa1) <= 0xee &&
        (gRoomFrameCount + self->period - self->phase) % self->period == 0) {
        if (self->callback)
            self->callback(0xFFFF, selfX, Q8_TO_INT(self->base.y), 0);
    }
}

void PeriodicSpawner_SetPeriod(struct periodic_spawner *self, s32 period, s32 phase)
{
    self->period = period;
    self->phase = phase;
}

void PeriodicSpawner_SetCallback(struct periodic_spawner *self, void (*callback)(u32 id, u16 x, u16 y, u16 param))
{
    self->callback = callback;
}

struct periodic_spawner *CreatePeriodicSpawner(void)
{
    struct periodic_spawner *self = (struct periodic_spawner *)Alloc(sizeof(struct periodic_spawner));
    if (self) {
        InitEntity((struct entity *)self);
        self->callback = NULL;
        self->period = 0;
        self->phase = 0;
    }
    return self;
}

void DestroyPeriodicSpawner(struct periodic_spawner *self)
{
    if (self) {
        DestroyEntity((struct entity *)self);
        Free(self);
    }
}

/*
 * The seal spawner entity constructor (ENTITY_SEAL_SPAWNER).
 * Periodically calls SpawnSeal at its location.
 */
void SpawnSealSpawner(u32 id, u16 x, u16 y, u16 param)
{
    (void)id;
    (void)param;
    struct periodic_spawner *spawner = CreatePeriodicSpawner();
    if (spawner) {
        spawner->base.x = INT_TO_Q8(x);
        spawner->base.y = INT_TO_Q8(y);
        PeriodicSpawner_SetCallback(spawner, SpawnSeal);
        PeriodicSpawner_SetPeriod(spawner, 60, 0);
    }
}
