#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/fade.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/irq.h"
#include "engine/sys/memory.h"
#include "engine/save/save.h"
#include "game/entities/entity.h"
#include "game/level/level_state.h"
#include "game/ui/save_menu.h"

/* Menú de Guardado y Gestión de Partidas (`save_menu.c`)
 * Control de ciclo de vida (Init, Destroy, Reset, Update, Run) y bucle modal.
 * Referencia: ref/crashxs/src/game/ui/save_menu.cpp y save_menu_input.cpp
 */

/* Instancia global singleton del Menú de Guardado */
struct save_menu *gSaveMenu = NULL;

/* Entrada de usuario y estado de teclas */
extern union key_state gKeys;
extern s32 KeyInput_Update(void);

/* VRAM DMA queue flush */
extern void FlushVramDmaQueue(void);

/* Prototipos de subsistema de Audio */
extern void Audio_PlaySfx(u32 sfxId, s32 volume);
extern void Audio_PlaySong(u32 songId);
extern void Audio_StopSong(void);
extern u32 Audio_GetCurrentSong(void);
extern u8 Audio_IsPlaying(void);
extern void Audio_SetSfxVolume(u32 volume);
extern void Audio_SetMusicVolume(u32 volume);
extern u32 Audio_GetSfxVolume(void);
extern u32 Audio_GetMusicVolume(void);

/* Level state helpers */
extern struct level_state *gLevelState;
extern void *LevelState_PackSaveData(struct level_state *self);

/* =========================================================================
 * Operaciones del Registro de Guardado (SaveData)
 * ========================================================================= */

void SaveData_UpdateChecksum(struct save_data *self)
{
    u32 *p = (u32 *)self;
    u32 sum = SAVE_CHECKSUM_SEED;
    s32 i;

    for (i = SAVE_DATA_SIZE / 4 - 2; i >= 0; i--) {
        sum += *p++;
    }
    self->checksum = sum;
}

u8 SaveData_CheckChecksum(struct save_data *self)
{
    u32 *p = (u32 *)self;
    u32 sum = SAVE_CHECKSUM_SEED;
    s32 i;

    for (i = SAVE_DATA_SIZE / 4 - 2; i >= 0; i--) {
        sum += *p++;
    }
    return (self->checksum == sum);
}

void SaveData_Reset(struct save_data *self)
{
    s32 i;
    u8 *bytes = (u8 *)self;

    for (i = 0; i < SAVE_DATA_SIZE; i++) {
        bytes[i] = 0;
    }

    for (i = 0; i < SAVE_SLOT_COUNT; i++) {
        self->slotEmpty[i] = 1;
    }

    self->magic = 0x43;            /* 'C' */
    self->versionNibble = SAVE_VERSION; /* 0x12 */
    self->flags = 0;
    self->field_1fb = 0;

    SaveData_UpdateChecksum(self);
}

void SaveData_Validate(struct save_data *self)
{
    if (!SaveData_CheckChecksum(self)) {
        SaveData_Reset(self);
    }
}

u32 SaveData_GetGameId(struct save_data *self)
{
    return self->versionNibble >> 4;
}

u8 SaveData_IsSlotEmpty(struct save_data *self, s32 rowIndex)
{
    if (rowIndex < 0 || rowIndex >= SAVE_SLOT_COUNT)
        return 1;
    return self->slotEmpty[rowIndex];
}

void SaveData_ReadSlot(struct save_data *self, s32 row, void *dst)
{
    if (row >= 0 && row < SAVE_SLOT_COUNT) {
        if (self->slotEmpty[row] == 0) {
            MemCopy32(dst, &self->slots[row], sizeof(struct save_slot));
        }
    }
}

void SaveData_WriteSlot(struct save_data *self, s32 row, const void *src)
{
    if (row >= 0 && row < SAVE_SLOT_COUNT) {
        self->slotEmpty[row] = 0;
        MemCopy32(&self->slots[row], src, sizeof(struct save_slot));
        SaveData_UpdateChecksum(self);
    }
}

void SaveData_EraseSlot(struct save_data *self, s32 row)
{
    if (row >= 0 && row < SAVE_SLOT_COUNT) {
        self->slotEmpty[row] = 1;
        SaveData_UpdateChecksum(self);
    }
}

void SaveData_SetFlags(struct save_data *self, u8 mask)
{
    self->flags |= mask;
    SaveData_UpdateChecksum(self);
}

s32 SaveData_Read(struct save_data *self, s32 len)
{
    (void)self;
    (void)len;
    /* En hardware real aquí se invoca EEPROMRead; retorna 0 en éxito */
    return 0;
}

s32 SaveData_Write(struct save_data *self, s32 len)
{
    (void)self;
    (void)len;
    /* En hardware real aquí se invoca EEPROMWrite1_check; retorna 0 en éxito */
    return 0;
}

s32 SaveData_Load(struct save_data *self)
{
    s32 result = SaveData_Read(self, sizeof(struct save_data));
    if (result != 0) {
        return 4;
    }
    if (self->magic != 0x43) {
        return 2;
    }
    if (self->versionNibble != SAVE_VERSION) {
        return 1;
    }
    if (!SaveData_CheckChecksum(self)) {
        return 3;
    }
    return 0;
}

s32 SaveData_Store(struct save_data *self)
{
    SaveData_UpdateChecksum(self);
    s32 result = SaveData_Write(self, sizeof(struct save_data));
    if (result != 0) {
        return 4;
    }
    return 0;
}

/* =========================================================================
 * Operaciones de Transferencia Link (SaveTransfer)
 * ========================================================================= */

void SaveTransfer_Init(struct save_transfer *self)
{
    self->tmpl = NULL;
    self->cursor = NULL;
    self->writePtr = self->data;
    self->remaining = sizeof(self->data);
    self->totalReceived = 0;
    self->sendDone = 0;
    self->receiveDone = 0;
    self->settleTimer = 0;
}

void SaveTransfer_Reset(struct save_transfer *self)
{
    self->remaining = sizeof(self->data);
    self->totalReceived = 0;
    self->cursor = (u8 *)self->tmpl;
    self->writePtr = self->data;
    self->sendDone = 0;
    self->receiveDone = 0;
    self->settleTimer = 0;
}

void SaveTransfer_SetRecord(struct save_transfer *self, struct save_data *record)
{
    self->tmpl = record;
    self->cursor = (u8 *)record;
}

void *SaveTransfer_GetData(struct save_transfer *self)
{
    return self->data;
}

void SaveTransfer_SendChunk(struct save_transfer *self)
{
    if (self->remaining == 0) {
        self->sendDone = 1;
    }
}

void SaveTransfer_ReceiveChunk(struct save_transfer *self, s32 playerIndex)
{
    (void)playerIndex;
    if (self->totalReceived >= sizeof(self->data)) {
        self->receiveDone = 1;
    }
}

s32 SaveTransfer_Poll(struct save_transfer *self)
{
    if (self->sendDone && self->receiveDone) {
        if (++self->settleTimer > 0x1E)
            return 0;
    }
    return 1;
}

/* =========================================================================
 * Métodos de SaveMenu
 * ========================================================================= */

/* Manejador de entrada para el estado de mensaje (estado 4):
 * Pulsar A o START confirma y devuelve al menú principal en la opción 1 (Cargar Link). */
void SaveMenu_MessageInput(struct save_menu *self, u32 keys)
{
    if ((keys & A_BUTTON) || (keys & START_BUTTON)) {
        Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        self->state = SAVE_MENU_STATE_MAIN;
        self->cursor = 1;
    }
}

/* Compromete el estado de la pantalla al final de cada fotograma:
 * actualiza registros de hardware (DISPCNT, BG0HOFS) y vacía las colas OAM y DMA. */
void SaveMenu_CommitFrame(struct save_menu *self)
{
    REG_DISPCNT = self->dispcnt.raw;
    REG_BG0HOFS = self->frame >> 3;
    PaletteCache_Upload(gPaletteCache);
    OamBuffer_Commit(gOamBuffer);
    FlushVramDmaQueue();
}

/* Libera el menú de guardado global y sus recursos */
void SaveMenu_Close(void)
{
    if (gSaveMenu != NULL) {
        SaveMenu_Destroy(gSaveMenu);
        mem_free(gSaveMenu);
        gSaveMenu = NULL;
    }
    PaletteCache_FreeUnlockedSlots(gPaletteCache);
}

/* Construye e inicializa el menú de guardado global */
void SaveMenu_Open(void)
{
    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    gSaveMenu = (struct save_menu *)mem_alloc(sizeof(struct save_menu), MEM_HEAP_IWRAM);
    if (gSaveMenu != NULL) {
        SaveMenu_Init(gSaveMenu);
    }
}

/* Inicializa la estructura del Menú de Guardado */
void SaveMenu_Init(struct save_menu *self)
{
    /* Reservar y reiniciar los dos bloques de datos guardados */
    self->cartSave = (struct save_data *)mem_alloc(sizeof(struct save_data), MEM_HEAP_EWRAM);
    SaveData_Reset(self->cartSave);

    self->linkSave = (struct save_data *)mem_alloc(sizeof(struct save_data), MEM_HEAP_EWRAM);
    SaveData_Reset(self->linkSave);

    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    SaveMenu_InitIcons(self);
    SaveMenu_LoadBg(self);
    Audio_PlaySong(SONG_WARP_ROOM);
    SaveMenu_LoadData(self);

    /* Resumen de estadísticas del juego actual */
    void *curProgress = (gLevelState != NULL) ? LevelState_PackSaveData(gLevelState) : NULL;
    SaveMenu_SummarizeProgress(&self->currentStats, curProgress);

    /* Refrescar los resúmenes de las 4 ranuras del cartucho */
    SaveMenu_RefreshSlotSummaries(self, self->cartSave);

    /* Iniciar fundido suave de entrada */
    BrightnessFade_Start(0x80, 1, 0);
    self->gameLoaded = 0;
}

/* Destruye el menú y libera todos sus objetos e iconos de interfaz */
void SaveMenu_Destroy(struct save_menu *self)
{
    s32 i;

    /* Destruir sesión Link */
    SaveMenu_EndLinkTransfer(self);

    /* Liberar datos guardados */
    if (self->linkSave != NULL) {
        mem_free(self->linkSave);
        self->linkSave = NULL;
    }
    if (self->cartSave != NULL) {
        mem_free(self->cartSave);
        self->cartSave = NULL;
    }

    /* Liberar los 15 iconos de ranuras */
    for (i = 0; i < 5; i++) {
        if (self->rowObjA[i] != NULL) {
            UiSprite_Destroy(self->rowObjA[i]);
            mem_free(self->rowObjA[i]);
            self->rowObjA[i] = NULL;
        }
        if (self->rowObjB[i] != NULL) {
            UiSprite_Destroy(self->rowObjB[i]);
            mem_free(self->rowObjB[i]);
            self->rowObjB[i] = NULL;
        }
        if (self->rowObjC[i] != NULL) {
            UiSprite_Destroy(self->rowObjC[i]);
            mem_free(self->rowObjC[i]);
            self->rowObjC[i] = NULL;
        }
    }
}

/* Reinicia las variables volátiles del menú */
void SaveMenu_Reset(struct save_menu *self)
{
    self->frame = 0;
    self->flags = 0;
    self->done = 0;
    self->cursor = 0;
    self->state = SAVE_MENU_STATE_MAIN;
}

/* Actualización por fotograma: avanza animaciones y procesa entradas */
void SaveMenu_Update(struct save_menu *self)
{
    KeyInput_Update();
    SaveMenu_HandleInput(self, gKeys.half.pressed);
}

/* Bucle modal principal del Menú de Guardado:
 * Se ejecuta de manera continua hasta que una acción o cancelación active `self->done`.
 * Retorna 1 si se cargó una partida con éxito, o 0 si se salió sin cargar.
 */
u8 SaveMenu_Run(struct save_menu *self, u32 state, u32 cursor)
{
    u16 keys;

    self->state = state;
    self->cursor = cursor;
    self->flags = 0;
    self->done = 0;
    self->gameLoaded = 0;

    for (;;) {
        SaveMenu_Draw(self);
        FrameLimiter_WaitForVBlank();
        SaveMenu_CommitFrame(self);

        if (self->done != 0) {
            break;
        }

        KeyInput_Update();
        keys = gKeys.half.pressed;
        SaveMenu_HandleInput(self, keys);
    }

    return self->gameLoaded;
}

/* Envoltorio de conveniencia para invocar el menú modal de forma completa */
u8 RunSaveMenu(u32 state, u32 cursor)
{
    u8 opened = 0;
    u8 result;

    if (gSaveMenu == NULL) {
        SaveMenu_Open();
        opened = 1;
    }

    result = SaveMenu_Run(gSaveMenu, state, cursor);

    if (opened) {
        SaveMenu_Close();
    }

    return result;
}
