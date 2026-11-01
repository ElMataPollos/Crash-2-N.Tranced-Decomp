#include "core.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"

/* Funciones Trampolín de Spawners para los 19 Tipos de Cajas (`spawn_crates.c`)
 * Entradas de `gEntitySpawnFuncs` para instanciar cada variante de caja en las salas del nivel.
 */

extern struct crate *Crate_Create(u16 id, u16 x, u16 y, u16 slot, u8 type);

void Crate_SpawnTime3(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_TIME_FREEZE_3);
}

void Crate_SpawnTime2(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_TIME_FREEZE_2);
}

void Crate_SpawnTime1(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_TIME_FREEZE_1);
}

void Crate_SpawnSlot(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_SLOT);
}

void Crate_SpawnTnt(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_TNT);
}

void Crate_SpawnReinforced(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_REINFORCED);
}

void Crate_SpawnBouncyWumpa(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_BOUNCY_WOOD);
}

void Crate_SpawnMystery(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_RANDOM_ITEM);
}

void Crate_SpawnNitro(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_NITRO);
}

void Crate_SpawnLife(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_LIFE);
}

void Crate_SpawnIronArrow(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_BOUNCY_IRON);
}

void Crate_SpawnIron(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_IRON);
}

void Crate_SpawnNitroSwitch(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_NITRO_SWITCH);
}

void Crate_SpawnOutline(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_OUTLINE);
}

void Crate_SpawnArrow(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_SPRING);
}

void Crate_SpawnIronSwitch(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_IRON_SWITCH);
}

void Crate_SpawnAkuAku(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_AKU_AKU);
}

void Crate_SpawnCheckpoint(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_CHECKPOINT);
}

void Crate_SpawnBasic(u32 id, u16 x, u16 y, u16 param)
{
    Crate_Create((u16)id, x, y, param, CRATE_KIND_BASIC);
}
