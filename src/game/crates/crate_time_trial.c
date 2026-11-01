#include "core.h"
#include "game/crates/crate.h"

/* Conversión de Tipos de Caja para el Modo Contrarreloj (Time Trial)
 * Transforma cajas de Checkpoint, Vidas, Aleatorias y Cajas con Rebote en cajas básicas
 * o cajas amarillas de congelación de tiempo (1, 2 o 3 segundos).
 */

extern void *gLevelState;
extern u8 LevelState_GetTimeTrialState(void *state);

u8 Crate_ConvertForTimeTrial(u8 kind)
{
    if (!LevelState_GetTimeTrialState(gLevelState)) {
        switch (kind) {
        case CRATE_KIND_TIME_FREEZE_1:
        case CRATE_KIND_TIME_FREEZE_2:
        case CRATE_KIND_TIME_FREEZE_3:
            return CRATE_KIND_BASIC;
        case CRATE_KIND_PROXIMITY:
            return CRATE_KIND_TIME_FREEZE_3;
        default:
            return kind;
        }
    }

    switch (kind) {
    case CRATE_KIND_BOUNCE:
        return CRATE_KIND_TIME_FREEZE_2;
    case CRATE_KIND_RANDOM_ITEM:
        return CRATE_KIND_BASIC;
    case CRATE_KIND_LIFE:
        return CRATE_KIND_TIME_FREEZE_3;
    case CRATE_KIND_CHECKPOINT:
        return CRATE_KIND_BASIC;
    case CRATE_KIND_IRON_CHECKPOINT:
        return CRATE_KIND_IRON;
    case CRATE_KIND_PROXIMITY:
        return CRATE_KIND_IRON;
    default:
        return kind;
    }
}
