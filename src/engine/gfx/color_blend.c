#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/sprite_pipeline.h"

/* Subsistema de Color Blend y Gestor de Paletas (Color Blend & Palette Blitter)
 * Implementa la interpolación RGB555 1:1, filtros de iluminación/tinte ambiental,
 * asignación dinámica en caché de paletas y sincronización DMA con hardware PLTT.
 */

/* 0x08007710 - Interpolación lineal 1:1 de color BGR555 con peso de mezcla */
u32 Color_Blend555(const u32 *colorA, const u32 *colorB, s32 factor, u32 unused)
{
    u32 colA = *colorA;
    u32 colB = *colorB;
    s32 invFactor = 0x1F - factor;
    s32 rA, rB, gA, gB, bA, bB;
    s32 r, g, b;
    u32 result = unused;

    /* Canal Rojo (bits 0-4) */
    rA = (s32)((colA & 0x1F) * factor);
    if (rA < 0)
        rA += 0x1F;
    rA >>= 5;

    rB = (s32)((colB & 0x1F) * invFactor);
    if (rB < 0)
        rB += 0x1F;
    rB >>= 5;

    r = ((u16)(rA + rB)) & 0x1F;
    result = (result & ~0x1F) | r;

    /* Canal Verde (bits 5-9) */
    gA = (s32)(((colA >> 5) & 0x1F) * factor);
    if (gA < 0)
        gA += 0x1F;
    gA >>= 5;

    gB = (s32)(((colB >> 5) & 0x1F) * invFactor);
    if (gB < 0)
        gB += 0x1F;
    gB >>= 5;

    g = ((u16)(gA + gB)) & 0x1F;
    result = (result & 0xFFFFFC1F) | (g << 5);

    /* Canal Azul (bits 10-14) */
    bA = (s32)(((colA >> 10) & 0x1F) * factor);
    if (bA < 0)
        bA += 0x1F;
    bA >>= 5;

    bB = (s32)(((colB >> 10) & 0x1F) * invFactor);
    if (bB < 0)
        bB += 0x1F;
    bB >>= 5;

    b = ((u16)(bA + bB)) & 0x1F;
    result = (result & 0xFFFF83FF) | (b << 10);

    return result;
}

/* 0x080077c4 - Avanza el ciclo de mezcla en las 16 ranuras de paleta */
void PaletteCache_StepBlend(void *paletteCache)
{
    s32 slot;

    for (slot = 0; slot < 16; slot++) {
        const u16 *blendTarget = *(const u16 **)((u8 *)paletteCache + 0x440 + slot * 4);
        if (blendTarget != NULL) {
            s32 *timerPtr = (s32 *)((u8 *)paletteCache + 0x480 + slot * 4);
            s32 timer = *timerPtr;
            s32 phase = timer;
            s32 weight;
            s32 c;

            if (phase < 0)
                phase += 0x3F;
            phase = timer - (phase >> 6) * 0x40;
            weight = 0x20 - phase;
            if (weight < 0)
                weight = -weight;

            *timerPtr = timer + 2;

            for (c = 1; c < 16; c++) {
                const u16 *colA = *(const u16 **)((u8 *)paletteCache + 0x400 + slot * 4) + c;
                const u16 *colB = blendTarget + c;
                u32 blended = Color_Blend555((const u32 *)colA, (const u32 *)colB, weight, 0);
                u16 *destBuf = PaletteCache_GetBuffer(paletteCache, slot);
                destBuf[c] = (u16)blended;
            }
        }
    }
}

/* 0x08007864 - Aplica filtro de iluminación/tinte ambiental a colores BGR555 */
void Color_ApplyLighting(void *paletteCache, u16 *colors, s32 count)
{
    if (*(u8 *)((u8 *)paletteCache + 0x90C) == 1 && count > 0) {
        do {
            u32 color = *colors;
            s32 r = ((s32)((color & 0x1F) * 0x180)) >> 8;
            s32 g, b;

            if (r > 0x1F)
                r = 0x1F;

            g = (((s32)(((color >> 5) & 0x1F) * 0x180)) >> 8) - 0x14;
            if (g < 0)
                g = 0;
            if (g > 0x1F)
                g = 0x1F;

            b = (((s32)(((color >> 10) & 0x1F) * 0x180)) >> 8) - 0x14;
            if (b < 0)
                b = 0;
            if (b > 0x1F)
                b = 0x1F;

            *colors++ = (u16)(r | (g << 5) | (b << 10));
            count--;
        } while (count != 0);
    }
}

/* 0x08007934 - Localiza una paleta en la caché o asigna una nueva ranura */
s32 PaletteCache_FindOrAlloc(void *paletteCache, const void *palette)
{
    u32 hash = ((uintptr_t)palette >> 5) & 0x3F;
    u8 *bucket = (u8 *)paletteCache + hash * 16;
    s32 i = 0;
    u32 slot;
    s32 freeIdx;

    if (*bucket != 0xFF) {
        do {
            slot = (u32)*bucket;
            if (*(const void **)((u8 *)paletteCache + 0x400 + slot * 4) == palette)
                return (s32)slot;
            bucket++;
            i++;
        } while (*bucket != 0xFF);
    }

    freeIdx = *(s32 *)((u8 *)paletteCache + 0x500) - 1;
    *(s32 *)((u8 *)paletteCache + 0x500) = freeIdx;
    slot = *(u32 *)((u8 *)paletteCache + 0x4C0 + freeIdx * 4);

    *((u8 *)paletteCache + hash * 16 + i) = (u8)slot;
    *(const void **)((u8 *)paletteCache + 0x400 + slot * 4) = palette;

    REG_DMA3SAD = (uintptr_t)palette;
    REG_DMA3DAD = (uintptr_t)PaletteCache_GetBuffer(paletteCache, (s32)slot);
    REG_DMA3CNT = 0x84000008;

    Color_ApplyLighting(paletteCache, PaletteCache_GetBuffer(paletteCache, (s32)slot), 16);

    return (s32)slot;
}

/* 0x080079d4 - Libera una ranura de paleta y reordena la cadena del hash */
void PaletteCache_FreeSlot(void *paletteCache, s32 slot)
{
    const void *source = *(const void **)((u8 *)paletteCache + 0x400 + slot * 4);

    if (source != NULL) {
        s32 freeIdx = *(s32 *)((u8 *)paletteCache + 0x500);
        u32 hashOffset;
        s32 i;
        bool8 found = FALSE;

        *(u32 *)((u8 *)paletteCache + 0x4C0 + freeIdx * 4) = (u32)slot;
        *(s32 *)((u8 *)paletteCache + 0x500) = freeIdx + 1;

        hashOffset = (((uintptr_t)source >> 5) & 0x3F) * 16;
        i = 0;
        while (*(s8 *)((u8 *)paletteCache + hashOffset + i) != -1) {
            u8 *entry = (u8 *)paletteCache + hashOffset + i;
            if (*entry == (u8)slot)
                found = TRUE;
            if (found)
                *entry = *(entry + 1);
            i++;
        }

        *(const void **)((u8 *)paletteCache + 0x400 + slot * 4) = NULL;
        *(const void **)((u8 *)paletteCache + 0x440 + slot * 4) = NULL;
    }
}

/* 0x08007a58 - Obtiene el puntero a la memoria de una ranura de paleta */
u16 *PaletteCache_GetBuffer(void *paletteCache, s32 slot)
{
    return (u16 *)(*(uintptr_t *)((u8 *)paletteCache + 0x910) + slot * 0x20);
}

/* 0x08007a68 - Establece el búfer base para el gestor de paletas */
void PaletteCache_SetBuffer(void *paletteCache, u16 *buffer)
{
    *(u16 **)((u8 *)paletteCache + 0x910) = buffer;
}

/* 0x08007a74 - Carga directamente una paleta en la ranura asignada */
void PaletteCache_LoadDirect(void *paletteCache, const void *palette)
{
    s32 slot = PaletteCache_FindOrAlloc(paletteCache, palette);

    if (slot != -1) {
        REG_DMA3SAD = (uintptr_t)palette;
        REG_DMA3DAD = (uintptr_t)PaletteCache_GetBuffer(paletteCache, slot);
        REG_DMA3CNT = 0x84000008;

        Color_ApplyLighting(paletteCache, PaletteCache_GetBuffer(paletteCache, slot), 16);

        *(const void **)((u8 *)paletteCache + 0x400 + slot * 4) = palette;
        *(const void **)((u8 *)paletteCache + 0x440 + slot * 4) = NULL;
    }
}

/* 0x08007ae4 - Vuelca las paletas activas al hardware PLTT de objetos mediante DMA */
void PaletteCache_CommitDma(void *paletteCache)
{
    REG_DMA3SAD = (uintptr_t)PaletteCache_GetBuffer(paletteCache, 0);
    REG_DMA3DAD = (uintptr_t)0x05000200; // OBJ_PLTT
    REG_DMA3CNT = 0x84000080;            // 128 palabras de 32 bits = 512 bytes
}

/* 0x08007b0c - Reinicia la tabla hash, mapas de origen y pila de ranuras libres */
void PaletteCache_Reset(void *paletteCache)
{
    u32 zero = 0;
    s32 i;
    u32 *freeStack;

    /* Limpieza de la tabla hash (0x400 bytes = 1024 bytes) */
    REG_DMA3SAD = (uintptr_t)&zero;
    REG_DMA3DAD = (uintptr_t)paletteCache;
    REG_DMA3CNT = 0x85000100; // Relleno con DMA de palabra fija, 256 palabras

    /* Limpieza del mapa de fuentes (0x40 bytes) */
    REG_DMA3SAD = (uintptr_t)&zero;
    REG_DMA3DAD = (uintptr_t)((u8 *)paletteCache + 0x400);
    REG_DMA3CNT = 0x85000010;

    /* Limpieza del mapa de mezcla (0x40 bytes) */
    REG_DMA3SAD = (uintptr_t)&zero;
    REG_DMA3DAD = (uintptr_t)((u8 *)paletteCache + 0x440);
    REG_DMA3CNT = 0x85000010;

    /* Inicialización de la pila de ranuras libres en orden descendente (15 a 0) */
    freeStack = (u32 *)((u8 *)paletteCache + 0x4FC);
    for (i = 15; i >= 0; i--) {
        *freeStack = (u32)i;
        freeStack--;
    }

    *(s32 *)((u8 *)paletteCache + 0x500) = 16;
    *(s32 *)((u8 *)paletteCache + 0x504) = 0;
}

/* 0x08007b8c - Actualiza las transiciones de paleta en cada frame */
void PaletteCache_Tick(void *paletteCache)
{
    s32 *slotPtr = (s32 *)((u8 *)paletteCache + 0x504);
    s32 slot;

    PaletteCache_StepBlend(paletteCache);

    slot = (*slotPtr + 1);
    if (slot < 0)
        slot += 0x10;
    slot -= (slot >> 4) * 0x10;
    *slotPtr = slot;

    if (*(const void **)((u8 *)paletteCache + 0x440 + slot * 4) == NULL) {
        PaletteCache_FreeSlot(paletteCache, slot);
    }
}

/* 0x08007ca8 - Inicializa por completo el subsistema de caché de paletas */
void *PaletteCache_InitAll(void *paletteCache)
{
    PaletteCache_Reset(paletteCache);
    *(u8 *)((u8 *)paletteCache + 0x90C) = 0;
    PaletteCache_ClearBlack(paletteCache);
    PaletteCache_Reset(paletteCache);
    Color_ApplyLighting(paletteCache, (u16 *)((u8 *)paletteCache + 0x50C), 512);

    return paletteCache;
}

/* 0x08007ce4 - Limpia las paletas a negro */
void PaletteCache_ClearBlack(void *paletteCache)
{
    REG_DMA3SAD = *(uintptr_t *)((u8 *)paletteCache + 0x508);
    REG_DMA3DAD = (uintptr_t)PaletteCache_GetBuffer(paletteCache, 0);
    REG_DMA3CNT = 0x80000100; // 256 medias palabras de 16 bits

    *(u16 *)PaletteCache_GetBuffer(paletteCache, 0) = 0;
}
