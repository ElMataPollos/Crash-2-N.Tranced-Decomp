#include "core.h"
#include "game/objects/platform.h"
#include "game/level/level_state.h"

/* Spawners de Plataformas de Rutas de Gema de Color (Platform_SpawnGem*) */

void Platform_SpawnGemRed(u16 id, u16 x, u16 y, u16 index)
{
    if (gLevelState->progress.flags & PROGRESS_FLAG_RED_GEM) {
        if (LevelState_IsGemPathDone(gLevelState))
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_PATH_DONE);
        else
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_RED);
    }
}

void Platform_SpawnGemYellow(u16 id, u16 x, u16 y, u16 index)
{
    if (gLevelState->progress.flags & PROGRESS_FLAG_YELLOW_GEM) {
        if (LevelState_IsGemPathDone(gLevelState))
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_PATH_DONE);
        else
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_YELLOW);
    }
}

void Platform_SpawnGemGreen(u16 id, u16 x, u16 y, u16 index)
{
    if (gLevelState->progress.flags & PROGRESS_FLAG_GREEN_GEM) {
        if (LevelState_IsGemPathDone(gLevelState))
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_PATH_DONE);
        else
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_GREEN);
    }
}

void Platform_SpawnGemBlue(u16 id, u16 x, u16 y, u16 index)
{
    if (gLevelState->progress.flags & PROGRESS_FLAG_BLUE_GEM) {
        if (LevelState_IsGemPathDone(gLevelState))
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_PATH_DONE);
        else
            Platform_Create(id, x, y, index, PLATFORM_KIND_GEM_BLUE);
    }
}
