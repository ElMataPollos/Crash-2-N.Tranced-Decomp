#ifndef GUARD_ENGINE_SAVE_H
#define GUARD_ENGINE_SAVE_H

#include "core.h"
#include "gba/gba.h"

/* Motor de Guardado y Almacenamiento Flash 64K / EEPROM
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 *
 * Mapeo de ROM:
 *   - 0x08038000 - 0x08038d00: Almacenamiento Flash 64K / EEPROM, buffers DMA y streaming.
 *   - 0x08038d00 - 0x0803a000: Perfil de guardado, gestión de slots y despacho de eventos.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Registros DMA para transferencias Flash / RAM */
#define REG_DMA3SAD_SAVE   (*(vu32 *)(REG_BASE + 0xD4))
#define REG_DMA3DAD_SAVE   (*(vu32 *)(REG_BASE + 0xD8))
#define REG_DMA3CNT_SAVE   (*(vu32 *)(REG_BASE + 0xDC))

/* Estados del menú / interfaz de guardado */
#define SAVE_STATE_MAIN                0
#define SAVE_STATE_LOAD                1
#define SAVE_STATE_LOAD_LINK           2
#define SAVE_STATE_LINK_TRANSFER       3
#define SAVE_STATE_MESSAGE             4
#define SAVE_STATE_SAVE                5
#define SAVE_STATE_DELETE              6
#define SAVE_STATE_CONFIRM_DELETE      7
#define SAVE_STATE_UNK8                8
#define SAVE_STATE_CONFIRM_OVERWRITE   9
#define SAVE_STATE_UNK10               10

/* Buffer descriptor para streaming Flash */
struct FlashStreamBuffer {
    u32 *vtable;
    s32 field_4;
    u16 width;
    u16 height;
    u32 field_c;
    u16 pitch;
    u16 field_12;
    u32 field_16;
    u32 field_17;
    u32 frameCounter;
    u32 totalBytes;
    u32 *lineBuffer;
    u32 *workBuffer;
    u32 streamOffset;
    u32 streamLength;
    u32 streamHalfLength;
    u8 isReady;
};

/* Descriptor de slot de guardado */
struct SaveFileContext {
    s32 state;
    s32 subState;
    s32 parentCtx;
    u8 mode;
    s32 activeSlot;
    s32 slotCount;
    u16 *portalList;
    u32 flags;
    s32 targetVolume;
    u32 *subContext;
    s8 isOverwrite;
};

/* =========================================================================
 * Prototipos: flash_storage.c (0x08038000 - 0x08038d00)
 * ========================================================================= */
void FlashStorage_ResetState(void *param_1);
void FlashStorage_TriggerTransfer(void *param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u8 param_6, u8 param_7);
void FlashStorage_InitStreamBuffer(u32 *param_1, u32 *param_2, u32 param_3, u32 param_4);
void FlashStorage_StepStreamBuffer(u32 *param_1);
u32  FlashStorage_DispatchStreamChunk(u32 *param_1);
void FlashStorage_UpdateTimer(void *param_1);
void FlashStorage_ResetTimer(void *param_1);
u32  FlashStorage_IsActive(void *param_1);
u8   FlashStorage_IsReady(void *param_1);
void FlashStorage_DmaCopyChannel(void *param_1, u32 param_2);
void FlashStorage_DmaWriteChannel(void *param_1, u32 param_2, u32 param_3, u32 param_4);
u32  FlashStorage_CheckTimeout(void *param_1);
void FlashStorage_FreeStreamBuffer(u32 *param_1);
void FlashStorage_CloseStream(void *param_1, u32 param_2);
u32 *FlashStorage_OpenStream(u32 *param_1);
u32 *FlashStorage_AllocIndexedBuffer(u32 *param_1, u32 *param_2);
u32  FlashStorage_ReadIndexedEntry(void *param_1, s32 param_2);
u32  FlashStorage_SeekIndexedEntry(void *param_1, u32 param_2);
void *FlashStorage_InitDirectBuffer(u32 *param_1, s32 param_2);

/* =========================================================================
 * Prototipos: save_file.c (0x08038d00 - 0x0803a000)
 * ========================================================================= */
void *SaveFile_Init(u32 *param_1, u16 *param_2, s32 param_3, u8 param_4, s8 param_5);
void  SaveFile_Destroy(s32 param_1);
void  SaveFile_SetupView(s32 param_1);
void  SaveFile_ProcessInput(s32 param_1);
u32   SaveFile_RenderFrame(s32 *param_1);
void  SaveFile_DrawSlots(s32 param_1);
u32   SaveFile_DispatchAction(s32 param_1, u32 param_2, u32 param_3);
u32   SaveFile_HandleEvent(void *param_1, void *param_2, s32 param_3);

#ifdef __cplusplus
}
#endif

#endif /* GUARD_ENGINE_SAVE_H */
