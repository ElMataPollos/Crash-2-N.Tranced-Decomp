#include "core.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/level/level_state.h"

/* Control de Salida de Sala y Reinicio de Buffers de Objetos tras Pausa (`room.c`)
 * Gestiona el flag `gRoomExitRequested` y limpia la caché de paletas, cursores OBJ VRAM y OAM.
 */

extern u8 gRoomExitRequested;
extern struct oam_buffer gOamBuffer;
extern struct obj_vram_cursor gObjVramCursor;
extern struct palette_cache gPaletteCache;

void ClearRoomExit(void)
{
    gRoomExitRequested = 0;
}

void RequestRoomExit(void)
{
    gRoomExitRequested = 1;
}

u8 IsRoomExitRequested(void)
{
    return gRoomExitRequested;
}

void ResetObjBuffers(void)
{
    OamBuffer_Reset(&gOamBuffer);
    ObjVramCursor_Reset(&gObjVramCursor);
    PaletteCache_FreeUnlockedSlots(&gPaletteCache);
}

void ResumeRoomAfterPause(void)
{
    ResetObjBuffers();
}
