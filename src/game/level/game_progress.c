#include "core.h"
#include "constants/levels.h"
#include "constants/level_flags.h"
#include "constants/progress_flags.h"
#include "game/level/game_progress.h"
#include "game/level/level_state.h"

/*
 * Métodos de estadísticas y progreso del bloque de guardado (`GameProgress`).
 * Calcula recuentos de vidas, reliquias (platino, oro, zafiro), gemas,
 * cristales y porcentaje global de completado.
 */

extern const s32 gRelicTargetTimes[25][3];

s32 GetProgressLives(const struct game_progress *self)
{
    return self->lives;
}

s32 CountPlatinumRelics(const struct game_progress *self)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < LEVEL_NUMBERED_COUNT; i++) {
        u32 val = self->levels[i].h.time;
        if (val != 0 && val <= (u32)gRelicTargetTimes[i][2]) {
            count++;
        }
    }
    return count;
}

s32 CountGoldRelics(const struct game_progress *self)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < LEVEL_NUMBERED_COUNT; i++) {
        u32 val = self->levels[i].h.time;
        if (val != 0 && val <= (u32)gRelicTargetTimes[i][1] && val > (u32)gRelicTargetTimes[i][2]) {
            count++;
        }
    }
    return count;
}

s32 CountSapphireRelics(const struct game_progress *self)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < LEVEL_NUMBERED_COUNT; i++) {
        u32 val = self->levels[i].h.time;
        if (val != 0 && val <= (u32)gRelicTargetTimes[i][0] && val > (u32)gRelicTargetTimes[i][1]) {
            count++;
        }
    }
    return count;
}

s32 CountRelics(const struct game_progress *self)
{
    s32 total = CountSapphireRelics(self);
    s32 b = CountGoldRelics(self);
    s32 c = CountPlatinumRelics(self);

    total += b;
    total += c;
    return total;
}

s32 CountGems(const struct game_progress *self)
{
    s32 total = 0;
    s32 i;
    s32 result;
    u8 bits;

    for (i = 0; i < LEVEL_NUMBERED_COUNT; i++)
        total += self->levels[i].b.flag1 + self->levels[i].b.flag2;

    total += self->levels[LEVEL_FINALE].b.flag1 + self->levels[LEVEL_FINALE].b.flag2;

    bits = self->flags;
    result = total + ((bits >> PROGRESS_BIT_RED_GEM) & 1);
    result += ((bits >> PROGRESS_BIT_GREEN_GEM) & 1);
    result += ((bits >> PROGRESS_BIT_BLUE_GEM) & 1);
    result += ((bits >> PROGRESS_BIT_YELLOW_GEM) & 1);
    return result;
}

s32 CountClearGems(const struct game_progress *self)
{
    s32 total = 0;
    s32 i;

    for (i = 0; i < LEVEL_NUMBERED_COUNT; i++)
        total += self->levels[i].b.flag1 + self->levels[i].b.flag2;

    total += self->levels[LEVEL_FINALE].b.flag1 + self->levels[LEVEL_FINALE].b.flag2;
    return total;
}

s32 CountCrystals(const struct game_progress *self)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < LEVEL_NUMBERED_COUNT; i++)
        count += self->levels[i].b.cleared;

    return count;
}

s32 GetCompletionPercent(const struct game_progress *self)
{
    s32 total = CountCrystals(self);
    s32 gems = CountGems(self);
    s32 sapphires = CountSapphireRelics(self);
    s32 golds = CountGoldRelics(self);
    s32 platinums = CountPlatinumRelics(self);
    u8 bits;

    total += gems;
    total += sapphires / 2;
    total += golds;
    total += platinums;

    bits = self->flags;
    total += (bits >> PROGRESS_BIT_DOUBLE_JUMP) & 1;
    total += (bits >> PROGRESS_BIT_SUPER_BODY_SLAM) & 1;
    total += (bits >> PROGRESS_BIT_TORNADO_SPIN) & 1;
    total += (bits >> PROGRESS_BIT_TURBO_RUN) & 1;

    return (total * 100) / COMPLETION_TOTAL;
}
