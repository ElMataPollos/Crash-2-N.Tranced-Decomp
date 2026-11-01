#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"

/* Cargador de Paquetes de Fondo (BgSetup / LoadGraphicsPackage)
 * Carga paleta, tiles y tilemap de un fondo completo en VRAM aplicando el banco de paleta.
 */

extern void LoadTaggedAsset(const void *asset, void *dest);

void BgSetup_Load(struct bg_setup *self, const struct bg_package *pkg)
{
    u16 *map;
    u16 *src;
    u16 *dest;
    s32 pal;
    s32 x;
    s32 y;

    if (*(u32 *)pkg->paletteAsset >> 8 <= 0x20)
        self->ctrl.bits.colorMode = 0;
    else
        self->ctrl.bits.colorMode = 1;
    LoadTaggedAsset(pkg->paletteAsset, BG_PALETTE(self->paletteBank));
    LoadTaggedAsset(pkg->tileAsset, (void *)(VRAM + (self->charBlock << 14)));
    map = (u16 *)mem_alloc((*(u32 *)pkg->mapAsset >> 8), MEM_HEAP_EWRAM);
    LoadTaggedAsset(pkg->mapAsset, map);
    pal = self->paletteBank << 12;
    src = map;
    dest = (u16 *)(VRAM + (self->screenBlock << 11));
    for (y = 0; y < pkg->height; y++) {
        u16 *next = dest + 0x20;
        for (x = 0; x < pkg->width; x++)
            dest[x] = pal | src[x];
        src += pkg->width;
        dest = next;
    }
    mem_free(map);
}

u16 BgSetup_GetControl(struct bg_setup *self)
{
    return self->ctrl.raw;
}

void BgSetup_Init(struct bg_setup *self, u32 charBlock, u32 screenBlock, u32 paletteBank, u32 priority)
{
    self->ctrl.raw = 0;
    self->ctrl.bits.priority = priority;
    self->charBlock = charBlock;
    self->ctrl.bits.charBase = charBlock;
    self->ctrl.bits.size = 0;
    self->screenBlock = screenBlock;
    self->ctrl.bits.screenBase = screenBlock;
    self->paletteBank = paletteBank;
}
