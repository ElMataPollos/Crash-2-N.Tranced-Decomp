#include "core.h"
#include "game/enemies/enemy_ctrl.h"

/*
 * Enemy animation mappings (anims table at offset 0x84 in struct enemy_ctrl).
 * Maps mode (0-7) to sprite animation indices, with 8 (ENEMY_ANIM_NONE) for modes with no anim.
 */

const s32 gEnemyDefaultAnimMap[8] = { 0, 1, 8, 8, 8, 8, 8, 8 };
const s32 gPenguinAnimMap[8] = { 0, 3, 8, 2, 1, 4, 8, 8 };
const s32 gPufferfishAnimMap[8] = { 2, 8, 8, 0, 1, 3, 8, 8 };
const s32 gBlowgunTribesmanAnimMap[8] = { 3, 8, 0, 4, 1, 2, 8, 5 };
const s32 gVenusFlytrapAnimMap[8] = { 0, 8, 1, 8, 8, 8, 8, 8 };
const s32 gVultureAnimMap[8] = { 0, 8, 1, 8, 8, 8, 8, 8 };
const s32 gSharkAnimMap[8] = { 1, 0, 8, 8, 8, 8, 8, 8 };
const s32 gSquidAnimMap[8] = { 2, 1, 8, 8, 8, 8, 0, 8 };
const s32 gElectricEelAnimMap[8] = { 2, 0, 8, 8, 1, 8, 0, 8 };
const s32 gFlamethrowerLabAssistantAnimMap[8] = { 1, 8, 8, 2, 3, 0, 8, 8 };
const s32 gStationarySpaceEnemyAnimMap[8] = { 1, 8, 8, 0, 0, 1, 8, 8 };
const s32 gPatrollingSpaceEnemyAnimMap[8] = { 5, 2, 8, 1, 3, 4, 0, 8 };
const s32 gPatrollingSewerEnemyAnimMap[8] = { 1, 0, 8, 8, 8, 8, 8, 8 };
const s32 gCrusherAnimMap[8] = { 0, 8, 8, 1, 1, 0, 8, 8 };
const s32 gSaucerLabAssistantAnimMap[8] = { 2, 2, 8, 3, 3, 1, 3, 8 };
