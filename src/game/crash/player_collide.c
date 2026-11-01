#include "core.h"
#include "game/crash/player.h"

/* Chequeo Virtual de Contacto del Jugador (Player_CheckPlayerContact) */

s32 Player_CheckPlayerContact(struct player *self)
{
    self->cleared = 0;
    Player_TouchPlayer(self);
    self->cleared = 1;
    Entity_ClearTouched(&self->base.base.base.base);
    return 0;
}
