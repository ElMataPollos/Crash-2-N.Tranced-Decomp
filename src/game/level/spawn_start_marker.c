#include "core.h"
#include "constants/mask_level.h"
#include "constants/entity_params.h"
#include "game/entities/entity.h"
#include "game/crash/player.h"
#include "game/level/level_state.h"
#include "game/level/terrain.h"

/*
 * Marcador de Inicio del Nivel (Tipo de entidad 0x00 - SpawnStartMarker).
 *
 * 1. Si el estado del nivel indica aparecer al inicio (GetSpawnAtStart),
 *    orienta a Crash horizontalmente según el flag del parámetro y lo posiciona en (x, y).
 * 2. Si no es contrarreloj, evalúa si debe conceder la máscara Aku Aku de asistencia:
 *    tras acumular las muertes de asistencia (maskAssistDeaths) o al quedarse sin vidas
 *    fuera de la ronda bonus sin máscara.
 */

#ifndef SFX_AKU_AKU_GAIN
#define SFX_AKU_AKU_GAIN 0x24
#endif

#ifndef EVENT_MASK_GAIN
#define EVENT_MASK_GAIN 0x01
#endif

extern struct player *gPlayer;
extern struct level_state *gLevelState;
extern const struct level_entity_list *gEntityList;

void PlaySfx(u32 sfxId);

static inline const struct entity_params *GetEntityParams(u16 index)
{
    if (gEntityList == NULL || gEntityList->paramOffsets == NULL)
        return NULL;
    return (const struct entity_params *)(gEntityList->params + gEntityList->paramOffsets[index]);
}

void SpawnStartMarker(u32 id, u16 x, u16 y, u16 param)
{
    (void)id;

    if (gLevelState->spawnIndex == 0 && !gLevelState->checkpointSaved) {
        const struct entity_params *params = GetEntityParams(param);
        if (params != NULL) {
            u8 flip = (params->flags & ENTITY_PARAMS_FLAG_FLIP_X) ? 1 : 0;
            gPlayer->base.sprite.mirrorBits.flipX = flip ? -1 : 0;
        }
        gPlayer->base.sprite.base.x = INT_TO_Q8(x);
        gPlayer->base.sprite.base.y = INT_TO_Q8(y);
    }

    if (gLevelState->timeTrialState != TIME_TRIAL_NONE)
        return;

    if (gLevelState->lives <= 0 && !IsInBonusRoom() && gLevelState->maskHits == MASK_LEVEL_NONE) {
        Player_HandleEvent(gPlayer, 0, EVENT_MASK_GAIN, 0);
        PlaySfx(SFX_AKU_AKU_GAIN);
    }
}
