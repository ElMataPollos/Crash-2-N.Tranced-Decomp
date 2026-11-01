#include "core.h"
#include "game/objects/platform.h"
#include "game/level/level_state.h"

/* Chequeo de Contacto Jugador-Plataforma (Platform_CheckPlayerContact) */

s32 Platform_CheckPlayerContact(struct platform *self)
{
    if (self->type != PLATFORM_TYPE_FLIP || self->base.base.frame <= 0x12) {
        struct player_stub *p = gPlayer;
        void *state = (void *)p->sprite.mover->state;
        s32 collides = p->sprite.base.base.flags >> ENTITY_BIT_COLLIDES;

        if (collides) {
            s32 d = self->base.base.base.x - p->sprite.base.base.x;
            if (d < 0)
                d = -d;
            if (d <= INT_TO_Q8(128) - 1) {
                d = self->base.base.base.y - p->sprite.base.base.y;
                if (d < 0)
                    d = -d;
                if (d <= INT_TO_Q8(128) - 1)
                    Platform_ResolveCollision(self, state);
            }
        }
        Entity_ClearTouched(&self->base.base.base);
    }
    return 0;
}
