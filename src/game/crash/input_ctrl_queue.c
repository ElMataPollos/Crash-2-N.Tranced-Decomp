#include "core.h"
#include "game/crash/player.h"

/* Accesores de Cola de Movimiento de InputCtrl (input_ctrl_queue.c) */

u8 InputCtrl_IsMotionXPending(struct input_ctrl *self)
{
    return self->motionXPending;
}

void InputCtrl_QueueMotionYKeepSpeed(struct input_ctrl *self, u8 entry)
{
    self->motionYKeepSpeed = 1;
    self->motionYPending = 1;
    self->motionY = entry;
}

void InputCtrl_QueueMotionXKeepSpeed(struct input_ctrl *self, u8 entry)
{
    self->motionXKeepSpeed = 1;
    self->motionXPending = 1;
    self->motionX = entry;
}

void InputCtrl_QueueMotionY(struct input_ctrl *self, u8 entry)
{
    self->motionYPending = 1;
    self->motionY = entry;
}

void InputCtrl_QueueMotionX(struct input_ctrl *self, u8 entry)
{
    self->motionXPending = 1;
    self->motionX = entry;
}
