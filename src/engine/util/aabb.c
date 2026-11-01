#include "core.h"
#include "engine/util/aabb.h"
#include "engine/util/util.h"

/* Axis-aligned box overlap test, X-axis edges inclusive (touching
 * counts as overlap) - the `PlayerTouchesBox`-family collision checks in
 * the sprite-object files use the stricter `AabbOverlaps` below instead. */
u8 AabbOverlapsInclusiveX(struct aabb *a, struct aabb *b)
{
    u8 result = 0;

    if (a->w > 0 && b->w > 0) {
        /* `aMaxX` is needed (inlined, the instructions are reordered), and
         * `bMaxX` stays beside it */
        s32 aMaxX = a->x + a->w;
        s32 bMaxX = b->x + b->w;

        if (a->x <= bMaxX && b->x <= aMaxX) {
            /* `aMaxY`, `bMaxY` are needed: inlined, the instructions are reordered */
            s32 aMaxY = a->y + a->h;
            s32 bMaxY = b->y + b->h;
            u8 temp = 0;

            if (a->y < bMaxY && b->y < aMaxY) {
                temp = 1;
            }
            result = temp;
        }
    }
    return result;
}

/* Same axis-aligned box overlap test as `AabbOverlapsInclusiveX`, but with the
 * X-axis edges exclusive too (touching does not count) - this is the
 * variant already referenced by name from `player_update.c`'s
 * `PlayerTouchesBox` and the pool/grid collision functions in
 * `part_list.cpp`. */
u8 AabbOverlaps(struct aabb *a, struct aabb *b)
{
    u8 result = 0;

    if (a->w > 0 && b->w > 0) {
        /* `aMaxX` is needed (inlined, the instructions are reordered), and
         * `bMaxX` stays beside it */
        s32 aMaxX = a->x + a->w;
        s32 bMaxX = b->x + b->w;

        if (a->x < bMaxX && b->x < aMaxX) {
            /* `aMaxY`, `bMaxY` are needed: inlined, the instructions are reordered */
            s32 aMaxY = a->y + a->h;
            s32 bMaxY = b->y + b->h;
            u8 temp = 0;

            if (a->y < bMaxY && b->y < aMaxY) {
                temp = 1;
            }
            result = temp;
        }
    }
    return result;
}

/* Set-size primitive - already referenced by name from several other
 * files (sprite.cpp/power_dialog_draw.c's DrawPowerDialog) as the
 * shared `SetAabbPos`(set-position)/`SetAabbSize`(set-size) pair. */
void SetAabbSize(struct aabb *dest, s32 w, s32 h)
{
    dest->w = w;
    dest->h = h;
}

/* Set-position primitive, see SetAabbSize above. */
void SetAabbPos(struct aabb *dest, s32 x, s32 y)
{
    dest->x = x;
    dest->y = y;
}
