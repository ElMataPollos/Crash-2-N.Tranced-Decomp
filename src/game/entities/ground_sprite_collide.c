#include "core.h"
#include "game/entities/entity.h"

/* Colisión Terrestre y Sondeo de Suelo/Paredes para GroundSprite
 * Ejecuta sondeos de suelo (con soporte para cuestas y escalones) y paredes laterales
 * para mantener los sprites terrestres adheridos a la geometría del nivel.
 */

#define PART_DIR_X_MASK (PART_DIR_RIGHT | PART_DIR_LEFT)
#define PART_DIR_Y_MASK (PART_DIR_UP | PART_DIR_DOWN)

extern void *gLevelLayers;
extern u8 LevelLayers_Probe(void *layers, s32 mode, struct vec2 *pos, s32 span, s32 *outValue);
extern s32 LevelLayers_ProbeFloor(void *layers, struct vec2 *pos, s32 *outValue);
extern s32 LevelLayers_ProbeSolidFloor(void *layers, struct vec2 *pos, s32 *outValue);
extern s32 MovingSprite_CheckPlayerContact(struct moving_sprite *self);
extern u8 MovingSprite_ProbeEdgeTerrain(struct moving_sprite *self, s32 mode, const struct hitbox_quad *quad);
extern void OffsetToHitboxEdge(struct sprite_obj *self, struct vec2 *pos, s32 mode, const struct hitbox_quad *quad);
extern void OffsetToHitboxEdgeStart(struct sprite_obj *self, struct vec2 *pos, s32 mode, const struct hitbox_quad *quad);

u8 GroundSprite_ProbeFloor(struct ground_sprite *self, const struct hitbox_quad *quad, u8 *outFlag)
{
    s32 origY = self->moving.sprite.base.y;
    struct vec2 pos;
    u8 hit;
    s32 grounded;

    pos.x = self->moving.sprite.base.x;
    pos.y = self->moving.sprite.base.y;
    OffsetToHitboxEdge(&self->moving.sprite, &pos, PART_DIR_DOWN, quad);
    pos.x = Q8_TO_INT(pos.x);
    pos.y = Q8_TO_INT(pos.y);

    grounded = (self->moving.sprite.base.f.bytes.flags2 >> ENTITY_BIT2_GROUNDED) & 1;
    if (!grounded)
        pos.y--;

    if (self->moving.sprite.mirrorBits.flipX < 0)
        pos.x -= quad->w >> 1;
    else
        pos.x += quad->w >> 1;

    hit = (u8)LevelLayers_ProbeFloor(gLevelLayers, &pos, &origY);
    if (hit) {
        self->moving.sprite.base.y = origY & ~0xFF;
        grounded = (self->moving.sprite.base.f.bytes.flags2 >> ENTITY_BIT2_GROUNDED) & 1;
        if (!grounded)
            self->moving.sprite.base.y -= INT_TO_Q8(1);
        self->moving.sprite.base.f.b.grounded = 1;
        return hit;
    }

    grounded = (self->moving.sprite.base.f.bytes.flags2 >> ENTITY_BIT2_GROUNDED) & 1;
    if (!grounded) {
        pos.y++;
        hit = (u8)LevelLayers_ProbeFloor(gLevelLayers, &pos, &origY);
        if (hit) {
            self->moving.sprite.base.y = origY & ~0xFF;
            self->moving.sprite.base.f.b.grounded = 1;
            return hit;
        }
        grounded = (self->moving.sprite.base.f.bytes.flags2 >> ENTITY_BIT2_GROUNDED) & 1;
    }

    if (grounded)
        *outFlag = 1;
    self->moving.sprite.base.f.b.grounded = 0;
    return hit;
}

s32 GroundSprite_ProbeTerrainAxes(struct ground_sprite *self)
{
    s32 origX, origY;
    struct vec2 pos;
    u8 unused = 0;
    u8 floorMiss = 0;
    s32 result = 0;
    u8 hit = 0;
    const struct hitbox_quad *quad;
    s32 mode;

    if (!self->moving.sprite.base.vtable->IsNearCamera(self) ||
        !self->moving.sprite.base.f.b.collides)
        return 0;

    if (!(self->moving.sprite.dir & PART_DIR_Y_MASK) &&
        (self->moving.sprite.base.f.bytes.flags2 & ENTITY_FLAG2_FLOOR_PROBE))
        result = PART_DIR_DOWN;

    self->moving.hitMask = 0;
    quad = self->moving.sprite.base.vtable->GetBounds(self);
    if (self->moving.sprite.base.f.bytes.flags2 & ENTITY_FLAG2_FLOOR_PROBE)
        hit = GroundSprite_ProbeFloor(self, quad, &floorMiss);
    if (hit && result == 0)
        result = PART_DIR_DOWN;

    if (floorMiss == 1) {
        u8 c;
        origY = self->moving.sprite.base.y;
        pos.x = self->moving.sprite.base.x;
        pos.y = self->moving.sprite.base.y;
        OffsetToHitboxEdge(&self->moving.sprite, &pos, PART_DIR_DOWN, quad);
        pos.x = Q8_TO_INT(pos.x);
        pos.y = Q8_TO_INT(pos.y);
        if (self->moving.sprite.mirrorBits.flipX < 0)
            pos.x -= quad->w >> 1;
        else
            pos.x += quad->w >> 1;
        c = (u8)LevelLayers_ProbeSolidFloor(gLevelLayers, &pos, &origY);
        if (c) {
            self->moving.sprite.base.y = origY & ~0xFF;
            hit = GroundSprite_ProbeFloor(self, quad, &unused);
        } else {
            self->moving.sprite.base.y += INT_TO_Q8(1);
            hit = GroundSprite_ProbeFloor(self, quad, &unused);
        }
    }

    mode = self->moving.sprite.dir & PART_DIR_X_MASK;
    if (mode && !hit) {
        s32 span = quad->h - 0x10;
        pos.x = self->moving.sprite.base.x;
        pos.y = self->moving.sprite.base.y;
        origX = self->moving.sprite.base.x;
        OffsetToHitboxEdgeStart(&self->moving.sprite, &pos, mode, quad);
        pos.x = Q8_TO_INT(pos.x);
        pos.y = Q8_TO_INT(pos.y) + 8;
        if (LevelLayers_Probe(gLevelLayers, mode, &pos, span, &origX)) {
            self->moving.hitMask |= mode;
            result |= mode;
            self->moving.sprite.base.x = origX;
        }
    }

    mode = self->moving.sprite.dir & PART_DIR_Y_MASK;
    if (mode && !hit) {
        s32 span = quad->w;
        pos.x = self->moving.sprite.base.x;
        pos.y = self->moving.sprite.base.y;
        origY = self->moving.sprite.base.y;
        OffsetToHitboxEdgeStart(&self->moving.sprite, &pos, mode, quad);
        pos.x = Q8_TO_INT(pos.x);
        pos.y = Q8_TO_INT(pos.y);
        if (LevelLayers_Probe(gLevelLayers, mode, &pos, span, &origY)) {
            result |= mode;
            self->moving.hitMask |= mode;
            self->moving.sprite.base.y = origY;
        }
    }
    return result;
}

s32 GroundSprite_CheckPlayerContact(struct ground_sprite *self)
{
    u8 *p = &self->moving.hitAxes;
    u8 val = *p;

    if (self->moving.sprite.base.f.b.collides) {
        val |= (u8)GroundSprite_ProbeTerrainAxes(self);
        *p = val;
        MovingSprite_CheckPlayerContact(&self->moving);
        if (*p & PART_DIR_DOWN) {
            s32 grounded;
            self->moving.sprite.base.f.b.unk_5 = 0;
            grounded = (self->moving.sprite.base.f.bytes.flags2 >> ENTITY_BIT2_GROUNDED) & 1;
            if (!grounded &&
                !MovingSprite_ProbeEdgeTerrain(&self->moving, PART_DIR_DOWN,
                                               self->moving.sprite.base.vtable->GetBounds(self))) {
                self->moving.sprite.base.f.b.unk_5 = 1;
                *p &= PART_DIR_X_MASK | PART_DIR_UP;
            }
        }
    }
    return self->moving.hitAxes;
}
