#include "core.h"
#include "game/objects/platform.h"
#include "game/level/level_state.h"

/* Controlador de Movimiento de Plataformas (PlatformMover) */

extern const struct speed_ramp gPlatformMoverMotionRecords[];
extern const struct ctrl_anim_set gPlatformMoverMotionSet;

static inline const struct speed_ramp *MoverRamp(struct platform_mover *self)
{
    return &gPlatformMoverMotionRecords[self->base.animSet->entries[1][0]];
}

static inline void HoldFirstFrame(struct moving_sprite *part)
{
    s32 f = 0;
    s32 n = part->base.bank->anims[part->base.tag].frameCount;
    if (f >= n)
        f = n - 1;
    if (f < 0)
        f = 0;
    part->base.frame = (u16)f;
}

void PlatformMover_Update(struct platform_mover *self, struct moving_sprite *part)
{
    const struct speed_ramp *e;
    s32 d;
    u32 now;

    if (self->lastX == 0 && self->rangeX > 0) {
        self->lastX = Q8_TO_INT(part->base.base.x);
        e = MoverRamp(self);
        if (self->dirX) {
            part->speedX = e->start;
            part->rampX = *e;
        } else {
            part->speedX = -e->start;
            part->rampX.start = -e->start;
            part->rampX.step = e->step;
            part->rampX.target = -e->target;
        }
    }
    if (self->lastY == 0 && self->rangeY > 0) {
        self->lastY = Q8_TO_INT(part->base.base.y);
        e = MoverRamp(self);
        if (self->dirY) {
            part->speedY = e->start;
            part->rampY = *e;
        } else {
            part->speedY = -e->start;
            part->rampY.start = -e->start;
            part->rampY.step = e->step;
            part->rampY.target = -e->target;
        }
    }

    d = self->distX;
    if (d != -1) {
        s32 v = Q8_TO_INT(part->base.base.x) - self->lastX;
        if (v < 0) v = -v;
        self->distX = d + v;
    } else {
        s32 v = part->speedX;
        if (v < 0) v = -v;
        if (v >= gPlatformMoverMotionRecords[self->base.animSet->entries[1][0]].target)
            self->distX = 0;
    }

    d = self->distY;
    if (d != -1) {
        s32 v = Q8_TO_INT(part->base.base.y) - self->lastY;
        if (v < 0) v = -v;
        self->distY = d + v;
    } else {
        s32 v = part->speedY;
        if (v < 0) v = -v;
        if (v >= gPlatformMoverMotionRecords[self->base.animSet->entries[1][0]].target)
            self->distY = 0;
    }

    if (self->distX > self->rangeX && self->rangeX != 0) {
        self->dirX ^= 1;
        e = MoverRamp(self);
        if (self->dirX) {
            part->rampX = *e;
        } else {
            part->rampX.start = -e->start;
            part->rampX.step = e->step;
            part->rampX.target = -e->target;
        }
        self->distX = -1;
    }
    if (self->distY > self->rangeY && self->rangeY != 0) {
        self->dirY ^= 1;
        e = MoverRamp(self);
        if (self->dirY) {
            part->rampY = *e;
        } else {
            part->rampY.start = -e->start;
            part->rampY.step = e->step;
            part->rampY.target = -e->target;
        }
        self->distY = -1;
    }

    if (self->kind == PLATFORM_TYPE_FALLING && self->timer > 0 && gRoomFrameCount - self->timer == 60) {
        PlatformMover_StartTargetMotionYFromSet(self, part, 3);
        self->timer = (u32)-1;
    } else if (self->kind == PLATFORM_TYPE_FALLING && self->timer > 0 &&
               ((now = gRoomFrameCount) - self->timer) % 30 <= 4) {
        if ((now & 1) == 0)
            Entity_SetPos(&part->base.base, part->base.base.x, part->base.base.y - INT_TO_Q8(3));
        else
            Entity_SetPos(&part->base.base, part->base.base.x, part->base.base.y + INT_TO_Q8(3));
    } else if (self->kind == PLATFORM_TYPE_ROCK && part->base.frame <= 1 && !self->active) {
        HoldFirstFrame(part);
    } else if (self->kind == PLATFORM_TYPE_FLIP && part->base.frame <= 1 && gRoomFrameCount < self->time) {
        HoldFirstFrame(part);
    } else if (self->kind == PLATFORM_TYPE_ROCK && part->base.animDone) {
        Entity_MarkGone(&part->base.base);
    } else if (self->kind == PLATFORM_TYPE_FLIP && part->base.animDone) {
        self->time = gRoomFrameCount + 120;
        HoldFirstFrame(part);
    }

    PlatformMover_MovePlayer(self, part);
    self->lastX = Q8_TO_INT(part->base.base.x);
    self->lastY = Q8_TO_INT(part->base.base.y);
}

void PlatformMover_MovePlayer(struct platform_mover *self, struct moving_sprite *part)
{
    if (self->active && self->kind != PLATFORM_TYPE_FLIP) {
        struct player_stub *p = gPlayer;
        if (p->sprite.base.base.flags >> ENTITY_BIT_COLLIDES) {
            u8 dir;
            s32 px = Q8_TO_INT(p->sprite.base.base.x) + (Q8_TO_INT(part->base.base.x) - self->lastX);
            s32 py = Q8_TO_INT(p->sprite.base.base.y) + (Q8_TO_INT(part->base.base.y) - self->lastY);

            p->carried = &part->base.base;
            p->sprite.hitAxes = PART_DIR_DOWN;
            p->sprite.base.base.x = INT_TO_Q8(px);
            p->sprite.base.base.y = INT_TO_Q8(py);
            MovingSprite_SetPrevPos(&p->sprite, p->sprite.base.base.x, p->sprite.base.base.y);

            dir = p->sprite.dir;
            if (part->speedX > 0)
                dir |= PART_DIR_RIGHT;
            else if (part->speedX < 0)
                dir |= PART_DIR_LEFT;
            if (part->speedY > 0)
                dir |= PART_DIR_DOWN;
            else if (part->speedY < 0)
                dir |= PART_DIR_UP;
            p->sprite.dir = dir;

            if (self->kind == PLATFORM_TYPE_FALLING && self->timer == 0)
                self->timer = gRoomFrameCount;
        }
    }
}

void PlatformMover_SetTargetMotionYFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index)
{
    const struct speed_ramp *e = &gPlatformMoverMotionRecords[self->base.animSet->entries[index][1]];
    if ((s32)(part->base.mirror << 26) < 0) {
        part->rampY.start = -e->start;
        part->rampY.step = e->step;
        part->rampY.target = -e->target;
    } else {
        part->rampY = *e;
    }
}

void PlatformMover_SetTargetMotionXFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index)
{
    const struct speed_ramp *e = &gPlatformMoverMotionRecords[self->base.animSet->entries[index][0]];
    if ((s32)(part->base.mirror << 27) < 0) {
        part->rampX.start = -e->start;
        part->rampX.step = e->step;
        part->rampX.target = -e->target;
    } else {
        part->rampX = *e;
    }
}

void PlatformMover_StartTargetMotionYFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index)
{
    Ctrl_StartTargetMotionY(part, &gPlatformMoverMotionRecords[self->base.animSet->entries[index][1]]);
}

void PlatformMover_StartTargetMotionXFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index)
{
    Ctrl_StartTargetMotionX(part, &gPlatformMoverMotionRecords[self->base.animSet->entries[index][0]].start);
}

void PlatformMover_Destroy(struct platform_mover *self)
{
    Ctrl_Destroy(&self->base);
}

void PlatformMover_Init(struct platform_mover *self, s32 distX, s32 distY, u8 dirX, u8 dirY, s32 kind)
{
    Ctrl_Init(&self->base);
    if ((u32)(kind - PLATFORM_TYPE_FLIP) <= PLATFORM_TYPE_ROCK - PLATFORM_TYPE_FLIP) {
        distY = 0;
        distX = 0;
    }
    self->lastX = 0;
    self->distX = distX;
    self->lastY = 0;
    self->distY = distY;
    self->base.animSet = &gPlatformMoverMotionSet;
    self->active = 0;
    self->kind = kind;
    self->timer = 0;
    self->rangeX = distX * 2;
    self->rangeY = distY * 2;
    self->dirX = dirX;
    self->dirY = dirY;
    self->time = gRoomFrameCount + 0x78;
}

void PlatformMover_ClearActive(struct platform_mover *self)
{
    self->active = 0;
}
