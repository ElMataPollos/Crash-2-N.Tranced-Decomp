#include "game/crash/action_ctrl.h"
#include "game/entities/sprite_obj.h"
#include "engine/sys/system.h"
#include "globals.h"

/* Standing up from a crawl: once the animation is done, idle. */
void ActionCtrl_StateCrawlStandUp(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, 0);
        self->motionXKeepSpeed = 0;
        self->motionXPending = 1;
        self->motionX = 0;
        self->motionYKeepSpeed = 0;
        self->motionYPending = 1;
        self->motionY = 0;
    }
}

/* Landing from a body slam: once the animation is done, idle, or
 * crouching down (animation 3) with R held or the D-pad down. */
void ActionCtrl_StateBodySlamLand(struct action_ctrl *self)
{
    if (self->part->base.f.b.animDone != 0) {
        u16 held = gKeys.all & R_BUTTON;
        u8 crouch = (held != 0);

        switch (KeyInput_GetDpadDirection()) {
        case KEY_DIR_DOWN:
        case KEY_DIR_DOWN_LEFT:
        case KEY_DIR_DOWN_RIGHT:
            crouch = 1;
            break;
        }

        if (crouch == 0) {
            ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, crouch);
            self->motionXKeepSpeed = crouch;
            self->motionXPending = 1;
            self->motionX = crouch;
            self->motionYKeepSpeed = crouch;
            self->motionYPending = 1;
            self->motionY = crouch;
        } else {
            ActionCtrl_SetMode(self, ACTION_STATE_CROUCH_DOWN);
            ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 3);
            self->motionXKeepSpeed = 0;
            self->motionXPending = 1;
            self->motionX = 0;
        }
    }
}

/* Landing: crouching down (animation 3) with R held; otherwise, once the
 * animation is done, idle. Then the idle state's method. */
void ActionCtrl_StateLand(struct action_ctrl *self)
{
    u16 held;

    self->frame = 0;
    if ((held = gKeys.all & R_BUTTON) != 0) {
        ActionCtrl_SetMode(self, ACTION_STATE_CROUCH_DOWN);
        ActionCtrl_SetTargetAnim((struct moving_sprite *)self->part, 3);
        self->frames = 0;
        return;
    }
    if (self->part->base.f.b.animDone) {
        ActionCtrl_SetModeAnim(self, ACTION_STATE_IDLE, 0x12, 0, held);
        self->motionXKeepSpeed = held;
        self->motionXPending = 1;
        self->motionX = held;
        self->motionYKeepSpeed = held;
        self->motionYPending = 1;
        self->motionY = held;
    }
    ActionCtrl_StateIdle(self);
}
