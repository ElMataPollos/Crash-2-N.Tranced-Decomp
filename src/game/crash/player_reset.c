#include "core.h"
#include "game/crash/player.h"

/* Reinicio de Estado del Jugador para Nueva Vida y Nueva Sala (Player_Reset, Player_ResetForRoom) */

extern void ActionCtrl_Restart(struct ctrl *self);

void Player_Reset(struct player *self)
{
    self->base.base.base.base.flags |= (1 << ENTITY_BIT_COLLIDES) | (1 << ENTITY_BIT_VULNERABLE) | (1 << ENTITY_BIT_ATTACKS);
    self->base.base.base.base.flags &= ~(1 << ENTITY_BIT_VISIBLE);
    GroundSprite_EnableFloorProbe(&self->base);
    self->base.base.speedX = 0;
    self->base.base.speedY = 0;
    self->base.base.rampX.start = 0;
    self->base.base.rampX.step = 0;
    self->base.base.rampX.target = 0;
    self->base.base.rampY.start = 0;
    self->base.base.rampY.step = 0;
    self->base.base.rampY.target = 0;
    self->base.base.base.mirror &= ~0x10;
    self->base.base.hitAxes = PART_DIR_DOWN;
    self->base.base.dir = 0;
    self->base.base.mover = NULL;
    self->base.type = 0;
    self->base.lastHitbox = 0;
    self->bumped = 0;
    self->carried = NULL;
    self->busy = 0;
    self->ctrlMode = PLAYER_CTRL_MODE_ACTION;
    self->deadline = gRoomFrameCount;
    self->countdown = 0;
    self->listCount = 0;
    self->bounce = 0;
    self->base.base.kind = EVENT_HIT;
    self->child->palette = Sprite_GetAnimPaletteSlot(self->child);
    self->slippery = 0;
    self->hanging = 0;
    self->pushLeft = 0;
    self->pushRight = 0;
    self->dead = 0;
    self->base.base.base.base.flags &= ~(1 << ENTITY_BIT_GONE);
    self->cleared = 0;
}

void Player_ResetForRoom(struct player *self)
{
    s32 mode = self->ctrlMode;

    self->base.base.speedX = 0;
    self->base.base.speedY = 0;
    self->base.base.hitAxes = PART_DIR_DOWN;
    self->base.base.dir = 0;
    self->base.base.base.mirror &= ~0x20;
    self->base.base.base.tag = 0;
    self->base.base.base.base.flags &= ~(1 << 3);
    self->base.base.base.base.flags |= (1 << ENTITY_BIT_VULNERABLE);

    switch (mode) {
    case PLAYER_CTRL_MODE_ACTION:
        ActionCtrl_Restart(self->base.base.mover);
        break;
    case PLAYER_CTRL_MODE_SWIM:
        SwimCtrl_Restart((struct swim_ctrl *)self->base.base.mover);
        break;
    case PLAYER_CTRL_MODE_UNK2:
        break;
    case PLAYER_CTRL_MODE_INPUT:
        InputCtrl_Restart((struct input_ctrl *)self->base.base.mover);
        break;
    }
}
