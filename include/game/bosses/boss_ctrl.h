#ifndef GUARD_BOSS_CTRL_H
#define GUARD_BOSS_CTRL_H

#include "core.h"
#include "game/entities/ctrl.h"
#include "game/entities/sprite_obj.h"
#include "game/enemies/enemy_ctrl.h"
#include "constants/entities.h"

/* BossCtrl base */
struct boss_ctrl {
    struct ctrl base; /* 0x00 */
    union {
        void *target; /* 0x10 */
        s32 counter;
    };
    s32 msg;          /* 0x14 */
    s32 arg;          /* 0x18 */
};                    /* Size: 0x1C */

/* BossCtrl methods */
struct boss_ctrl *CreateBossCtrl(void);
void DestroyBossCtrl(struct boss_ctrl *self);
void BossCtrl_HandleEvent(struct boss_ctrl *self, s32 from, s32 event, s32 arg);
void *BossCtrl_GetTarget(struct boss_ctrl *self);

#endif /* GUARD_BOSS_CTRL_H */
