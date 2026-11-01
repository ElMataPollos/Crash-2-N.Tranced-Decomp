#ifndef GUARD_GAME_CRATES_CRATE_H
#define GUARD_GAME_CRATES_CRATE_H

#include "core.h"
#include "game/entities/entity.h"

#define CRATE_HEIGHT_PX 0x1A
#define CRATE_WIDTH_PX  0x1C

enum {
    CRATE_STATE_SPAWNING   = 0,
    CRATE_STATE_ACTIVE     = 1,
    CRATE_STATE_BOUNCED    = 2,
    CRATE_STATE_BREAKING   = 3,
    CRATE_STATE_BROKEN     = 4,
    CRATE_STATE_SOLIDIFIED = 5
};

enum {
    CRATE_KIND_BASIC           = 0x00,
    CRATE_KIND_BOUNCE          = 0x01,
    CRATE_KIND_RANDOM_ITEM     = 0x02,
    CRATE_KIND_AKU_AKU         = 0x03,
    CRATE_KIND_LIFE            = 0x04,
    CRATE_KIND_SLOT            = 0x05,
    CRATE_KIND_CHECKPOINT      = 0x06,
    CRATE_KIND_BOUNCY_WOOD     = 0x07,
    CRATE_KIND_TNT             = 0x08,
    CRATE_KIND_NITRO           = 0x09,
    CRATE_KIND_IRON            = 0x0A,
    CRATE_KIND_BOUNCY_IRON     = 0x0B,
    CRATE_KIND_IRON_SWITCH     = 0x0C,
    CRATE_KIND_NITRO_SWITCH    = 0x0D,
    CRATE_KIND_OUTLINE         = 0x0E,
    CRATE_KIND_REINFORCED      = 0x0F,
    CRATE_KIND_SPRING          = 0x10,
    CRATE_KIND_IRON_CHECKPOINT = 0x11,
    CRATE_KIND_TIME_FREEZE_1   = 0x12,
    CRATE_KIND_TIME_FREEZE_2   = 0x13,
    CRATE_KIND_TIME_FREEZE_3   = 0x14,
    CRATE_KIND_PROXIMITY       = 0x15,
    CRATE_KIND_COPTER_PACK     = 0x16,
    CRATE_KIND_COUNT           = 0x17
};

enum {
    SLOT_CRATE_CYCLE_1 = 0,
    SLOT_CRATE_CYCLE_2 = 1,
    SLOT_CRATE_CYCLE_3 = 2,
    SLOT_CRATE_LOCKED  = 3
};

struct crate;

struct crate_vtable {
    void (*Destroy)(void *self, int flags);
    void (*Reset)(void *self);
    s32 (*GetClassId)(void *self);
    const struct hitbox_quad *(*GetBounds)(void *self);
    s32 (*OverlapsRect)(void *self, const struct aabb *rect);
    s32 (*IsInsideRect)(void *self, const struct aabb *rect);
    void (*Update)(void *self);
    void (*Draw)(void *self);
    void (*TouchPlayer)(void *self);
    s32 (*CheckPlayerContact)(void *self);
    u8 (*IsNearCamera)(void *self);
    void (*HandleEvent)(void *self, s32 from, s32 event, s32 arg);
    s32 (*ClassifyContact)(void *self, struct aabb *region);
    s32 (*Hit)(struct crate *self, s32 force);
};

struct crate {
    struct sprite_obj sprite;
    u16 entityIndex;
    u8 pad_2E[2];
    struct crate *above;
    struct crate *below;
    u8 state;
    u8 kind;
    u8 breakDelay;
    s8 hitsLeft;
    u8 prizeCount;
    u8 isFalling;
    u8 pad_3E[2];
    s32 fallOffset;
    s32 fallSpeed;
    s32 fallAccel;
    s32 fallTarget;
    u8 tntTimer;
    u8 slotSubState;
    u8 slotCycleCount;
    u8 slotChoiceIdx;
    u8 slotTimer;
    u8 slotKind;
    u8 pad_56[2];
    struct crate *prev;
    struct crate *next;
    struct crate *activePrev;
    struct crate *activeNext;
};

struct crate_list {
    s32 capacity;
    s32 count;
    struct crate **crates;
    struct crate *activeHead;
    struct crate *activeTail;
    struct crate *heads[256];
    struct crate *tails[256];
    u8 pad_814[4];
};

/* crate.c */
s32 Crate_IsInsideRect(struct crate *self, const struct aabb *rect);
void ResolvePlayerCollisions(void);
struct crate *Crate_GetBelow(struct crate *self);
struct crate *Crate_GetAbove(struct crate *self);
void Crate_SetBelow(struct crate *self, struct crate *below);
void Crate_SetAbove(struct crate *self, struct crate *above);
s32 Crate_GetClassId(struct crate *self);
void Crate_Destroy(struct crate *self);
void Crate_Init(struct crate *self);

/* crate_fields.c */
s32 Crate_OpenAkuAku(struct crate *self);
void Crate_OpenLife(struct crate *self);
s32 Crate_IsKindBreakable(u8 kind);
s32 Crate_GetTop(struct crate *self);
s32 Crate_GetBottom(struct crate *self);
void Crate_CollideWithPlayer(struct crate *self);
u8 Crate_GetSlotKind(struct crate *self);
void Crate_SetSlotKind(struct crate *self, u8 val);
u8 Crate_GetSlotTimer(struct crate *self);
void Crate_DecSlotTimer(struct crate *self);
void Crate_SetSlotTimer(struct crate *self, u8 val);
u8 Crate_GetSlotChoiceIdx(struct crate *self);
void Crate_IncSlotChoiceIdx(struct crate *self);
void Crate_ResetSlotChoiceIdx(struct crate *self);
u8 Crate_GetSlotCycleCount(struct crate *self);
void Crate_IncSlotCycleCount(struct crate *self);
void Crate_ResetSlotCycleCount(struct crate *self);
u8 Crate_GetSlotSubState(struct crate *self);
void Crate_IncSlotSubState(struct crate *self);
void Crate_SetSlotSubState(struct crate *self, u8 val);
u8 Crate_GetTntTimer(struct crate *self);
void Crate_SetTntTimer(struct crate *self, u8 val);
s32 Crate_GetFallOffset(struct crate *self);
void Crate_AddFallOffset(struct crate *self, s32 delta);
void Crate_ResetFallOffset(struct crate *self);
void Crate_StartFall(struct crate *self, s32 speed, s32 accel, s32 target);
s32 Crate_GetFallSpeed(struct crate *self);
u8 Crate_IsFalling(struct crate *self);
void Crate_SetFalling(struct crate *self, u8 val);
u8 Crate_GetPrizeCount(struct crate *self);
void Crate_DecPrizeCount(struct crate *self);
void Crate_SetPrizeCount(struct crate *self, u8 val);
s8 Crate_GetHitsLeft(struct crate *self);
void Crate_DecHitsLeft(struct crate *self);
void Crate_SetHitsLeft(struct crate *self, s8 val);
u8 Crate_GetBreakDelay(struct crate *self);
void Crate_DecBreakDelay(struct crate *self);
void Crate_SetBreakDelay(struct crate *self, u8 val);
u8 Crate_GetKind(struct crate *self);
void Crate_SetKind(struct crate *self, u8 val);
u8 Crate_GetState(struct crate *self);
void Crate_SetState(struct crate *self, u8 val);
u16 Crate_GetEntityIndex(struct crate *self);
void Crate_SetEntityIndex(struct crate *self, u16 val);

/* crate_update.c & crate_states.c & crate_switches.c & crate_time_trial.c */
void Crate_Update(struct crate *self);
void Crate_FinishBroken(struct crate *self);
void Crate_UpdateTntCountdown(struct crate *self);
void Crate_UpdateSlot(struct crate *self);
void Crate_UpdateFall(struct crate *self);
void Crate_UpdateAll(void);
void Crate_DetonateNitros(struct crate *self);
void Crate_ActivateNitroSwitch(struct crate *self);
void Crate_ActivateIronSwitch(struct crate *self);
void Crate_SolidifyOutlines(void);
void Crate_SolidifyOutline(struct crate *self);
void Crate_BreakInArea(struct aabb box);
u8 Crate_ConvertForTimeTrial(u8 kind);

/* crate_list.c, crate_list_update.c, crate_list_collide.c */
s32 CrateList_CollideWithObject(struct crate_list *self, struct aabb *box, struct crate *crate, struct moving_sprite *obj);
void CrateList_Remove(struct crate_list *self, struct crate *crate);
void CrateList_RemoveAt(struct crate_list *self, s32 index);
void CrateList_AddNode(struct crate_list *self, struct crate *crate);
void CrateList_Link(struct crate_list *self, struct crate *crate, s32 col);
s32 CrateList_Add(struct crate_list *self, struct crate *crate);
void CrateList_Destroy(struct crate_list *self);
void CrateList_Append(struct crate_list *self, struct crate *crate);
void CrateList_Detach(struct crate_list *self, struct crate *crate);
void CrateList_ResetGrid(struct crate_list *self);
void CrateList_Init(struct crate_list *self, s32 capacity);
void CrateList_Unlink(struct crate_list *self, struct crate *crate, s32 col);
void CrateList_LinkActive(struct crate_list *self, struct crate *crate);
void CrateList_Update(struct crate_list *self);
void CrateList_Collide(struct crate_list *self, struct aabb box, s32 mask, struct moving_sprite *obj);
void CrateList_CollideWithPlayer(struct crate_list *self, struct aabb *box, struct crate *crate);
void CrateList_CollidePlayer(struct crate_list *self);

#endif /* GUARD_GAME_CRATES_CRATE_H */
