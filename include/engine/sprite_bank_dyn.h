#ifndef GUARD_ENGINE_SPRITE_BANK_DYN_H
#define GUARD_ENGINE_SPRITE_BANK_DYN_H

#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_bank.h"
#include "engine/gfx/hitbox_quad.h"
#include "engine/util/aabb.h"

/* Gestor Dinámico de Bancos de Sprites y Colas de Animación (SpriteBankDyn & AnimQueue)
 * Vicarious Visions GBA Engine - Crash Bandicoot 2: N-Tranced
 *
 * Módulos:
 * - sprite_bank_dyn.c: Ensamblado y dibujado de piezas OAM, render afín, cajas y frames (0x08008008 - 0x080097b0)
 * - anim_queue.c: Cola de animación, ordenación por prioridad, física y colisiones (0x08009b04 - 0x0800b790)
 */

/* Entidad base de 0x28 bytes */
struct entity_base_28 {
    s32 x;                    /* 0x00: Posición X fija (24.8) */
    s32 y;                    /* 0x04: Posición Y fija (24.8) */
    u16 id;                   /* 0x08: ID de entidad / tipo */
    u8 pad_0A[2];             /* 0x0A */
    s32 state;                /* 0x0C */
    s32 timer;                /* 0x10 */
    s32 unk_14;               /* 0x14 */
    u8 flags;                 /* 0x18 */
    u8 pad_19[3];             /* 0x19 */
    s16 width;                /* 0x1C */
    s16 height;               /* 0x1E */
    s16 scaleX;               /* 0x20 */
    s16 scaleY;               /* 0x22 */
    const void *vtable;       /* 0x24 */
};

/* Objeto Sprite de 0x60 bytes */
struct sprite_obj_60 {
    s32 x;                    /* 0x00 */
    s32 y;                    /* 0x04 */
    u16 id;                   /* 0x08 */
    u8 pad_0A[2];             /* 0x0A */
    s32 state;                /* 0x0C */
    s32 timer;                /* 0x10 */
    s32 unk_14;               /* 0x14 */
    u8 flags0;                /* 0x18 */
    u8 flags1;                /* 0x19 */
    u8 pad_1A[2];             /* 0x1A */
    s16 width;                /* 0x1C */
    s16 height;               /* 0x1E */
    s16 scaleX;               /* 0x20 */
    s16 scaleY;               /* 0x22 */
    const void *vtable;       /* 0x24 */
    u32 unk_28;               /* 0x28 */
    const struct sprite_bank *bank; /* 0x2C */
    u8 unk_30;                /* 0x30 */
    u8 screenSpace;           /* 0x31 */
    u16 unk_32;               /* 0x32 */
    u16 unk_34;               /* 0x34 */
    u8 flipX;                 /* 0x36 */
    u8 flipY;                 /* 0x37 */
    u8 animating;             /* 0x38 */
    u8 unk_39[3];             /* 0x39 */
    s32 customPalette;        /* 0x3C */
    u8 animIndex;             /* 0x40 */
    u8 pad_41[3];             /* 0x41 */
    s32 frameIndex;           /* 0x44 */
    s32 stepTimer;            /* 0x48 */
    u8 animDone;              /* 0x4C */
    u8 pad_4D[3];             /* 0x4D */
    s16 affineScale;          /* 0x50 */
    s16 unk_52;               /* 0x52 */
    s32 unk_54;               /* 0x54 */
    void *childPart;          /* 0x58 */
    u8 pad_5C[4];             /* 0x5C */
};

/* Nodo de lista y cola de entidades animadas (AnimQueue) */
struct anim_queue_entry {
    void *entity;             /* 0x00 */
    struct anim_queue_entry *next; /* 0x04 */
    s32 priority;             /* 0x08 */
    void *bucket;             /* 0x0C */
    u8 unk_10;                /* 0x10 */
    u8 unk_11;                /* 0x11 */
    u8 pad_12[2];             /* 0x12 */
};

struct anim_queue_mgr {
    s32 capacity;             /* 0x00 */
    s32 count;                /* 0x04 */
    s32 reserved;             /* 0x08 */
    s32 unk_0C;               /* 0x0C */
    void **entities;          /* 0x10 */
    void **items;             /* 0x14 */
    void **list;              /* 0x18 */
};

/* Prototipos: sprite_bank_dyn.c (0x08008008 - 0x080097b0) */
void *Entity_Create_28(u16 id, s32 x, s32 y);
void Entity_Init_28(void *self);
void *Entity_Construct_28(void *self);
void Entity_SetPosWorld(s32 *pos, s32 x, s32 y);
void Entity_SetPosWorldVec(s32 *pos, const s32 *vec);
void Entity_SetPosRaw(s32 *pos, s32 x, s32 y);
void Entity_SetPosRawVec(s32 *pos, const s32 *vec);
void DrawSpritePieces(void *cursor, void *part, const s32 *screenPos);
void DrawAffineSpritePieces(void *cursor, void *part, const s32 *screenPos);
void SpriteObj_DrawAtWorld(void *self, s32 worldX, s32 worldY);
void SpriteObj_Draw(void *self);
void SpriteObj_InitAnimFields(void *self);
void Sprite_GetFrameBox0(struct hitbox_quad *outBox, void *self);
void Sprite_GetFrameBox1(struct hitbox_quad *outBox, void *self);
void GetSpriteAttackBox(struct hitbox_quad *outBox, void *self);
void GetSpriteBodyBox(struct hitbox_quad *outBox, void *self);
void Sprite_StepAnim(void *self);
s32 Sprite_ReturnZero(void);
u32 Sprite_DispatchTableA(void *self, s32 index);
u32 Sprite_DispatchTableB(void *self, s32 index);
u32 Sprite_DispatchTableC(void *self, s32 index);
void Sprite_DrawIfVisible(void *self);
void Sprite_UpdateAndDraw(void *self);
const u8 *GetSpriteTileBase(void);
const struct sprite_frame *GetSpriteFrame(void *self);
void *SpriteObj_Create_60(u16 id, s32 x, s32 y);
void SpriteObj_Destroy_60(void *self, u32 deleteFlag);
void *SpriteObj_Construct_60(void *self);
void Sprite_SetFrame(void *self, s32 frame);
void Sprite_SetAnimDone(void *self, u8 done);
s32 Sprite_GetCustomPalette(void *self);
u32 GetPaletteSlot(void *self);
void Sprite_ResetFrame(void *self);
void Sprite_ResetStepTimer(void *self);
void Sprite_SetAnim(void *self, u8 animIdx);
void Sprite_DrawWithOffset(s32 *self, s32 offX, s32 offY);
void *SpriteObj_SetupVtable_60(void *self);

/* Prototipos: anim_queue.c (0x08009b04 - 0x0800b790) */
void AnimQueue_CheckAndDispatch(void *mgr, s32 p2, s32 p3, s32 p4, s32 p5, void *entity, void *caller);
void AnimQueue_CheckCollisions(void *mgr, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, void *caller);
void AnimQueue_PurgeDead(void *mgr);
void AnimQueue_PushEntity(s32 *mgr, void *entity);
void AnimQueue_QueueActive(void *mgr, void *entity);
void AnimQueue_SortByPriority(void *mgr);
s32 AnimQueue_ProcessQueue(void *mgr, void *p2, void *p3, void *p4);
void AnimQueue_CheckAabbOverlap(void *box, void *entity, void *other);
void AnimQueue_CalcBounds(void *outBounds, void *p2, s32 scale, void *p4);
void AnimQueue_UpdateBounds(void *self, s32 arg);
void AnimQueue_RefreshBounds(s32 *entry, void *arg);
void AnimQueue_TransformBox(s32 *outBox, u32 dir, s8 flip);
void AnimQueue_ApplyMotion(s32 *self, void *p2, s32 mode);
void AnimQueue_Stub_ace0(void *p1, void *p2, void *p3);
void *SpriteEntity_Create_80(s16 x, s16 y, s16 z, u32 spawnIdx);
void SpriteEntity_Destroy_80(void *self, u32 deleteFlag);
void SpriteEntity_Init_80(void *self);
void *SpriteEntity_Construct_80(void *self);
s32 SpriteEntity_CheckOverlap(void *self, const struct hitbox_quad *box);
void SpriteEntity_CallVtable(void *self);
void SpriteEntity_SetPriority(void *self, s32 priority);
void SpriteEntity_SetVelocity(void *self, s32 vx, s32 vy, s32 vz);
void SpriteEntity_UpdatePhysics(void *self);
void SpriteEntity_StepMotion(s32 *self);
void SpriteEntity_ProbeTerrain(s32 *self, s32 axis, u8 *outContact);
void *SpritePlayer_Create_A0(u16 id, s32 x, s32 y);
void SpritePlayer_Destroy_A0(void *self);
void SpritePlayer_Init_A0(void *self);
void *SpritePlayer_Construct_A0(void *self);
void *SpritePlayer_Spawn_A0(s32 *self, u16 id, s32 x, s32 y);
void SpritePlayer_ResetState_A0(void *self);

#endif /* GUARD_ENGINE_SPRITE_BANK_DYN_H */
