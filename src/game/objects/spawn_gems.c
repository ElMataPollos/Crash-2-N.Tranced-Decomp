#include "core.h"
#include "game/objects/pickups.h"
#include "game/level/level_state.h"

/* Spawners de Cristales, Gemas Transparentes y Gemas de Color (`spawn_gems.c`)
 * Verifica en `LevelState` si el cristal o gema ya fue recolectado antes de instanciar su sprite.
 */

extern struct level_state *gLevelState;
extern struct sprite_bank_set *gSpriteBankSet;
extern struct part_list *gTouchableList;

static void SpawnGemSprite(u32 id, u16 x, u16 y, u16 param, s32 bank, u8 tag, u8 kind)
{
    struct sprite_obj *part = Sprite_Create((u16)id, x, y, param);
    part->bank = SpriteBankSet_Bank(gSpriteBankSet, bank);
    Sprite_SetAnim(part, tag);
    part->palette = Sprite_GetAnimPaletteSlot(part);
    part->kind = kind;
    if (gTouchableList != NULL)
        PartList_Add(gTouchableList, part);
}

void Pickups_SpawnCrystal(u32 id, u16 x, u16 y, u16 param)
{
    if (!LevelState_HasCrystal(gLevelState, gLevelState->levelId)) {
        SpawnGemSprite(id, x, y, param, 37, 0, 0x1A);
    }
}

void Pickups_SpawnCrateGem(u32 id, u16 x, u16 y, u16 param)
{
    if (!LevelState_HasClearGem(gLevelState, gLevelState->levelId)) {
        struct moving_sprite *fx;
        SpawnGemSprite(id, x, y, param, 32, 1, 0x1B);
        fx = EntitySpawner_SpawnEffectPart(0x2B, 2, x, y, 0);
        if (fx != NULL)
            fx->sprite.gfxMode = 1;
    }
}

void Pickups_SpawnGemPathGem(u32 id, u16 x, u16 y, u16 param)
{
    if (!LevelState_HasClearGem(gLevelState, gLevelState->levelId)) {
        SpawnGemSprite(id, x, y, param, 32, 1, 0x1D);
    }
}

void Pickups_SpawnRedGem(u32 id, u16 x, u16 y, u16 param)
{
    if (!LevelState_HasColoredGem(gLevelState, 0)) {
        SpawnGemSprite(id, x, y, param, 32, 3, 0x1E);
    }
}

void Pickups_SpawnGreenGem(u32 id, u16 x, u16 y, u16 param)
{
    if (!LevelState_HasColoredGem(gLevelState, 2)) {
        SpawnGemSprite(id, x, y, param, 32, 2, 0x20);
    }
}

void Pickups_SpawnYellowGem(u32 id, u16 x, u16 y, u16 param)
{
    if (!LevelState_HasColoredGem(gLevelState, 1)) {
        SpawnGemSprite(id, x, y, param, 32, 0, 0x1F);
    }
}
