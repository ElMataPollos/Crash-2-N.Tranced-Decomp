#ifndef GUARD_GAME_ENTITIES_ENTITY_H
#define GUARD_GAME_ENTITIES_ENTITY_H

#include "core.h"
#include "engine/util/math_util.h"
#include "engine/util/aabb.h"
#include "engine/gfx/sprite_pipeline.h"

/* Jerarquía Base de Entidades y Objetos Sprite del Motor (Vicarious Visions GBA)
 * Tamaños exactos en ROM:
 *   - struct entity:        0x1C bytes
 *   - struct sprite_obj:    0x40 bytes
 *   - struct ui_sprite_obj: 0x40 bytes
 *   - struct moving_sprite: 0x78 bytes
 *   - struct ground_sprite: 0x80 bytes
 *   - struct part_list:     0x14 bytes
 */

#define ENTITY_ID_NONE 0xFFFF

#define PART_DIR_RIGHT 1
#define PART_DIR_LEFT  2
#define PART_DIR_UP    4
#define PART_DIR_DOWN  8

#define ENTITY_FLAG_GONE          0x0001
#define ENTITY_FLAG_ATTACKS       0x0002
#define ENTITY_FLAG_CONTACT       0x0004
#define ENTITY_FLAG_TOUCHED       0x0008
#define ENTITY_FLAG_ALWAYS_ACTIVE 0x0010
#define ENTITY_FLAG_UNK5          0x0020
#define ENTITY_FLAG_BLINK         0x0080

#define ENTITY_BIT_GONE          0
#define ENTITY_BIT_ATTACKS       1
#define ENTITY_BIT_CONTACT       2
#define ENTITY_BIT_TOUCHED       3
#define ENTITY_BIT_ALWAYS_ACTIVE 4
#define ENTITY_BIT_UNK5          5
#define ENTITY_BIT_BLINK         7

#define ENTITY_BIT2_COLLIDES     0
#define ENTITY_BIT2_SOLID        1
#define ENTITY_BIT2_VULNERABLE   2
#define ENTITY_BIT2_GROUNDED     4
#define ENTITY_BIT2_FLOOR_PROBE  5
#define ENTITY_FLAG2_FLOOR_PROBE (1 << ENTITY_BIT2_FLOOR_PROBE)

struct hitbox_quad {
    s16 offX;
    s16 offY;
    u8 w;
    u8 h;
    u8 pad[2];
};

struct sprite_point {
    s16 x;
    s16 y;
};

struct sprite_piece {
    s8 offX;
    s8 offY;
    u8 shape:2;
    u8 size:2;
    u8 flipX:1;
    u8 flipY:1;
    u8 pad:2;
    u8 tileIndex;
};

struct sprite_frame {
    u16 pieceCount;
    u16 tileSize;
    u32 tileOffset;
    const struct sprite_piece *pieces;
    struct hitbox_quad bodyBox;
    struct hitbox_quad attackBox;
    struct hitbox_quad thirdBox;
    struct sprite_point anchor;
};

struct sprite_anim {
    u8 frameCount;
    u8 duration;
    u8 looping;
    u8 paletteId;
    const struct sprite_frame *frames;
    struct hitbox_quad hitboxes[2];
};

struct sprite_bank {
    u16 animCount;
    u16 pad;
    const struct sprite_anim *anims;
    const u8 *tiles;
};

struct sprite_bank_table {
    u32 count;
    struct sprite_bank banks[1];
};

struct sprite_bank_set {
    const struct sprite_bank_table *table;
};

union entity_flags {
    u32 flags;
    struct {
        u8 flags0;
        u8 flags1;
        u8 flags2;
        u8 flags3;
    } bytes;
    struct {
        u32 gone:1;
        u32 attacks:1;
        u32 visible:1;
        u32 bit3:1;
        u32 active:1;
        u32 unk_5:1;
        u32 bit6:1;
        u32 blink:1;
        u32 byte1:8;
        u32 collides:1;
        u32 solid:1;
        u32 vulnerable:1;
        u32 bit2_3:1;
        u32 grounded:1;
        u32 floorProbe:1;
        u32 rest:10;
    } b;
};

struct entity_vtable {
    u32 reserved;
    s32 (*CheckPlayerContact)(void *self);
    const struct hitbox_quad *(*GetBounds)(void *self);
    void (*Update)(void *self);
    void (*Draw)(void *self);
    u8 (*IsOnScreen)(void *self);
    s32 (*OverlapsRect)(void *self, struct aabb *region);
    u8 (*IsNearCamera)(void *self);
    s32 (*IsInsideRect)(void *self, struct aabb *box);
    s32 (*GetClassId)(void *self);
    void (*Destroy)(void *self, s32 deleteFlag);
    s32 (*GetPriority)(void *self);
    s32 (*ApplyVelocity)(void *self);
    void (*HandleEvent)(void *self, s32 from, s32 event, s32 arg);
    void (*TouchPlayer)(void *self);
};

struct entity {
    s32 x;
    s32 y;
    u16 id;
    u8 kind;
    u8 unused_0B;
    union entity_flags f;
    s16 halfW;
    s16 halfH;
    u8 rawW;
    u8 rawH;
    u8 unused_16[2];
    const struct entity_vtable *vtable;
};

struct sprite_obj {
    struct entity base;
    const struct hitbox_quad *lastHitbox;
    const struct sprite_bank *bank;
    u8 dir;
    u8 screenSpace;
    u8 unk_26[2];
    union {
        u8 mirror;
        struct {
            u8 gfxMode:2;
            u8 mosaic:1;
            u8 colorMode:1;
            s8 flipX:1;
            s8 flipY:1;
            u8 priority:2;
        } mirrorBits;
        struct {
            u8 gfxMode:2;
            u8 mosaic:1;
            u8 colorMode:1;
            u8 mirrorX:1;
            u8 mirrorY:1;
            u8 priority:2;
        } mirrorFlags;
    };
    u8 palette:4;
    u8 pad_29[3];
    u8 animating;
    u8 tag;
    u8 pad_2E[2];
    s32 frame;
    s32 stepTimer;
    u8 animDone;
    u8 unk_39[3];
    u16 affine;
    u16 pad_3E;
};

struct speed_ramp {
    s32 start;
    s32 step;
    s32 target;
};

struct ctrl;
struct moving_sprite;

struct ctrl_vtable {
    u32 reserved;
    void (*Destroy)(struct ctrl *self, s32 deleteFlag);
    void (*Attach)(struct ctrl *self, struct moving_sprite *owner);
    void (*Update)(struct ctrl *self, struct moving_sprite *owner);
    void (*HandleEvent)(struct ctrl *self, struct moving_sprite *owner, s32 from, s32 event, s32 arg);
};

struct ctrl {
    const struct ctrl_vtable *vtable;
};

struct moving_sprite {
    struct sprite_obj sprite;
    s32 unk_40;
    struct ctrl *mover;
    struct speed_ramp rampX;
    struct speed_ramp rampY;
    s32 speedX;
    s32 speedY;
    u8 hitAxes;
    u8 probeTries;
    u8 pad_6A[2];
    s32 prevX;
    s32 prevY;
    s32 hitMask;
};

struct ground_sprite {
    struct moving_sprite moving;
    s32 type;
    u8 unk_7C[4];
};

struct part_list {
    s32 capacity;
    s32 count;
    s32 visibleCount;
    struct sprite_obj **items;
    struct sprite_obj **visible;
};

/* Prototipos de Entidad Base */
u8 Entity_IsNearCamera(struct entity *self);
s32 Entity_CheckPlayerContact(struct entity *self);
void Entity_Draw(struct entity *self);
void Entity_Update(struct entity *self);
const struct hitbox_quad *Entity_GetBounds(struct entity *self);
void Entity_SetSize(struct entity *self, s32 w, s32 h);
s32 Entity_OverlapsRect(struct entity *self, struct aabb *region);
u8 Entity_IsOnScreen(struct entity *self);
s32 Entity_IsInsideRect(struct entity *self, struct aabb *box);
struct vec2 WorldToScreen(s32 x, s32 y);
struct vec2 WorldPosToScreen(struct vec2 pos);
struct entity *Entity_Create(u16 id, u16 x, u16 y, u16 unused);
s32 Entity_GetClassId(struct entity *self);
void Entity_Reset(struct entity *self);

/* Prototipos de Sprite / SpriteObj */
const struct sprite_anim *Sprite_GetAnim(struct sprite_obj *self);
const struct sprite_frame *Sprite_GetFrame(struct sprite_obj *self);
const struct hitbox_quad *Sprite_GetBounds(struct sprite_obj *self);
const struct hitbox_quad *Sprite_GetFrameBodyBox(struct sprite_obj *self);
const struct hitbox_quad *Sprite_GetFrameAttackBox(struct sprite_obj *self);
const struct hitbox_quad *Sprite_GetFrameThirdBox(struct sprite_obj *self);
const struct sprite_point *Sprite_GetFrameAnchor(struct sprite_obj *self);
const u8 *Sprite_GetTileBase(struct sprite_obj *self);
s32 Sprite_GetAnimPaletteSlot(struct sprite_obj *self);
struct aabb Sprite_GetAnimBounds(struct sprite_obj *self);
struct aabb Sprite_GetAnimHitbox(struct sprite_obj *self);
struct aabb Sprite_GetAttackBox(struct sprite_obj *self);
struct aabb Sprite_GetBodyBox(struct sprite_obj *self);
void Sprite_AdvanceAnim(struct sprite_obj *self);
void Sprite_Update(struct sprite_obj *self);
void Sprite_DrawWithOffset(struct sprite_obj *self, s16 dx, s16 dy);
void Sprite_Draw(struct sprite_obj *self);

#endif /* GUARD_GAME_ENTITIES_ENTITY_H */
