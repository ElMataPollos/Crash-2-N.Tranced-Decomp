#include "core.h"
#include "game/level/level_state.h"

/* Transiciones entre Salas, Rutas de Gema y Rondas de Bonus (`room_select.c`)
 * Configura la música de sala, el conteo de cajas de la ronda de Bonus y solicita la salida
 * de la sala actual para cargar la siguiente.
 */

struct room_music_header {
    u8 roomType;
    u8 musicId;
};

struct level_music_header {
    u8 roomCount;
    u8 pad[3];
    const struct room_music_header *rooms;
};

extern const struct level_music_header gLevelHeaders[];
extern struct level_state *gLevelState;

extern void PlayMusic(u32 musicId);

void PlayRoomMusic(u8 levelId, u8 roomIndex)
{
    u8 musicId = gLevelHeaders[levelId].rooms[roomIndex].musicId;
    PlayMusic(musicId);
}

void NextRoom(u8 roomIndex, u8 spawnIndex)
{
    gLevelState->roomIndex = roomIndex;
    gLevelState->spawnIndex = spawnIndex;
    RequestRoomExit();
}

void EnterGemPathRoom(u8 roomIndex, u8 spawnIndex)
{
    NextRoom(roomIndex, spawnIndex);
}

void EnterBonusRoom(u8 roomIndex, u8 spawnIndex)
{
    gLevelState->bonusCratesBroken = 0;
    gLevelState->bonusTotalCrates = (u16)CountRoomCrates(gLevelState->levelId, roomIndex);
    gLevelState->bonusDeath = 0;
    NextRoom(roomIndex, spawnIndex);
}

void SelectRoom(u8 levelId, u8 roomIndex, u8 spawnIndex)
{
    gLevelState->levelId = levelId;
    gLevelState->roomIndex = roomIndex;
    gLevelState->spawnIndex = spawnIndex;
    RequestRoomExit();
}
