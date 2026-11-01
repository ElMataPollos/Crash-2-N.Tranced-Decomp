#ifndef GUARD_ENGINE_SPRITE_PIPELINE_H
#define GUARD_ENGINE_SPRITE_PIPELINE_H

#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"

/* Estructura para objetivos de reliquia por nivel (36 bytes = 0x24) */
struct level_relic_target {
    u32 levelId;
    u32 unk4;
    u32 sapphireTime; // +0x08
    u32 goldTime;     // +0x0c
    u32 platinumTime; // +0x10
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    const void *unk20;
};

/* Entrada de la cola de transferencias DMA a VRAM */
struct vram_dma_entry {
    void *dest;       // +0x00
    const void *src;  // +0x04
    u16 size;         // +0x08
    u16 mode;         // +0x0a
};

struct vram_dma_queue {
    struct vram_dma_entry *entries; // +0x00
    s32 count;                       // +0x04
};

/* Gestor de paletas y caché dinámico */
struct palette_cache_manager {
    u8 hashTable[64][16];        // 0x000 - 0x3FF: tabla hash de ranuras
    const void *sourceMap[16];    // 0x400 - 0x43F: punteros a origen de datos
    const void *blendMap[16];     // 0x440 - 0x47F: paletas destino de mezcla
    s32 blendTimer[16];           // 0x480 - 0x4BF: temporizador de ciclo de mezcla
    u32 freeStack[16];            // 0x4C0 - 0x4FF: pila de ranuras libres
    s32 freeCount;                // 0x500: cantidad de ranuras disponibles
    s32 activeSlot;               // 0x504: ranura activa en animación
    void *blackPalette;           // 0x508: paleta negra por defecto
    u16 defaultBuffer[256];       // 0x50C - 0x70B: búfer por defecto
    u8 unk70C[0x90C - 0x70C];
    u8 lightingEnabled;           // 0x90C: flag de iluminación/tinte activo
    u8 pad90D[3];
    u16 *paletteBuffer;           // 0x910: puntero al búfer activo de paletas
};

/* Prototipos de funciones: Level Completion & Stats (0x080071d4 - 0x080073c0) */
s32 LevelStats_CalcCompletionPercent(const void *saveStats);
u8 LevelStats_GetGemFlags(const u8 *entry);
s32 LevelStats_CountRelicsTypeA(const void *saveStats);
s32 LevelStats_CountRelicsTypeB(const void *saveStats);
s32 LevelStats_CountRelicsTypeC(const void *saveStats);
s32 LevelStats_CountAllRelics(const void *saveStats);
s32 LevelStats_CountBonusItems(const void *saveStats);
s32 LevelStats_CountColoredGems(const void *saveStats);
s32 LevelStats_CountClearGems(const void *saveStats);
s32 LevelStats_CountCrystals(const void *saveStats);

/* Prototipos de funciones: OAM Buffer Pipeline (0x08007440 - 0x080074c0) */
void OamBuffer_HideUnused(struct oam_buffer *self);
void OamBuffer_Rewind(struct oam_buffer *self);
void OamBuffer_MarkBase(struct oam_buffer *self);
void OamBuffer_Reset(struct oam_buffer *self);
void OamBuffer_Commit(struct oam_buffer *self);
void OamBuffer_Add(struct oam_buffer *self, const void *entry);

/* Prototipos de funciones: VRAM DMA Queue & Cursor (0x08007514 - 0x08007678) */
void VramDmaQueue_Process(void);
s32 VramDmaQueue_Add(const void *src, void *dest, u16 size, u16 mode);
void VramDmaQueue_Clear(void *buffer);
void ObjVramCursor_ResetBuffer(void *cursor, u32 capacity);
void ObjVramCursor_Rewind(void *cursor);
void ObjVramCursor_UploadTiles(void *cursor, const void *src, u32 size);

/* Prototipos de funciones: Color Blend & Palette Blitters (0x08007710 - 0x08007ce4) */
u32 Color_Blend555(const u32 *colorA, const u32 *colorB, s32 factor, u32 unused);
void PaletteCache_StepBlend(void *paletteCache);
void Color_ApplyLighting(void *paletteCache, u16 *colors, s32 count);
s32 PaletteCache_FindOrAlloc(void *paletteCache, const void *palette);
void PaletteCache_FreeSlot(void *paletteCache, s32 slot);
u16 *PaletteCache_GetBuffer(void *paletteCache, s32 slot);
void PaletteCache_SetBuffer(void *paletteCache, u16 *buffer);
void PaletteCache_LoadDirect(void *paletteCache, const void *palette);
void PaletteCache_CommitDma(void *paletteCache);
void PaletteCache_Reset(void *paletteCache);
void PaletteCache_Tick(void *paletteCache);
void *PaletteCache_InitAll(void *paletteCache);
void PaletteCache_ClearBlack(void *paletteCache);

/* Prototipos de funciones: Sprite Object Bounds, Visibility & Camera (0x08007d80 - 0x08007f98) */
const void *SpriteObj_GetFrame(const void *bank, s32 frameIndex);
const void *SpriteObj_GetBank(const void *self);
u32 SpriteObj_CheckCull(void *self);
u32 SpriteObj_CheckAabbOverlap(void *self, const void *otherBox);
void SpriteObj_SetVisible(void *self);
void SpriteObj_SetHitbox(void *self, s16 w, s16 h);
void SpriteObj_WorldToScreen(void *context, s32 worldX, s32 worldY, s32 *outScreenX, s32 *outScreenY);

#endif /* GUARD_ENGINE_SPRITE_PIPELINE_H */
