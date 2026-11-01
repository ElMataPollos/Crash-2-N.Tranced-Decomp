#include "core.h"
#include "game/entities/entity.h"
#include "game/level/level_state.h"

/* Marcadores de Posición Inicial del Jugador por Tipo de Sala (`spawn_markers.c`)
 * Posiciona a Crash en salas terrestres, submarinas y de vehículo hover.
 */

extern struct moving_sprite *gPlayer;
extern void SpawnStartMarker(u32 id, u16 x, u16 y, u16 param);

void SpawnHoverPlayerPosition(void)
{
}

void SpawnHoverStartMarker(u32 id, u16 x, u16 y, u16 param)
{
    SpawnStartMarker(id, x, y, param);
}

void SpawnUnderwaterPlayerPosition(u32 id, u16 x, u16 y, u16 param)
{
    (void)id;
    (void)param;
    gPlayer->sprite.base.x = INT_TO_Q8(x);
    gPlayer->sprite.base.y = INT_TO_Q8(y);
}

void SpawnUnderwaterStartMarker(u32 id, u16 x, u16 y, u16 param)
{
    SpawnStartMarker(id, x, y, param);
}

void SpawnPlayerPosition(u32 id, u16 x, u16 y, u16 param)
{
    (void)id;
    (void)param;
    gPlayer->sprite.base.x = INT_TO_Q8(x);
    gPlayer->sprite.base.y = INT_TO_Q8(y);
}

void SpawnStartMarkerStub(void)
{
}
