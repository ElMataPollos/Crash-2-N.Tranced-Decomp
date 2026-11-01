#include "core.h"
#include "engine/util/aabb.h"
#include "game/objects/platform.h"
#include "game/level/level_state.h"

/* Resolución Geométrica de Colisión Jugador-Plataforma (Platform_ResolveCollision) */

extern s32 FindLineCrossing(s32 x0, s32 y0, s32 x1, s32 y1, s32 edgeX);

static inline s32 Span(s32 x, s32 w, s32 o)
{
    return x + w - o;
}

void Platform_ResolveCollision(struct platform *self, void *unusedState)
{
    struct vec2 pos;
    s32 ox, oy, hdir, vdir, side, above;
    s32 px, py, tx, ty;
    const struct hitbox_quad *box;
    s32 result, flags, r;
    struct aabb a = Sprite_GetAnimHitbox(&self->base.base);
    struct aabb b = Sprite_GetAnimHitbox(&gPlayer->sprite.base);

    (void)unusedState;
    px = Q8_TO_INT(gPlayer->sprite.base.base.x);
    py = Q8_TO_INT(gPlayer->sprite.base.base.y);
    box = &gPlayer->sprite.base.bank->anims[gPlayer->sprite.base.tag].box[0];

    if (AabbOverlaps(&a, &b)) {
        result = 0;
        above = (b.y < a.y) ? 1 : 0;
        tx = MovingSprite_GetPrevX(&gPlayer->sprite);
        ty = MovingSprite_GetPrevY(&gPlayer->sprite);
        side = (px > tx) ? PART_DIR_RIGHT : PART_DIR_LEFT;

        if (Q8_TO_INT(gPlayer->sprite.base.base.x) < Q8_TO_INT(self->base.base.base.x)) {
            hdir = PART_DIR_RIGHT;
            ox = Span(b.x, b.w, a.x) + 1;
        } else {
            hdir = PART_DIR_LEFT;
            ox = Span(a.x, a.w, b.x) + 1;
        }

        if (Q8_TO_INT(gPlayer->sprite.base.base.y) > Q8_TO_INT(self->base.base.base.y)) {
            vdir = PART_DIR_UP;
            oy = Span(a.y, a.h, b.y);
        } else {
            vdir = PART_DIR_DOWN;
            oy = Span(b.y, b.h, a.y);
        }

        if (self->type != PLATFORM_TYPE_MOVING && self->type != PLATFORM_TYPE_FALLING &&
            self->type != PLATFORM_TYPE_FLIP) {
            if (ty == py && tx == px) {
                result = (oy <= 2) ? PART_DIR_DOWN : hdir;
            } else if (ty == py && MovingSprite_GetPrevY(&self->base) == Q8_TO_INT(self->base.base.base.y) && oy > 2) {
                result = hdir;
            } else if (tx == px && MovingSprite_GetPrevX(&self->base) == Q8_TO_INT(self->base.base.base.x)) {
                result = vdir;
            }
        }

        if (ty <= py && above) {
            if (result == 0) {
                ty += box->offY + box->h;
                if (ty <= a.y + a.h) {
                    if (side == PART_DIR_RIGHT) {
                        if (b.x + b.w >= a.x && ox > 2)
                            result = PART_DIR_DOWN;
                    } else {
                        if (b.x <= a.x + a.w && ox > 2)
                            result = PART_DIR_DOWN;
                    }
                    if (result == 0) {
                        py += box->offY + box->h;
                        if (hdir == PART_DIR_RIGHT) {
                            tx += box->offX + box->w;
                            px = b.x + b.w;
                            r = FindLineCrossing(tx, ty, px, py, a.x);
                        } else {
                            tx += box->offX;
                            px = b.x;
                            r = FindLineCrossing(tx, ty, px, py, a.x + a.w);
                        }
                        if ((r < 0 && above && oy <= 1) || (r > 0 && r <= a.y))
                            result = PART_DIR_DOWN;
                        else
                            result = hdir;
                    }
                } else {
                    result = hdir;
                }
            }
        } else {
            if (result == 0) {
                ty += box->offY;
                if (ty >= a.y) {
                    if (side == PART_DIR_RIGHT) {
                        if (b.x + b.w >= a.x && ox > 3)
                            result = PART_DIR_UP;
                    } else {
                        if (b.x <= a.x + a.w && ox > 3)
                            result = PART_DIR_UP;
                    }
                    if (result == 0) {
                        py += box->offY;
                        if (hdir == PART_DIR_RIGHT) {
                            tx += box->offX + box->w;
                            px = b.x + b.w;
                            r = FindLineCrossing(tx, ty, px, py, a.x);
                        } else {
                            tx += box->offX;
                            px = b.x;
                            r = FindLineCrossing(tx, ty, px, py, a.x + a.w);
                        }
                        if ((r < 0 && !above && ox > 3) || (r > 0 && r >= a.y + a.h))
                            result = PART_DIR_UP;
                        else
                            result = hdir;
                    }
                } else {
                    result = hdir;
                }
            }
        }

        pos.x = gPlayer->sprite.base.base.x;
        pos.y = gPlayer->sprite.base.base.y;
        if (ox < 0) ox = 0;
        if (oy < 0) oy = 0;
        flags = 0;

        switch (result) {
        case PART_DIR_UP:
            if (!(gPlayer->sprite.hitAxes & PART_DIR_DOWN)) {
                Player_HandleEvent(gPlayer, 0, EVENT_BUMP, PART_DIR_UP);
                pos.y += INT_TO_Q8(oy);
            }
            break;
        case PART_DIR_DOWN:
            pos.y = (pos.y - INT_TO_Q8(oy - 1)) & ~0xFF;
            break;
        case PART_DIR_RIGHT:
        case PART_DIR_LEFT:
            flags = hdir;
            if (flags == PART_DIR_LEFT)
                pos.x += INT_TO_Q8(ox);
            else if (flags == PART_DIR_RIGHT)
                pos.x -= INT_TO_Q8(ox);
            break;
        }

        if (result == PART_DIR_DOWN || oy <= 1) {
            if (!(gPlayer->sprite.dir & PART_DIR_UP) && above) {
                gPlayer->carried = &self->base.base.base;
                gPlayer->sprite.hitAxes = PART_DIR_DOWN;
                pos.y = gPlayer->sprite.base.base.y - INT_TO_Q8(oy - 1);
                flags = 0;
                pos.x = gPlayer->sprite.base.base.x;
            }
        }

        Entity_SetPos(&gPlayer->sprite.base.base, pos.x, pos.y);
        if (flags) {
            Player_HandleEvent(gPlayer, 0, EVENT_BUMP, flags);
            gPlayer->sprite.hitMask |= (u8)flags;
        }

        if (result == PART_DIR_DOWN) {
            s32 t = self->type;
            if (t == PLATFORM_TYPE_MOVING || t == PLATFORM_TYPE_FALLING || t == PLATFORM_TYPE_FLIP) {
                ((struct platform_mover *)self->base.mover)->active = 1;
            } else {
                s32 d = Q8_TO_INT(self->base.base.base.x) - Q8_TO_INT(gPlayer->sprite.base.base.x);
                if (d < 0) d = -d;
                if (d <= 7) {
                    switch (t) {
                    case PLATFORM_TYPE_WARP_EXIT:
                        Player_HandleEvent(gPlayer, 0, EVENT_WARP_EXIT, 0);
                        break;
                    case PLATFORM_TYPE_WARP_BONUS:
                        if (!LevelState_IsBonusRoundDone(gLevelState) && !gLevelState->timeTrial)
                            Player_HandleEvent(gPlayer, 0, EVENT_WARP_BONUS_ROUND, 0);
                        break;
                    case PLATFORM_TYPE_WARP_GEM_PATH:
                        if (!LevelState_IsGemPathDone(gLevelState) && !gLevelState->timeTrial)
                            Player_HandleEvent(gPlayer, 0, EVENT_WARP_GEM_PATH, 0);
                        break;
                    }
                }
            }
        }
    } else {
        a.y -= 4;
        a.h += 4;
        switch (self->type) {
        case PLATFORM_TYPE_STILL:
        case PLATFORM_TYPE_ROCK:
            if (AabbOverlaps(&a, &b)) {
                gPlayer->carried = &self->base.base.base;
                gPlayer->sprite.hitAxes = PART_DIR_DOWN;
            }
            break;
        case PLATFORM_TYPE_WARP_EXIT:
            if (AabbOverlaps(&a, &b)) {
                s32 d = Q8_TO_INT(self->base.base.base.x) - Q8_TO_INT(gPlayer->sprite.base.base.x);
                if (d < 0) d = -d;
                if (d <= 7)
                    Player_HandleEvent(gPlayer, 0, EVENT_WARP_EXIT, 0);
            }
            break;
        case PLATFORM_TYPE_WARP_BONUS:
            if (!LevelState_IsBonusRoundDone(gLevelState) && !gLevelState->timeTrial && AabbOverlaps(&a, &b)) {
                s32 d = Q8_TO_INT(self->base.base.base.x) - Q8_TO_INT(gPlayer->sprite.base.base.x);
                if (d < 0) d = -d;
                if (d <= 7)
                    Player_HandleEvent(gPlayer, 0, EVENT_WARP_BONUS_ROUND, 0);
            }
            break;
        case PLATFORM_TYPE_WARP_GEM_PATH:
            if (!LevelState_IsGemPathDone(gLevelState) && !gLevelState->timeTrial && AabbOverlaps(&a, &b)) {
                s32 d = Q8_TO_INT(self->base.base.base.x) - Q8_TO_INT(gPlayer->sprite.base.base.x);
                if (d < 0) d = -d;
                if (d <= 7)
                    Player_HandleEvent(gPlayer, 0, EVENT_WARP_GEM_PATH, 0);
            }
            break;
        case PLATFORM_TYPE_MOVING:
        case PLATFORM_TYPE_FALLING:
        case PLATFORM_TYPE_FLIP:
            if (!AabbOverlaps(&a, &b))
                ((struct platform_mover *)self->base.mover)->active = 0;
            break;
        }
    }
}
