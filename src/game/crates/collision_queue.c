#include "core.h"
#include "engine/util/math_util.h"
#include "game/entities/entity.h"

/* Cola de Resolución de Colisiones de Cajas del Jugador (CollisionQueue)
 * Acumula hasta 16 candidatos de colisión contra cajas durante el frame y selecciona el más cercano
 * (o resuelve de inmediato ataques de giro) al finalizar el paso de física.
 */

#define ATTACK_KIND_SPIN 1

struct collision_candidate {
    struct entity *neighbor;
    s32 kind;
    s32 code;
    s32 edge;
    s32 depth;
    struct vec2 pos;
    s32 hit;
    u8 p20;
    u8 p21;
    u8 pad[2];
};

struct collision_queue {
    s32 count;
    u8 posCommitted;
    u8 pad[3];
    struct collision_candidate candidates[16];
};

extern struct entity *gPlayerEntity;
extern void ApplyCrateCollision(struct entity *neighbor, s32 kind, s32 code, s32 edge,
                                s32 depth, struct vec2 pos, s32 hit, u8 p20, u8 p21, u8 forced);

void CollisionQueue_Resolve(struct collision_queue *self)
{
    if (self->count != 0) {
        s32 best = 0;
        s32 px = gPlayerEntity->x;
        s32 py = gPlayerEntity->y;
        s32 bestDx = self->candidates[0].neighbor->x - px;
        s32 bestDy = self->candidates[0].neighbor->y - py;
        s32 i;
        u8 forced = 0;

        if (bestDx < 0) bestDx = -bestDx;
        if (bestDy < 0) bestDy = -bestDy;

        for (i = 1; i < self->count; i++) {
            struct entity *n = self->candidates[i].neighbor;
            s32 dx = n->x - px;
            s32 dy = n->y - py;
            s32 d;

            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;
            d = dy - bestDy;
            if (d < 0) d = -d;

            if (d > 8 || self->candidates[i].kind == ATTACK_KIND_SPIN) {
                ApplyCrateCollision(n, self->candidates[i].kind, self->candidates[i].code,
                                    self->candidates[i].edge, self->candidates[i].depth,
                                    self->candidates[i].pos, self->candidates[i].hit,
                                    self->candidates[i].p20, self->candidates[i].p21, 0);
                forced = 1;
            } else if (dy < bestDy || (dy == bestDy && dx < bestDx)) {
                bestDx = dx;
                bestDy = dy;
                best = i;
            }
        }

        ApplyCrateCollision(self->candidates[best].neighbor, self->candidates[best].kind,
                            self->candidates[best].code, self->candidates[best].edge,
                            self->candidates[best].depth, self->candidates[best].pos,
                            self->candidates[best].hit, self->candidates[best].p20,
                            self->candidates[best].p21, forced);
        self->count = 0;
        self->posCommitted = 0;
    }
}

void CollisionQueue_Add(struct collision_queue *self, struct entity *neighbor, s32 kind, s32 code,
                        s32 edge, s32 depth, struct vec2 pos, s32 hit, u8 p20, u8 p21)
{
    s32 idx = self->count;
    self->candidates[idx].neighbor = neighbor;
    self->candidates[idx].kind = kind;
    self->candidates[idx].code = code;
    self->candidates[idx].p21 = p21;
    self->candidates[idx].hit = hit;
    self->candidates[idx].edge = edge;
    self->candidates[idx].p20 = p20;
    self->candidates[idx].pos = pos;
    self->candidates[idx].depth = depth;
    self->count++;
}

void CollisionQueue_Destroy(struct collision_queue *self)
{
    (void)self;
}

void CollisionQueue_Init(struct collision_queue *self)
{
    self->count = 0;
    self->posCommitted = 0;
}
