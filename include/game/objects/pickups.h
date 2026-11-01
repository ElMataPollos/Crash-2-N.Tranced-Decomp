#ifndef GUARD_GAME_OBJECTS_PICKUPS_H
#define GUARD_GAME_OBJECTS_PICKUPS_H

#include "core.h"
#include "game/entities/entity.h"

#define PICKUP_MODE_BOB       0
#define PICKUP_MODE_HOP_LEFT  1
#define PICKUP_MODE_HOP_RIGHT 2
#define PICKUP_MODE_HOP_UP    3
#define WUMPA_MODE_PAYOUT     0xFF

#define PICKUP_STATE_IDLE     0
#define PICKUP_STATE_TO_HUD   1
#define PICKUP_STATE_FLY_OFF  2
#define WUMPA_STATE_PAYOUT    3

struct pickup_obj {
    struct sprite_obj sprite;
    s32 velX;
    s32 velY;
    u8 state;
    u8 counter;
    u8 mode;
    u8 phase;
    struct vec2 anchor;
};

struct stopwatch_obj {
    struct sprite_obj sprite;
};

struct entity_spawner {
    void (**funcs)(u32 id, u16 x, u16 y, u16 param);
    s32 count;
};

/* entity_spawner.c & room_entities.c */
void EntitySpawner_Init(struct entity_spawner *self);
void EntitySpawner_Destroy(struct entity_spawner *self);
void EntitySpawner_CreateGlobal(void);
void EntitySpawner_DestroyGlobal(void);
void EntitySpawner_SetTable(struct entity_spawner *self, void (**table)(u32, u16, u16, u16), s32 n);
void EntitySpawner_Spawn(struct entity_spawner *self, u32 id, const u16 *rec);
struct moving_sprite *EntitySpawner_SpawnEffectPart(s32 anim, s32 tag, s32 x, s32 y, s32 mirror);
struct moving_sprite *EntitySpawner_LaunchEffectPart(s32 anim, s32 tag, s32 margin, s32 z, s32 speed, struct moving_sprite *src);
struct pickup_obj *EntitySpawner_DropWumpa(s32 x, s32 y, u32 p3, u32 p4, u8 toHud);
struct pickup_obj *EntitySpawner_DropExtraLife(s32 x, s32 y, u32 p3, u32 p5, u8 toHud);

/* wumpa.c & wumpa_update.c */
void Wumpa_SendToHud(struct pickup_obj *self);
void Wumpa_StartPayout(struct pickup_obj *self);
void Wumpa_UpdateHop(struct pickup_obj *self);
void Wumpa_Draw(struct pickup_obj *self);
s32 Wumpa_GetClassId(struct pickup_obj *self);
void Wumpa_Destroy(struct pickup_obj *self);
void Wumpa_Reset(struct pickup_obj *self);
void Wumpa_Init(struct pickup_obj *self);
s32 Wumpa_CheckPlayerContact(struct pickup_obj *self);
void Wumpa_SetHome(struct pickup_obj *self, s32 px, s32 py);
void Wumpa_SetHop(struct pickup_obj *self, s32 mode);
void Wumpa_SetCounter(struct pickup_obj *self, u8 value);
void Wumpa_CheckPickup(struct pickup_obj *self);
void Wumpa_PickUp(struct pickup_obj *self, u8 randomize);
void Wumpa_Update(struct pickup_obj *self);
struct pickup_obj *Wumpa_Create(u16 id, u16 x, u16 y, u16 special);
void Wumpa_Spawn(u32 id, u16 x, u16 y, u16 param);

/* extra_life.c */
void ExtraLife_CheckPickup(struct pickup_obj *self);
void ExtraLife_PickUp(struct pickup_obj *self, u8 randomize);
void ExtraLife_Update(struct pickup_obj *self);
struct pickup_obj *ExtraLife_Create(u16 id, u16 x, u16 y, s32 unused);
void ExtraLife_SendToHud(struct pickup_obj *self);
void ExtraLife_UpdateHop(struct pickup_obj *self);
void ExtraLife_Draw(struct pickup_obj *self);
s32 ExtraLife_GetClassId(struct pickup_obj *self);
void ExtraLife_Destroy(struct pickup_obj *self);
void ExtraLife_Reset(struct pickup_obj *self);
void ExtraLife_Init(struct pickup_obj *self);
s32 ExtraLife_CheckPlayerContact(struct pickup_obj *self);
void ExtraLife_SetHome(struct pickup_obj *self, s32 px, s32 py);
void ExtraLife_SetHop(struct pickup_obj *self, u8 mode);
void ExtraLife_SetCounter(struct pickup_obj *self, u8 value);

/* stopwatch.c */
void Stopwatch_Update(struct stopwatch_obj *self);
struct stopwatch_obj *Stopwatch_Create(u16 id, u16 x, u16 y, u16 unused);
void Stopwatch_Reset(struct stopwatch_obj *self);
void Stopwatch_Destroy(struct stopwatch_obj *self);
void Stopwatch_Init(struct stopwatch_obj *self);
void Stopwatch_Spawn(u32 id, u16 x, u16 y, u16 param);

#endif /* GUARD_GAME_OBJECTS_PICKUPS_H */
