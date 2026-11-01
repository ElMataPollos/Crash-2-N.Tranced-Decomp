#include "core.h"
#include "engine/sys/display.h"
#include "engine/gfx/fade.h"
#include "game/level/level_state.h"

/* Bucle de Ejecución de Sala (`PlayRoom`, `RunRoom`, `UpdateRoomFrame`, `SetupRoomBlend`)
 * Inicializa capas de fondo, entidades, cajas, cámara y efectos de mezcla alfa (agua/niebla),
 * y ejecuta el bucle principal por fotograma hasta que se solicita salir de la sala.
 */

extern u32 gRoomFrameCount;
extern struct level_state *gLevelState;
extern void *gLevelLayers;
extern struct palette_cache gPaletteCache;
extern struct oam_buffer gOamBuffer;

extern void LoadRoomAssets(u8 levelId, u8 roomIndex);
extern void SpawnRoomEntities(u8 levelId, u8 roomIndex);
extern void SpawnRoomCrates(u8 levelId, u8 roomIndex);
extern void FreeRoomEntities(void);
extern void Camera_Snap(void);
extern void FrameLimiter_WaitForVBlank(void);
extern void KeyInput_Update(void);
extern void PaletteCycles_Tick(void *cycles);
extern void *gPaletteCycles;

void SetupRoomBlend(u8 roomIndex)
{
    (void)roomIndex;
    gBldCnt = BLDCNT_EFF_ALPHA | BLDCNT_TGT1_BG0 | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3 | BLDCNT_TGT2_OBJ;
    gBldAlpha = BLDALPHA_BLEND(8, 8);
    Display_CommitBlendRegs();
}

void UpdateRoomFrame(void)
{
    gRoomFrameCount++;
    KeyInput_Update();
    UpdateGameFrame();
    PaletteCycles_Tick(gPaletteCycles);
    PaletteCache_Upload(&gPaletteCache);
    OamBuffer_HideUnused(&gOamBuffer);
}

void RunRoom(void)
{
    ClearRoomExit();
    BrightnessFade_Start(1, 0, 16, 0);

    while (!IsRoomExitRequested()) {
        UpdateRoomFrame();
        FrameLimiter_WaitForVBlank();
        OamBuffer_Commit(&gOamBuffer);
        Display_CommitDispcnt();
    }
}

void PlayRoom(void)
{
    u8 lvl = gLevelState->levelId;
    u8 room = gLevelState->roomIndex;

    ResetObjBuffers();
    LoadRoomAssets(lvl, room);
    SpawnRoomCrates(lvl, room);
    SpawnRoomEntities(lvl, room);
    SetupRoomBlend(room);
    PlayRoomMusic(lvl, room);
    Camera_Snap();
    RunRoom();
    FreeRoomEntities();
}
