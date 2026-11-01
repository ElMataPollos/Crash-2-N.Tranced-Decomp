#include "core.h"
#include "engine/sys/memory.h"
#include "game/objects/pickups.h"

/* Cronómetro de Contrarreloj (`Stopwatch`)
 * Permanece activo mientras Crash esté a menos de 384 píxeles (`0x180`) en ambos ejes.
 */

extern struct moving_sprite *gPlayer;

void Stopwatch_Update(struct stopwatch_obj *self)
{
    s32 dx = Q8_TO_INT(gPlayer->sprite.base.x) - Q8_TO_INT(self->sprite.base.x);
    if (dx < 0) dx = -dx;

    if (dx > 0x180) {
        self->sprite.base.f.b.gone = 1;
    } else {
        s32 dy = Q8_TO_INT(gPlayer->sprite.base.y) - Q8_TO_INT(self->sprite.base.y);
        if (dy < 0) dy = -dy;
        if (dy > 0x180)
            self->sprite.base.f.b.gone = 1;
        else
            Sprite_Update(&self->sprite);
    }
}

void Stopwatch_Reset(struct stopwatch_obj *self)
{
    (void)self;
}

void Stopwatch_Destroy(struct stopwatch_obj *self)
{
    Sprite_Destroy(&self->sprite);
}

void Stopwatch_Init(struct stopwatch_obj *self)
{
    Sprite_Init(&self->sprite);
    Stopwatch_Reset(self);
}

struct stopwatch_obj *Stopwatch_Create(u16 id, u16 x, u16 y, u16 unused)
{
    struct stopwatch_obj *self = (struct stopwatch_obj *)mem_alloc(sizeof(struct stopwatch_obj), MEM_HEAP_EWRAM);
    (void)id;
    (void)unused;

    Stopwatch_Init(self);
    self->sprite.base.x = INT_TO_Q8(x);
    self->sprite.base.y = INT_TO_Q8(y);
    return self;
}
