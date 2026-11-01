#ifndef GUARD_ENGINE_DIALOGUE_H
#define GUARD_ENGINE_DIALOGUE_H

/*
 * include/engine/dialogue.h
 *
 * Motor de Diálogos, Texto Multilingüe y Renderizado de Fuentes
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Rango ROM: 0x08002988 - 0x080057b8 (26 funciones verificadas en Ghidra).
 */

#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/text/font.h"

#define DIALOGUE_SLOT_SIZE          0x6C
#define DIALOGUE_MAX_SLOTS          4
#define DIALOGUE_MAX_SPRITE_OBJS    5

/* Estadísticas de nivel y progreso para el diálogo y cuadros de texto */
struct dialogue_level_stats {
    u32 completionPercent;
    u32 clearGems;
    u32 allRelics;
    u32 gemFlags;
    u32 crystals;
};

/* Entrada de datos de diálogo (108 bytes / 0x6C) */
struct dialogue_slot_data {
    u8 raw[DIALOGUE_SLOT_SIZE];
};

/* Contexto principal de la máquina de estados de diálogo (0x328 bytes) */
struct dialogue_context {
    u32 frameCount;                         // 0x00
    u32 animTimer;                          // 0x04
    u8  exitFlag;                           // 0x08
    u8  pad_09[3];                          // 0x09 - 0x0B
    u32 state;                              // 0x0C
    s32 selectedOption;                     // 0x10
    u32 subState;                           // 0x14
    u32 optionFlags;                        // 0x18
    u8  pad_1C[8];                          // 0x1C - 0x23
    u32 optionPointers[12];                 // 0x24 - 0x53
    s32 optionCount;                        // 0x54
    u16 dispcnt;                            // 0x58
    u8  bgFlags;                            // 0x5A
    u8  pad_5B;                             // 0x5B
    u8  resultFlag;                         // 0x5C
    u8  pad_5D[27];                         // 0x5D - 0x77
    struct dialogue_level_stats stats[4];   // 0x78 - 0xC7
    u32 bufferState;                        // 0xC8
    void *textBufferA;                      // 0xCC (200 dec)
    void *textBufferB;                      // 0xD0 (0xCC)
    u8  pad_D4[16];                         // 0xD4 - 0xE3
    void *spriteObjsA[DIALOGUE_MAX_SPRITE_OBJS]; // 0xE4 - 0xF7
    void *spriteObjsB[DIALOGUE_MAX_SPRITE_OBJS]; // 0xF8 - 0x10B
    void *spriteObjsC[DIALOGUE_MAX_SPRITE_OBJS]; // 0x10C - 0x11F
    u8  pad_120[108];                       // 0x120 - 0x18B
    u32 streamBuffers[16];                  // 0x18C - 0x1CB
    u8  pad_1CC[44];                        // 0x1CC - 0x1F7
    u8  tagC;                               // 0x1F8 ('C')
    u8  tagExclamation;                     // 0x1F9 ('!')
    u8  tagPadA;                            // 0x1FA
    u8  tagPadB;                            // 0x1FB
    u8  pad_1FC[296];                       // 0x1FC - 0x323
    u8  fadePending;                        // 0x324
    u8  pad_325[3];                         // 0x325 - 0x327
};

/* --- Funciones de Diálogo (src/engine/text/dialogue.c) --- */
void  Dialogue_CloseAndReset(void *ctx);
void  Dialogue_Free(void *ctx, u32 flags);
void *Dialogue_InitBuffers(void *ctx);
void  Dialogue_CleanupCinematic(void *ctx, u32 flags);
s32   Dialogue_VBlankWaitDMA(const void *src, u32 size);
s32   Dialogue_SetupVBlankWait(void *dst, u32 size);
s32   Dialogue_UpdateAudioStream(void *ctx);
s32   Dialogue_StepVoiceAudio(void *ctx);
s32   Dialogue_CheckTextState(const s32 *buf);
void  Dialogue_CheckTextBuffer(s32 *buf);
void  Dialogue_CopyTextEntry(void *ctx, s32 slot, void *dst);
void  Dialogue_MarkTextSeen(void *ctx, s32 slot);
void  Dialogue_SetupDmaTransfer(void *ctx);
u8    Dialogue_GetTextSeenFlag(void *ctx, s32 slot);
u32   Dialogue_RunMainLoop(void *param1, s32 param2, u32 param3);
void  Dialogue_InitOptionFlags(void *ctx, u32 flags);
void *Dialogue_AllocateContext(void *ctx);
void  Dialogue_FreeContext(void *ctx, u32 flags);
void  Dialogue_ProcessInputAndAnims(void *ctx, u16 keys);

/* --- Funciones de Render de Fuentes (src/engine/text/font_render.c) --- */
void  FontRender_InitDialogueOam(void *ctx);
void  FontRender_SetupBgMode(void *ctx);
void  FontRender_DrawDialogueText(void *ctx, void *src);
void  FontRender_UpdateTextBox(void *ctx);
void  FontRender_LoadLevelStats(void *ctx, void *stats, void *saveData);
void  FontRender_RenderFrame(void *ctx);
void  FontRender_CommitVramDma(void *ctx);

#endif /* GUARD_ENGINE_DIALOGUE_H */
