#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/sprite_pipeline.h"

/* Pipeline de Sprites, Ensamblado OAM, VRAM Cursor y Métricas de Progreso
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Implementa 1:1:
 * - Estadísticas y porcentaje de finalización de nivel (0x080071d4 - 0x080073c0)
 * - Ensamblado y control del búfer de hardware OAM (0x08007440 - 0x080074c0)
 * - Cola de transferencias DMA a VRAM y cursor de teselas (0x08007514 - 0x08007678)
 * - Límites de bounding box, visibilidad y proyección a pantalla (0x08007d80 - 0x08007f98)
 */

/* Variables globales del motor referenciadas en las rutinas */
extern struct vram_dma_queue gVramDmaQueue; // 0x02000e50
extern u32 gFrameCount;                      // 0x020001cc
extern void *gCamera;                        // 0x02000ea4
extern void *gAudioManager;                  // 0x02000e64

extern void Sound_Play(void *audioMgr, u16 soundId);
extern bool8 AabbOverlaps(const struct aabb *boxA, const struct aabb *boxB);
extern void CpuSet(const void *src, void *dest, u32 control);

/* ========================================================================= */
/* 1. Métricas de Progreso y Finalización (0x080071d4 - 0x080073c0)           */
/* ========================================================================= */

/* 0x080071d4 - Calcula el porcentaje total de juego completado sobre 608 puntos */
s32 LevelStats_CalcCompletionPercent(const void *saveStats)
{
    const u8 *stats = (const u8 *)saveStats;
    s32 total;
    s32 crystals = LevelStats_CountCrystals(saveStats);
    s32 coloredGems = LevelStats_CountColoredGems(saveStats);
    s32 bonusItems = LevelStats_CountBonusItems(saveStats);
    s32 clearGems = LevelStats_CountClearGems(saveStats);
    s32 relicsC = LevelStats_CountRelicsTypeC(saveStats);
    s32 relicsB = LevelStats_CountRelicsTypeB(saveStats);
    s32 relicsA = LevelStats_CountRelicsTypeA(saveStats);
    u8 b3 = stats[3];
    s32 secretBits;

    total = (crystals + coloredGems + bonusItems + clearGems) * 8;
    total += relicsC * 2;
    total += relicsB * 3;
    total += relicsA * 4;

    secretBits = ((b3 >> 4) & 1) + ((b3 >> 5) & 1) + ((b3 >> 2) & 1) + ((b3 >> 1) & 1);
    total += secretBits * 8;
    total += (b3 & 8);

    return (total * 100) / 608;
}

/* 0x08007268 - Extrae los flags de gemas (7 bits inferiores) */
u8 LevelStats_GetGemFlags(const u8 *entry)
{
    return entry[0] & 0x7F;
}

/* 0x08007270 - Cuenta reliquias de Zafiro (Tipo A) */
s32 LevelStats_CountRelicsTypeA(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats;
    const u32 *target = (const u32 *)(0x081d0430 + 0x10);
    s32 count = 0;
    s32 i = 23;

    do {
        u32 time = *(const u16 *)(ptr + 4) >> 3;
        if (time != 0 && time <= *target) {
            count++;
        }
        target = (const u32 *)((const u8 *)target + 0x24);
        ptr += 4;
        i--;
    } while (i >= 0);

    return count;
}

/* 0x080072a4 - Cuenta reliquias de Oro (Tipo B) */
s32 LevelStats_CountRelicsTypeB(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats;
    const u8 *base = (const u8 *)0x081d0430;
    s32 count = 0;
    s32 offset = 0;
    s32 i = 23;

    do {
        u32 time = *(const u16 *)(ptr + 4) >> 3;
        if (time != 0 && time <= *(const u32 *)(base + offset + 0x0C) && *(const u32 *)(base + offset + 0x10) < time) {
            count++;
        }
        offset += 0x24;
        ptr += 4;
        i--;
    } while (i >= 0);

    return count;
}

/* 0x080072e8 - Cuenta reliquias de Platino (Tipo C) */
s32 LevelStats_CountRelicsTypeC(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats;
    const u8 *base = (const u8 *)0x081d0430;
    s32 count = 0;
    s32 offset = 0;
    s32 i = 23;

    do {
        u32 time = *(const u16 *)(ptr + 4) >> 3;
        if (time != 0 && time <= *(const u32 *)(base + offset + 0x08) && *(const u32 *)(base + offset + 0x0C) < time) {
            count++;
        }
        offset += 0x24;
        ptr += 4;
        i--;
    } while (i >= 0);

    return count;
}

/* 0x0800732c - Cuenta el total combinado de todas las reliquias */
s32 LevelStats_CountAllRelics(const void *saveStats)
{
    return LevelStats_CountRelicsTypeC(saveStats)
         + LevelStats_CountRelicsTypeB(saveStats)
         + LevelStats_CountRelicsTypeA(saveStats);
}

/* 0x08007350 - Cuenta ítems de fases de bonificación */
s32 LevelStats_CountBonusItems(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats + 0x54;
    s32 count = 0;
    s32 i = 2;

    do {
        count += (ptr[4] >> 2) & 1;
        ptr += 4;
        i--;
    } while (i >= 0);

    return count;
}

/* 0x08007370 - Cuenta gemas de color recolectadas (hasta 4 por categoría) */
s32 LevelStats_CountColoredGems(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats;
    u8 b = ptr[2];
    u32 gem1 = b & 7;
    u32 gem2 = (b >> 3) & 7;
    u32 gem3 = (*(const u16 *)(ptr + 2) >> 6) & 7;

    if (gem1 > 4)
        gem1 = 4;
    if (gem2 > 4)
        gem2 = 4;
    if (gem3 > 4)
        gem3 = 4;

    return gem1 + gem2 + gem3;
}

/* 0x080073a0 - Cuenta gemas transparentes en los 24 niveles */
s32 LevelStats_CountClearGems(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats;
    s32 count = 0;
    s32 i = 23;

    do {
        count += (ptr[4] >> 1) & 1;
        ptr += 4;
        i--;
    } while (i >= 0);

    return count;
}

/* 0x080073c0 - Cuenta cristales recolectados en los 21 niveles */
s32 LevelStats_CountCrystals(const void *saveStats)
{
    const u8 *ptr = (const u8 *)saveStats;
    s32 count = 0;
    s32 i = 20;

    do {
        count += ptr[4] & 1;
        ptr += 4;
        i--;
    } while (i >= 0);

    return count;
}

/* ========================================================================= */
/* 2. Pipeline de Búfer OAM (0x08007440 - 0x080074c0)                         */
/* ========================================================================= */

/* 0x08007440 - Oculta las entradas OAM no utilizadas marcando affineMode = HIDDEN */
void OamBuffer_HideUnused(struct oam_buffer *self)
{
    s32 i = self->count;

    if (i <= 0x7F) {
        u8 *ptr = (u8 *)self + (i * 8) + 0x0D;
        do {
            *ptr = (*ptr & ~4) | 2;
            ptr += 8;
            i++;
        } while (i <= 0x7F);
    }
}

/* 0x08007470 - Rebobina el cursor de OAM a la posición base */
void OamBuffer_Rewind(struct oam_buffer *self)
{
    self->count = self->base;
    self->matrixCount = 0;
}

/* 0x0800747c - Marca la posición base actual del búfer OAM */
void OamBuffer_MarkBase(struct oam_buffer *self)
{
    self->base = self->count;
    self->matrixCount = 0;
}

/* 0x08007488 - Reinicia por completo el búfer OAM */
void OamBuffer_Reset(struct oam_buffer *self)
{
    self->count = 0;
    self->matrixCount = 0;
    OamBuffer_MarkBase(self);
    OamBuffer_Rewind(self);
}

/* 0x080074a4 - Vuelca las 128 entradas OAM a memoria de hardware mediante DMA3 */
void OamBuffer_Commit(struct oam_buffer *self)
{
    REG_DMA3SAD = (uintptr_t)&self->table[0];
    REG_DMA3DAD = (uintptr_t)0x07000000; // OAM
    REG_DMA3CNT = 0x84000100;            // 256 palabras de 32 bits = 1024 bytes
    (void)REG_DMA3CNT;
}

/* 0x080074c0 - Añade un sprite al búfer OAM preservando los parámetros afines */
void OamBuffer_Add(struct oam_buffer *self, const void *entry)
{
    s32 count = self->count;

    if (count <= 0x7F) {
        union oam_shadow_entry *slot = &self->table[count];
        u16 affineParam = slot->attr[3];
        const u32 *src = (const u32 *)entry;

        slot->words[0] = src[0];
        slot->words[1] = src[1];

        slot = &self->table[self->count];
        slot->attr[3] = affineParam;
        self->count = count + 1;
    }
}

/* ========================================================================= */
/* 3. Cola de DMA a VRAM y Cursor de Teselas (0x08007514 - 0x08007678)         */
/* ========================================================================= */

/* 0x08007514 - Procesa y vacía la cola de transferencias DMA a VRAM */
void VramDmaQueue_Process(void)
{
    s32 i = 0;
    struct vram_dma_queue *queue = (struct vram_dma_queue *)0x02000e50;

    if (queue->count > 0) {
        struct vram_dma_entry *entry = queue->entries;
        do {
            REG_DMA3SAD = (uintptr_t)entry->src;
            REG_DMA3DAD = (uintptr_t)entry->dest;

            if (entry->mode == 0x20) {
                REG_DMA3CNT = (entry->size >> 2) | 0x84000000;
            } else {
                REG_DMA3CNT = (entry->size >> 1) | 0x80000000;
            }
            (void)REG_DMA3CNT;

            entry++;
            i++;
        } while (i < queue->count);
    }

    queue->count = 0;

    /* Espera a que termine la última transferencia */
    if ((s32)REG_DMA3CNT < 0) {
        while (REG_DMA3CNT & 0x80000000)
            ;
    }
}

/* 0x0800758c - Encola una nueva transferencia DMA a VRAM */
s32 VramDmaQueue_Add(const void *src, void *dest, u16 size, u16 mode)
{
    struct vram_dma_queue *queue = (struct vram_dma_queue *)0x02000e50;

    if (size == 0)
        return 0;

    if (queue->count > 0x2FF) {
        return -1;
    } else {
        struct vram_dma_entry *entry = &queue->entries[queue->count++];
        entry->dest = dest;
        entry->src = src;
        entry->size = size;
        entry->mode = mode;
        return 0;
    }
}

/* 0x08007620 - Limpia 256 palabras del búfer de cola DMA */
void VramDmaQueue_Clear(void *buffer)
{
    u32 *ptr = (u32 *)((u8 *)buffer + 0x40C);
    s32 i = 0xFF;

    do {
        *ptr = 0;
        ptr--;
        i--;
    } while (i >= 0);
}

/* 0x0800763c - Reinicia el búfer y asignación de teselas de OBJ VRAM */
void ObjVramCursor_ResetBuffer(void *cursor, u32 capacity)
{
    u32 *c = (u32 *)cursor;
    u32 zero;

    if (capacity != c[3]) {
        c[3] = capacity >> 2;
        zero = 0;
        CpuSet(&zero, (u8 *)cursor + 0x10, 0x05000100);
        c[1] = c[3];
        c[2] = c[3];
    }
}

/* 0x08007670 - Rebobina el cursor de teselas de VRAM */
void ObjVramCursor_Rewind(void *cursor)
{
    u32 *c = (u32 *)cursor;
    c[1] = c[3];
    c[2] = c[3];
}

/* 0x08007678 - Sube bloques de teselas a la memoria de OBJ VRAM */
void ObjVramCursor_UploadTiles(void *cursor, const void *src, u32 size)
{
    u32 *c = (u32 *)cursor;
    u32 tileCount = size >> 5;

    if (tileCount != 0) {
        u32 numUnits = (tileCount + 3) >> 2;
        if (c[2] + numUnits < c[0]) {
            if (c[c[2] + 4] != (uintptr_t)src) {
                u32 zero = 0;
                REG_DMA3SAD = (uintptr_t)&zero;
                REG_DMA3DAD = (uintptr_t)(c + c[2] + 4);
                REG_DMA3CNT = numUnits | 0x85000000;
                (void)REG_DMA3CNT;

                c[c[2] + 4] = (uintptr_t)src;
                VramDmaQueue_Add(src, (void *)(0x06010000 + (c[2] * 0x80)), (u16)((tileCount & 0x7FF) << 5), 0x20);
            }
            c[2] += numUnits;
        }
    }
}

/* ========================================================================= */
/* 4. Sprite Object Bounds, Visibilidad y Cámara (0x08007d80 - 0x08007f98)    */
/* ========================================================================= */

/* 0x08007d80 - Obtiene el puntero a un fotograma de sprite en el banco */
const void *SpriteObj_GetFrame(const void *bank, s32 frameIndex)
{
    const u8 *base = *(const u8 **)bank;
    return base + (frameIndex * 12);
}

/* 0x08007d90 - Obtiene el banco de sprites asociado al objeto */
const void *SpriteObj_GetBank(const void *self)
{
    return *(const void **)self;
}

/* 0x08007d98 - Comprueba si el sprite está dentro de los márgenes de visión */
u32 SpriteObj_CheckCull(void *self)
{
    u8 *obj = (u8 *)self;
    u32 culled = 0;
    u32 (*cullCallback)(void *obj, const struct aabb *box, u32 param);
    s32 *camPos;
    struct aabb viewBounds;

    if (((obj[0x18] >> 4) & 1) != 0 || *(u32 *)(obj + 0x14) == *(u32 *)0x020001cc) {
        culled = 1;
    }

    if (culled == 0) {
        viewBounds.width = 0x1B800;
        viewBounds.height = 0x11800;

        camPos = *(s32 **)(*(uintptr_t *)0x02000ea4 + 0x10);
        viewBounds.x = (camPos[0] << 8) + (s32)0xFFFF9C00;
        viewBounds.y = (camPos[1] << 8) + (s32)0xFFFFC400;

        cullCallback = *(u32 (**)(void *, const struct aabb *, u32))(*(uintptr_t *)(obj + 0x24) + 0x4C);
        culled = cullCallback(obj + *(s16 *)(*(uintptr_t *)(obj + 0x24) + 0x48), &viewBounds, *(u32 *)(*(uintptr_t *)(obj + 0x24) + 0x4C));
        culled &= 0xFF;

        if (culled == 0)
            return culled;
    }

    *(u32 *)(obj + 0x14) = *(u32 *)0x020001cc;
    return culled;
}

/* 0x08007e20 - Comprueba la colisión del AABB del sprite con otro volumen */
u32 SpriteObj_CheckAabbOverlap(void *self, const void *otherBox)
{
    s32 *obj = (s32 *)self;
    u32 culled = 0;
    const u16 *frame;
    const u8 *sub;
    struct aabb box;

    if (((((u8 *)self)[0x18] >> 4) & 1) != 0 || obj[5] == *(s32 *)0x020001cc) {
        culled = 1;
    }

    if (culled == 0) {
        sub = (const u8 *)obj[9];
        frame = (const u16 *)((uintptr_t (*)(void *, u32))*(uintptr_t *)(sub + 0x1C))(
            (u8 *)self + *(const s16 *)(sub + 0x18),
            *(const u32 *)(sub + 0x1C));

        box.x = obj[0] - ((u32)frame[2] * 0x80);
        box.y = obj[1] - ((u32)frame[3] * 0x80);
        box.width = (u32)frame[2] << 8;
        box.height = (u32)frame[3] << 8;

        culled = AabbOverlaps(&box, (const struct aabb *)otherBox);
        culled &= 0xFF;

        if (culled == 0)
            return culled;
    }

    obj[5] = *(s32 *)0x020001cc;
    return culled;
}

/* 0x08007f24 - Activa la visibilidad del sprite y reproduce el sonido si procede */
void SpriteObj_SetVisible(void *self)
{
    u8 *obj = (u8 *)self;
    obj[0x18] |= 1;

    if (*(u16 *)(obj + 8) != 0xFFFF) {
        Sound_Play(*(void **)0x02000e64, *(u16 *)(obj + 8));
    }
}

/* 0x08007f6c - Configura el hitbox rectangular del sprite centrado en su origen */
void SpriteObj_SetHitbox(void *self, s16 w, s16 h)
{
    s16 *box = (s16 *)((u8 *)self + 0x1C);

    box[0] = -(w / 2);
    box[1] = -(h / 2);
    box[2] = w;
    box[3] = h;
}

/* 0x08007f98 - Transforma coordenadas del mundo a coordenadas de pantalla relativas a cámara */
void SpriteObj_WorldToScreen(void *context, s32 worldX, s32 worldY, s32 *outScreenX, s32 *outScreenY)
{
    (void)context;
    s32 *camPos = *(s32 **)(*(uintptr_t *)0x02000ea4 + 0x10);
    s32 camX = (camPos[0] << 8) >> 8;
    s32 camY = (camPos[1] << 8) >> 8;

    *outScreenX = worldX - camX;
    *outScreenY = worldY - camY;
}
