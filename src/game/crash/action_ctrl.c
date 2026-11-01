#include "game/crash/action_ctrl.h"
#include "game/entities/sprite_obj.h"
#include "game/crash/player.h"
#include "globals.h"

/* ActionCtrl: Métodos pequeños y utilitarios de colas de movimiento */

void ActionCtrl_StateNop6(struct action_ctrl *self)
{
    (void)self;
}

void ActionCtrl_StateTurboRun(struct action_ctrl *self)
{
    if (self->turboRun == 0)
        ActionCtrl_StartRun(self);
    ActionCtrl_StateRun(self);
}

void ActionCtrl_StateNop2(struct action_ctrl *self)
{
    (void)self;
}

void ActionCtrl_StateUnusedIdle(struct action_ctrl *self)
{
    ActionCtrl_StateIdle(self);
}

void ActionCtrl_SetModeAnim(struct action_ctrl *self, s32 mode, s32 anim, s32 frame, s32 frames)
{
    ActionCtrl_SetMode(self, mode);
    ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, anim);
    if (frame != CTRL_KEEP)
        self->frame = frame;
    if (frames != CTRL_KEEP)
        self->frames = frames;
}

s32 ActionCtrl_SetTargetAnim(struct moving_sprite *part, s32 anim)
{
    struct player *player = gPlayer;

    if (player->slippery) {
        switch (anim) {
        case 0x12:
            if (player->speedX == 0)
                break;
            anim = 0x25;
            goto skid;
        case 0xD:
        case 0x18:
            anim = 0x26;
        skid:
            Audio_StopSfx(SFX_SKID);
            Audio_PlaySfx(SFX_SKID, 0x100);
            break;
        default:
            Audio_StopSfx(SFX_SKID);
            break;
        }
    }
    return Ctrl_SetTargetAnim(part, anim);
}

void ActionCtrl_Restart(struct action_ctrl *self)
{
    ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, 0);
    self->motionXKeepSpeed = 0;
    self->motionXPending = 1;
    self->motionX = 0;
    self->motionYKeepSpeed = 0;
    self->motionYPending = 1;
    self->motionY = 0;
}

void ActionCtrl_Destroy(struct action_ctrl *self)
{
    (void)self;
}

void ActionCtrl_Init(struct action_ctrl *self)
{
    ActionCtrl_Reset(self);
}

void ActionCtrl_ClearUnk14(struct action_ctrl *self)
{
    self->unk_14 = 0;
}

void ActionCtrl_SetMotionYKeepSpeed(struct action_ctrl *self)
{
    self->motionYKeepSpeed = 1;
}

void ActionCtrl_SetMotionXKeepSpeed(struct action_ctrl *self)
{
    self->motionXKeepSpeed = 1;
}

void ActionCtrl_SetMotionYPending(struct action_ctrl *self)
{
    self->motionYPending = 1;
}

void ActionCtrl_SetMotionXPending(struct action_ctrl *self)
{
    self->motionXPending = 1;
}

void ActionCtrl_ClearMotionYPending(struct action_ctrl *self)
{
    self->motionYPending = 0;
}

void ActionCtrl_ClearMotionXPending(struct action_ctrl *self)
{
    self->motionXPending = 0;
}

u8 ActionCtrl_IsMotionYPending(struct action_ctrl *self)
{
    return self->motionYPending;
}

u8 ActionCtrl_IsMotionXPending(struct action_ctrl *self)
{
    return self->motionXPending;
}

void ActionCtrl_QueueMotionYKeepSpeed(struct action_ctrl *self, s32 entry)
{
    self->motionYKeepSpeed = 1;
    self->motionYPending = 1;
    self->motionY = entry;
}

void ActionCtrl_QueueMotionXKeepSpeed(struct action_ctrl *self, s32 entry)
{
    self->motionXKeepSpeed = 1;
    self->motionXPending = 1;
    self->motionX = entry;
}

void ActionCtrl_QueueMotionY(struct action_ctrl *self, s32 entry)
{
    self->motionYKeepSpeed = 0;
    self->motionYPending = 1;
    self->motionY = entry;
}

void ActionCtrl_QueueMotionX(struct action_ctrl *self, s32 entry)
{
    self->motionXKeepSpeed = 0;
    self->motionXPending = 1;
    self->motionX = entry;
}

u8 ActionCtrl_GetPrevState(struct action_ctrl *self)
{
    return self->prevState;
}
