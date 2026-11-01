#include "core.h"
#include "engine/util/rand.h"
#include "engine/util/aabb.h"
#include "engine/gfx/sprite_renderer.h"
#include "game/entities/part_list.h"
#include "game/ui/hud.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"

/* Actualización, Eventos, Dibujado con Aku Aku y Velocidad del Jugador (player_update.c) */

extern struct sprite_renderer *gSpriteRenderer;
extern s32 gAkuAkuInvincibleFrame;
extern s32 gAkuAkuFollowFrame;
extern s32 gLastPlayerVelY;
extern const s16 gSinTable[];

#define SIN_Q8(angle) (gSinTable[(angle) & 0xFF])

void Player_TouchPlayer(struct player *self)
{
    u32 latch = self->cleared;

    if (latch != 0)
        return;

    if (self->base.base.base.base.flags & (1 << ENTITY_BIT_ATTACKS)) {
        struct aabb box = Sprite_GetAttackBox(&self->base.base.base);
        PartList_Collide(CollidableList(), box, self->base.base.dir, &self->base.base);
    }

    if (self->base.base.base.base.flags >> ENTITY_BIT_COLLIDES) {
        struct collision_queue *q = &self->collisionQueue;
        q->count = latch;
        q->posCommitted = (u8)latch;
        CrateList_CollidePlayer(RoomCrates(), 3);
        PartList_CollideClass(TouchableList(), 4);
        ResolvePlayerCollisions();
    }
}

static inline s32 IsBlinking(struct player *p)
{
    return (p->deadline > gRoomFrameCount) ? 1 : 0;
}

void Player_HandleEvent(struct player *self, s32 from, s32 event, s32 arg)
{
    s32 i;

    switch (event) {
    case EVENT_CRYSTAL:
        LevelState_CollectCrystal(gLevelState);
        Audio_PlaySfx(gAudioContext, 0x10, 0x100);
        break;
    case EVENT_ROOM_EXIT:
        RequestRoomExit();
        Hud_ShowCounters(gHud);
        break;
    case EVENT_WARP_EXIT:
        if (gLevelState->timeTrial)
            LevelState_FreezeTimeTrial(gLevelState, 100);
        Ctrl_HandleEvent(self->base.base.mover, from, event, arg);
        Hud_ShowCounters(gHud);
        break;
    case EVENT_WARP_BONUS_ROUND:
        LevelState_RequestBonusRound(gLevelState);
        Ctrl_HandleEvent(self->base.base.mover, from, event, arg);
        break;
    case EVENT_WARP_GEM_PATH:
        LevelState_RequestGemPath(gLevelState);
        Ctrl_HandleEvent(self->base.base.mover, from, event, arg);
        break;
    case EVENT_STOPWATCH:
        if (gLevelState->maskLevel == 3)
            self->deadline = 0;
        Audio_PlaySfx(gAudioContext, 0x11, 0x100);
        LevelState_StartTimeTrial(gLevelState);
        break;
    case EVENT_CRATE_GEM:
        Audio_PlaySfx(gAudioContext, 0x12, 0x100);
        LevelState_CollectClearGem(gLevelState, 0);
        break;
    case EVENT_GEM_PATH_GEM:
        Audio_PlaySfx(gAudioContext, 0x12, 0x100);
        LevelState_CollectClearGem(gLevelState, 1);
        break;
    case EVENT_YELLOW_GEM:
        Audio_PlaySfx(gAudioContext, 0x12, 0x100);
        gLevelState->progress.flags |= PROGRESS_FLAG_YELLOW_GEM;
        break;
    case EVENT_GREEN_GEM:
        Audio_PlaySfx(gAudioContext, 0x12, 0x100);
        gLevelState->progress.flags |= PROGRESS_FLAG_GREEN_GEM;
        break;
    case EVENT_RED_GEM:
        Audio_PlaySfx(gAudioContext, 0x12, 0x100);
        gLevelState->progress.flags |= PROGRESS_FLAG_RED_GEM;
        break;
    case EVENT_BLUE_GEM:
        Audio_PlaySfx(gAudioContext, 0x12, 0x100);
        gLevelState->progress.flags |= PROGRESS_FLAG_BLUE_GEM;
        break;
    case EVENT_POWER_DOUBLE_JUMP:
    case EVENT_POWER_TORNADO_SPIN:
    case EVENT_POWER_BODY_SLAM:
    case EVENT_POWER_TURBO_RUN:
        RequestRoomExit();
        break;
    case EVENT_MASK_GAIN:
        if (gLevelState->maskLevel == 0) {
            for (i = 7; i >= 0; i--) {
                self->maskTrail[i].x = self->base.base.base.base.x;
                self->maskTrail[i].y = self->base.base.base.base.y;
            }
        }
        if ((gLevelState->maskLevel <= 2 && self->ctrlMode != PLAYER_CTRL_MODE_SWIM) ||
            gLevelState->maskLevel <= 1)
            LevelState_SetMaskHits(gLevelState, gLevelState->maskLevel + 1);
        if (gLevelState->maskLevel == 3)
            self->deadline = gRoomFrameCount + 1200;
        break;
    case EVENT_HIT:
    case EVENT_HIT_FIRE:
    case EVENT_HIT_ELECTRIC:
    case EVENT_HIT_EXPLOSION:
    case EVENT_HIT_PUFFERFISH:
    case EVENT_HIT_BITE:
    case EVENT_HIT_FROG:
    case EVENT_HIT_DART:
    case EVENT_HIT_CORTEX_SHOT:
    case EVENT_HIT_CRUSH:
        if (((self->base.base.base.base.flags >> ENTITY_BIT_VULNERABLE) & 1) && !IsBlinking(self)) {
            if (gLevelState->maskLevel != 0) {
                if (gLevelState->maskLevel <= 2) {
                    struct sprite *c = self->child;
                    self->deadline = gRoomFrameCount + 90;
                    LevelState_SetMaskHits(gLevelState, gLevelState->maskLevel - 1);
                    Audio_PlaySfx(gAudioContext, 0x13, 0x100);
                    Audio_PlaySfx(gAudioContext, 0x14, 0x100);
                    Ctrl_HandleEvent(self->base.base.mover, from, EVENT_MASK_HIT, arg);
                    EntitySpawner_SpawnEffectPart(EntitySpawner_Get(), 0x22, 3,
                                                  Q8_TO_INT(c->base.x), Q8_TO_INT(c->base.y),
                                                  (c->mirror >> 4) & 1);
                }
            } else {
                LevelState_LoseLife(gLevelState);
                Ctrl_HandleEvent(self->base.base.mover, from, event, arg);
            }
        }
        break;
    case EVENT_HANG_GRAB:
    case EVENT_HANG_RELEASE:
    case EVENT_BOUNCE:
    case EVENT_BOUNCE_HIGH:
    case EVENT_LAUNCH_PAD:
        self->base.base.rampY.start = 0;
        self->base.base.rampY.step = 0;
        self->base.base.rampY.target = 0;
        Ctrl_HandleEvent(self->base.base.mover, from, event, arg);
        break;
    case EVENT_BUMP:
        Ctrl_HandleEvent(self->base.base.mover, from, event, arg);
        break;
    }
}

void Player_Draw(struct player *self)
{
    s32 mode;

    if (gLevelState->maskLevel == 3) {
        if (!(gRoomFrameCount & 7)) {
            s32 r = RandRange(2);
            s32 m = (self->base.base.base.mirror >> 4) & 1;
            gAkuAkuInvincibleFrame = (u16)r + 2 - m * 2;
        }
        Sprite_SetFrameIndex(self->child, gAkuAkuInvincibleFrame);
        if ((s32)(self->base.base.base.mirror << 27) < 0) {
            self->child->base.x = self->base.base.base.base.x - INT_TO_Q8(6);
            self->child->base.y = self->base.base.base.base.y - INT_TO_Q8(19);
        } else {
            self->child->base.x = self->base.base.base.base.x + INT_TO_Q8(6);
            self->child->base.y = self->base.base.base.base.y - INT_TO_Q8(19);
        }
        Sprite_SetAnimIndex(self->child, (gRoomFrameCount & 4) ? 1 : 2);
        Sprite_Draw(self->child);
    }

    if (gLevelState->maskLevel == 3 || !IsBlinking(self) || (gRoomFrameCount & 4))
        SpriteRenderer_Draw(gSpriteRenderer, &self->base.base.base);
    if (gLevelState->maskLevel == 3 && !IsBlinking(self))
        LevelState_SetMaskHits(gLevelState, 2);

    self->maskTrail[self->maskTrailIdx].x = self->base.base.base.base.x;
    self->maskTrail[self->maskTrailIdx].y = self->base.base.base.base.y;
    self->maskTrailIdx = (self->maskTrailIdx + 1) % 8;

    mode = gLevelState->maskLevel;
    if ((u32)(mode - 1) <= 1) {
        s32 idx = self->maskTrailIdx;
        if (!(gRoomFrameCount & 7)) {
            s32 v = gAkuAkuFollowFrame + RandRange(3) - 1;
            if (v > 3) v = 3;
            if (v < 0) v = 0;
            gAkuAkuFollowFrame = v;
        }
        Sprite_SetFrameIndex(self->child, gAkuAkuFollowFrame);
        self->child->base.x = self->maskTrail[idx].x + SIN_Q8(gRoomFrameCount) * 16;
        self->child->base.y = self->maskTrail[idx].y + SIN_Q8(gRoomFrameCount >> 1) * 8 - 0x1800;
        self->child->tag = (u8)(mode - 1);
        Sprite_Draw(self->child);
    }

    if (self->base.base.base.animDone)
        self->base.base.base.base.flags &= ~(1 << 3);
}

s32 Player_ApplyVelocity(struct player *self)
{
    struct moving_sprite *ms = &self->base.base;

    if (ms->speedX < ms->rampX.target) {
        ms->speedX += ms->rampX.step;
        if (ms->speedX > ms->rampX.target)
            ms->speedX = ms->rampX.target;
    } else if (ms->speedX > ms->rampX.target) {
        ms->speedX -= ms->rampX.step;
        if (ms->speedX < ms->rampX.target)
            ms->speedX = ms->rampX.target;
    }

    if (ms->speedY < ms->rampY.target) {
        ms->speedY += ms->rampY.step;
        if (ms->speedY > ms->rampY.target)
            ms->speedY = ms->rampY.target;
    } else if (ms->speedY > ms->rampY.target) {
        ms->speedY -= ms->rampY.step;
        if (ms->speedY < ms->rampY.target)
            ms->speedY = ms->rampY.target;
    }

    ms->dir = 0;
    if (ms->speedX > 0)
        ms->dir = PART_DIR_RIGHT;
    else if (ms->speedX < 0)
        ms->dir = PART_DIR_LEFT;
    if (ms->speedY > 0)
        ms->dir |= PART_DIR_DOWN;
    else if (ms->speedY < 0)
        ms->dir |= PART_DIR_UP;

    ms->prevPos.x = ms->base.base.x;
    ms->prevPos.y = ms->base.base.y;
    ms->base.base.x += ms->speedX;
    ms->base.base.y += ms->speedY;
    gLastPlayerVelY = ms->speedY;
    return ms->speedX != 0 || ms->speedY != 0;
}

u8 Player_HasRampYTarget(struct player *self)
{
    return (self->base.base.rampY.target != 0) ? 1 : 0;
}

void Player_ClearSpeedY(struct player *self)
{
    self->base.base.speedY = 0;
}

void Player_StopFalling(struct player *self)
{
    if (self->base.base.speedY > 0)
        self->base.base.speedY = 0;
    if (self->base.base.rampY.start > 0)
        self->base.base.rampY.start = 0;
    if (self->base.base.rampY.step > 0)
        self->base.base.rampY.step = 0;
}

void Player_Update(struct player *self)
{
    if (self->countdown != 0)
        self->countdown -= 1;
    GroundSprite_Update(&self->base);
}

u8 Player_TouchesBox(struct player *self, struct aabb *box)
{
    struct aabb body = Sprite_GetBodyBox(&self->base.base.base);
    if (body.w > 0)
        return AabbOverlaps(&body, box);
    return 0;
}

void Player_Destroy(struct player *self)
{
    if (self->child != NULL) {
        Sprite_Destroy(self->child);
        mem_free(self->child);
    }
    CollisionQueue_Destroy(&self->collisionQueue);
    GroundSprite_Destroy(&self->base);
}
