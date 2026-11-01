#include "game/bosses/boss_ctrl.h"
#include "engine/sys/memory.h"

void BossCtrl_HandleEvent(struct boss_ctrl *self, s32 from, s32 event, s32 arg)
{
    (void)from;
    self->msg = event;
    self->arg = arg;
}

void *BossCtrl_GetTarget(struct boss_ctrl *self)
{
    return self->target;
}

struct boss_ctrl *CreateBossCtrl(void)
{
    struct boss_ctrl *self = (struct boss_ctrl *)Alloc(sizeof(struct boss_ctrl));
    if (self) {
        InitCtrl((struct ctrl *)self);
        self->target = NULL;
        self->msg = 0;
        self->arg = 0;
    }
    return self;
}

void DestroyBossCtrl(struct boss_ctrl *self)
{
    if (self) {
        DestroyCtrl((struct ctrl *)self);
        Free(self);
    }
}
