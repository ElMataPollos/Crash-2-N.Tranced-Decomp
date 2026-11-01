#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/sys/display.h"
#include "engine/sys/vram_dma_queue.h"
#include "engine/gfx/sprite_pipeline.h"

/* Cursor de Asignación Rápida de Tiles en OBJ VRAM (ObjVramCursor)
 * Gestiona el espacio libre en OBJ_VRAM0 (0x06010000) y encola subidas por DMA.
 */

void ObjVramCursor_Rewind(struct obj_vram_cursor *self)
{
    self->offset = self->mark;
}

void ObjVramCursor_Mark(struct obj_vram_cursor *self)
{
    self->mark = self->offset;
}

s32 ObjVramCursor_GetFreeBytes(struct obj_vram_cursor *self)
{
    return OBJ_VRAM0_SIZE - self->offset;
}

s32 ObjVramCursor_GetTile(struct obj_vram_cursor *self)
{
    return self->offset >> 5;
}

void ObjVramCursor_Reset(struct obj_vram_cursor *self)
{
    self->offset = self->mark = self->baseTile << 5;
}

s32 ObjVramCursor_Reserve(struct obj_vram_cursor *self, s32 size)
{
    if (self->offset + size <= OBJ_VRAM0_SIZE) {
        s32 tile = ObjVramCursor_GetTile(self);

        self->offset += size;
        return tile;
    }
    return -1;
}

s32 ObjVramCursor_Upload(struct obj_vram_cursor *self, const void *src, s32 size)
{
    if (self->offset + size <= OBJ_VRAM0_SIZE) {
        if (VramDmaQueue_Add(src, (void *)(OBJ_VRAM0 + self->offset), (u16)size, 0x20) == 0) {
            s32 tile = ObjVramCursor_GetTile(self);

            self->offset += size;
            return tile;
        }
        return -2;
    }
    return -1;
}

void ObjVramCursor_Destroy(struct obj_vram_cursor *self)
{
    (void)self;
}

void ObjVramCursor_Init(struct obj_vram_cursor *self, s32 count)
{
    Display_SetObjMapping1D();
    self->baseTile = count;
    ObjVramCursor_Reset(self);
    ObjVramCursor_Reset(self);
}
