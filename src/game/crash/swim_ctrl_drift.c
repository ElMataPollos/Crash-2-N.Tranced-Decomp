#include "core.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"

/* Rampa de Deriva Vertical Acuática (SwimCtrl_SetDriftY) */

void SwimCtrl_SetDriftY(s32 start, s32 step, s32 target)
{
    struct moving_sprite *ms = &gPlayer->sprite;
    s32 v = ms->speedY;
    s32 t = (v * v / 0x4000 + 4) * 3 / 2;
    s32 absV = (v < 0) ? -v : v;
    s32 absC = (target < 0) ? -target : target;

    ms->rampY.start = start;
    if (absV > absC)
        ms->rampY.step = t;
    else if (v * target < 0)
        ms->rampY.step = t + step;
    else
        ms->rampY.step = step;
    ms->rampY.target = target;
}
