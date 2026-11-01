#include "game/enemies/enemy_ctrl.h"
#include "engine/sys/memory.h"

void KnockedEnemyCtrl_Update(struct knocked_enemy_ctrl *self, struct moving_sprite *part)
{
    (void)self;
    if (!Sprite_IsOnScreen((struct sprite *)part))
        Entity_MarkGone((struct entity *)part);
}

void KnockedEnemyCtrl_Reset(struct knocked_enemy_ctrl *self)
{
    (void)self;
}

struct knocked_enemy_ctrl *CreateKnockedEnemyCtrl(void)
{
    struct knocked_enemy_ctrl *self = (struct knocked_enemy_ctrl *)Alloc(sizeof(struct knocked_enemy_ctrl));
    if (self) {
        InitCtrl((struct ctrl *)self);
        KnockedEnemyCtrl_Reset(self);
    }
    return self;
}

void DestroyKnockedEnemyCtrl(struct knocked_enemy_ctrl *self)
{
    if (self) {
        DestroyCtrl((struct ctrl *)self);
        Free(self);
    }
}
