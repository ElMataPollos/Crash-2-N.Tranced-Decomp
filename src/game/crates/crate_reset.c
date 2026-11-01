#include "core.h"
#include "game/crates/crate.h"

/* Cruce de Línea Bresenham para Colisión Diagonal y Reinicio de Caja (`crate_reset.c`)
 * Calcula la coordenada exacta donde la trayectoria diagonal del jugador cruza el borde de una caja
 * y reinicia todos los campos internos de una instancia `Crate`.
 */

s32 FindLineCrossing(s32 pos, s32 count, s32 a, s32 b, s32 limit)
{
    s32 dx, dy, tmp;

    if (count > b) {
        tmp = count;
        count = b;
        b = tmp;
        tmp = pos;
        pos = a;
        a = tmp;
    }
    dx = a - pos;
    dy = b - count;
    if (dx == 0)
        return -1;
    if ((dx > 0 && (limit < pos || limit > a)) || (dx < 0 && (limit > pos || limit < a)))
        return -1;

    return count + ((limit - pos) * dy) / dx;
}

void Crate_Reset(struct crate *self)
{
    self->sprite.base.f.b.collides = 1;
    self->sprite.base.f.b.vulnerable = 1;
    self->state = CRATE_STATE_ACTIVE;
    self->isFalling = 0;
    self->fallOffset = 0;
    self->fallSpeed = 0;
    self->fallAccel = 0;
    self->fallTarget = 0;
    self->tntTimer = 0;
    self->slotSubState = 0;
    self->slotCycleCount = 0;
    self->slotChoiceIdx = 0;
    self->slotTimer = 0;
    self->slotKind = 0;
    self->above = NULL;
    self->below = NULL;
}
