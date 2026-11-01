#include "core.h"
#include "game/objects/platform.h"
#include "game/level/level_state.h"

/* Spawners de Objetos Ambientales, Plataformas y Generadores Periódicos (spawn_objects.c) */

extern void PeriodicSpawner_Create(u16 id, u16 x, u16 y, u16 index);

void Pickups_SpawnSeaweed(u16 id, u16 x, u16 y, u16 index)
{
    (void)id;
    (void)index;
    EntitySpawner_SpawnHazardPart(EntitySpawner_Get(), 40, 0, x, y, 0);
}

void Pickups_SpawnSeaweedNoAnimReset(u16 id, u16 x, u16 y, u16 index)
{
    (void)id;
    (void)index;
    EntitySpawner_SpawnHazardPartNoAnimReset(EntitySpawner_Get(), 40, 0, x, y, 0);
}

void Pickups_SpawnFlame(u16 id, u16 x, u16 y, u16 index)
{
    (void)id;
    (void)index;
    EntitySpawner_SpawnHazardPart(EntitySpawner_Get(), 41, 0, x, y, 0);
}

void Platform_SpawnRock(u16 id, u16 x, u16 y, u16 index)
{
    Platform_Create(id, x, y, index, PLATFORM_KIND_ROCK);
}

void Platform_SpawnFlip(u16 id, u16 x, u16 y, u16 index)
{
    Platform_Create(id, x, y, index, PLATFORM_KIND_FLIP);
}

void Platform_SpawnBonus(u16 id, u16 x, u16 y, u16 index)
{
    if (LevelState_IsBonusRoundDone(gLevelState) || gLevelState->timeTrial)
        Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_PATH_DONE);
    else
        Platform_Create(id, x, y, index, PLATFORM_KIND_BONUS);
}

void Platform_SpawnMedium(u16 id, u16 x, u16 y, u16 index)
{
    Platform_Create(id, x, y, index, PLATFORM_KIND_MEDIUM);
}

void Platform_SpawnSmall(u16 id, u16 x, u16 y, u16 index)
{
    Platform_Create(id, x, y, index, PLATFORM_KIND_SMALL);
}

void Platform_SpawnLarge(u16 id, u16 x, u16 y, u16 index)
{
    Platform_Create(id, x, y, index, PLATFORM_KIND_LARGE);
}

void LaunchPad_SpawnEntity(u16 id, u16 x, u16 y, u16 index)
{
    LaunchPad_Spawn(id, x, y, index);
}

void SpawnNoEntity(u16 id, u16 x, u16 y, u16 index)
{
    (void)id;
    (void)x;
    (void)y;
    (void)index;
}

void PeriodicSpawner_Spawn(u16 id, u16 x, u16 y, u16 index)
{
    PeriodicSpawner_Create(id, x, y, index);
}
