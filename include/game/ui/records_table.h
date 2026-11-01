#ifndef GUARD_GAME_UI_RECORDS_TABLE_H
#define GUARD_GAME_UI_RECORDS_TABLE_H

#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/graphics_package.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"

#define RECORD_MAX_INITIALS  3
#define RECORD_MAX_ENTRIES   4

#define RELIC_NONE           0
#define RELIC_SAPPHIRE       1
#define RELIC_GOLD           2
#define RELIC_PLATINUM       3

struct record_entry {
    struct sprite_obj *charSprites[RECORD_MAX_INITIALS];
    struct sprite_obj *rankSprite;
    struct sprite_obj *relicSprite;
    struct sprite_obj *timeSprite;
    u8 initials[RECORD_MAX_INITIALS];
    u8 selectedChar;
    u8 isEnteringInitials;
    u8 isNewRecord;
    u8 rank;
    u8 relicType;
    u8 flags;
    u8 pad[1];
    u32 time;
    s32 posX;
    s32 posY;
};

struct records_table {
    struct record_entry *entries[RECORD_MAX_ENTRIES];
    u32 entryCount;
    u32 currentEntryIdx;
    u32 levelMode;
    s32 targetTime;
    s32 bestTime;
    u32 state;
    u32 timer;
    u8 active;
    u8 newRecordAchieved;
    u8 selectedInitial;
    u8 pad;
    void *background;
    struct bitmap_font *font;
};

/* Prototipos formales de las 15 funciones de la Tabla de Récords */
u32 RecordsTable_DispatchLevelMode(void *self, s32 mode);
void RecordsTable_SpawnRelicReward(struct records_table *self);
void RecordsTable_LoadBestTime(struct records_table *self);
void RecordsTable_Init(struct records_table *self);
struct record_entry *RecordsTable_ConstructEntry(struct record_entry *self);
void RecordsTable_QueueDisplay(struct record_entry *self);
void RecordsTable_SetEntryState(struct record_entry *self, s32 state);
void RecordsTable_Update(struct records_table *self);
struct sprite_obj *RecordsTable_ConstructSpriteObj(struct sprite_obj *self);
void *RecordsTable_GetEntryContext(void **self);
bool8 RecordsTable_IsRecordBeaten(void *self);
void RecordsTable_InitBackground(struct records_table *self);
void RecordsTable_CreateEntry(u16 id, u32 posX, u32 posY);
void RecordsTable_PushRowToQueue(struct record_entry *self);
void RecordsTable_InitVehicleRecords(struct records_table *self);

#endif /* GUARD_GAME_UI_RECORDS_TABLE_H */
