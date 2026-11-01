#include "core.h"
#include "game/objects/pickups.h"
#include "game/level/level_state.h"

/* Spawners de Poderes, Cronómetro, Gema Azul y Marcador de Gema de Cajas (`spawn_pickups.c`)
 * Construye los sprites recolectables en `gTouchableList`.
 */

extern struct level_state *gLevelState;
extern struct sprite_bank_set *gSpriteBankSet;
extern struct part_list *gTouchableList;

static struct sprite_obj *SpawnTouchable(u32 id, u16 x, u16 y, u16 param, s32 bank, u8 tag, u8 kind)
{
    struct sprite_obj *part = Sprite_Create((u16)id, x, y, param);
    part->bank = SpriteBankSet_Bank(gSpriteBankSet, bank);
    Sprite_SetAnim(part, tag);
    part->palette = Sprite_GetAnimPaletteSlot(part);
    part->kind = kind;
    if (gTouchableList != NULL)
        PartList_Add(gTouchableList, part);
    return part;
}

void Pickups_SpawnPowerBodySlam(u32 id, u16 x, u16 y, u16 param)
{
    SpawnTouchable(id, x, y, param, 38, 1, 0x25);
}

void Pickups_SpawnPowerTornadoSpin(u32 id, u16 x, u16 y, u16 param)
{
    SpawnTouchable(id, x, y, param, 38, 0, 0x24);
}

void Pickups_SpawnPowerDoubleJump(u32 id, u16 x, u16 y, u16 param)
{
    SpawnTouchable(id, x, y, param, 38, 2, 0x23);
}

void Pickups_SpawnPowerTurboRun(u32 id, u16 x, u16 y, u16 param)
{
    SpawnTouchable(id, x, y, param, 38, 3, 0x26);
}

void Stopwatch_Spawn(u32 id, u16 x, u16 y, u16 param)
{
    if (LevelState_HasCrystal(gLevelState, gLevelState->levelId)) {
        struct stopwatch_obj *part = Stopwatch_Create((u16)id, x, y, param);
        part->sprite.bank = SpriteBankSet_Bank(gSpriteBankSet, 36);
        Sprite_SetAnim(&part->sprite, 0);
        part->sprite.palette = Sprite_GetAnimPaletteSlot(&part->sprite);
        part->sprite.kind = 0x1C;
        part->sprite.base.f.flags |= (1u << ENTITY_BIT_ALWAYS_ACTIVE);
        if (gTouchableList != NULL)
            PartList_Add(gTouchableList, &part->sprite);
    }
}

void Pickups_SpawnBlueGem(u32 id, u16 x, u16 y, u16 param)
{
    if (LevelState_HasColoredGem(gLevelState, 3))
        return;
    SpawnTouchable(id, x, y, param, 32, 4, 0x21);
}

void SpawnCrateGemMarker(u32 id, u16 x, u16 y, u16 param)
{
    (void)id;
    (void)x;
    (void)y;
    (void)param;
}

void *CreateTouchableSprite(u32 index, u32 tag, u32 field0A, u32 cx, u16 cy, u16 cw, u16 ch)
{
    return SpawnTouchable(cx, cy, cw, ch, (s32)index, (u8)tag, (u8)field0A);
}
