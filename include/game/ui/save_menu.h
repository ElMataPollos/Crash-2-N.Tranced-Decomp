#ifndef GUARD_GAME_UI_SAVE_MENU_H
#define GUARD_GAME_UI_SAVE_MENU_H

/* Menú de Guardado y Gestión de Partidas (SaveMenu)
 * Adaptación limpia en C para Game Boy Advance.
 * Referencia original: ref/crashxs/include/game/ui/save_menu.hpp y save.h
 */

#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/save/save.h"
#include "engine/text/font.h"
#include "game/entities/entity.h"

/* Constantes del Menú de Guardado */
#define SAVE_MENU_BLINK_BIT 2
#define SAVE_DATA_SIZE      0x200
#define SAVE_LINK_SIZE      0x200
#define SAVE_SLOT_COUNT     4
#define SAVE_SLOT_CANCEL    4
#define SAVE_OPTION_COUNT   5

#define SAVE_VERSION        0x12
#define SAVE_CHECKSUM_SEED  0

/* Sonidos y Efectos de Audio */
#ifndef SFX_MENU_MOVE
#define SFX_MENU_MOVE       0x46
#endif
#ifndef SFX_MENU_BACK
#define SFX_MENU_BACK       0x47
#endif
#ifndef SFX_MENU_ERROR
#define SFX_MENU_ERROR      0x48
#endif
#ifndef SFX_MENU_SELECT
#define SFX_MENU_SELECT     0x49
#endif
#ifndef SONG_WARP_ROOM
#define SONG_WARP_ROOM      0x10
#endif

/* Resumen estadístico de una ranura de guardado (0x14 bytes) */
struct settings_row_stats {
    s32 percent;
    s32 gems;
    s32 relics;
    s32 lives;
    s32 crystals;
};

/* Estados de la máquina de estados del Menú de Guardado */
enum save_menu_state {
    SAVE_MENU_STATE_MAIN              = 0,  /* Opciones principales: Cargar, Link, Guardar, Borrar, Salir */
    SAVE_MENU_STATE_LOAD              = 1,  /* Selección de ranura para Cargar partida */
    SAVE_MENU_STATE_LOAD_LINK         = 2,  /* Ranuras recibidas por cable Link */
    SAVE_MENU_STATE_LINK_TRANSFER     = 3,  /* Proceso de intercambio por cable Link en curso */
    SAVE_MENU_STATE_MESSAGE           = 4,  /* Pantalla con mensaje de 2 líneas (A/START para volver) */
    SAVE_MENU_STATE_SAVE              = 5,  /* Selección de ranura para Guardar partida */
    SAVE_MENU_STATE_DELETE            = 6,  /* Selección de ranura para Borrar partida */
    SAVE_MENU_STATE_CONFIRM_DELETE    = 7,  /* Diálogo de confirmación ¿Borrar partida? */
    SAVE_MENU_STATE_UNK8              = 8,  /* Estado no utilizado */
    SAVE_MENU_STATE_CONFIRM_OVERWRITE = 9,  /* Diálogo de confirmación ¿Sobrescribir partida? */
    SAVE_MENU_STATE_UNK10             = 10  /* Estado de guarda superior */
};

/* Acciones posibles en el menú */
enum save_action {
    SAVE_ACTION_NONE = 0,
    SAVE_ACTION_LOAD,
    SAVE_ACTION_SAVE,
    SAVE_ACTION_DELETE,
    SAVE_ACTION_OVERWRITE
};

/* Ranura de guardado en EEPROM (0x70 bytes) */
struct save_slot {
    u8 progress[0x68];                      /* Bloque empaquetado de progreso (GameProgress) */
    u8 level;                               /* ID del nivel actual (0x68) */
    u8 pad_69;
    u16 sfxVolume;                          /* Volumen de efectos de sonido (0x6A) */
    u16 musicVolume;                        /* Volumen de música (0x6C) */
    u8 pad_6E[2];
};

/* Estructura del registro EEPROM completo de 4 Kbit (0x200 bytes) */
struct save_data {
    struct save_slot slots[SAVE_SLOT_COUNT];/* 0x000 - 4 ranuras de guardado */
    u8 unused_1c0[0x1F4 - 4 * sizeof(struct save_slot)]; /* Relleno hasta el trailer */
    u8 slotEmpty[SAVE_SLOT_COUNT];          /* 0x1F4 - Flags de ranura vacía */
    u8 magic;                               /* 0x1F8 - 'C' (0x43) */
    u8 versionNibble;                       /* 0x1F9 - SAVE_VERSION (0x12) */
    u8 flags;                               /* 0x1FA - Flags de sistema */
    u8 field_1fb;                           /* 0x1FB - Campo reservado */
    u32 checksum;                           /* 0x1FC - Suma de comprobación aditiva */
};

/* Estructura para transferencia de datos por cable Link (0x220 bytes) */
struct save_transfer {
    u32 remaining;                          /* Bytes restantes por enviar */
    u32 totalReceived;                      /* Total de bytes recibidos */
    struct save_data *tmpl;                 /* Registro fuente */
    u8 *cursor;                             /* Cursor de lectura */
    u8 data[SAVE_LINK_SIZE];                /* Buffer de datos recibidos */
    u8 *writePtr;                           /* Cursor de escritura en buffer */
    u32 sendDone;                           /* Flag de envío completado */
    u32 receiveDone;                        /* Flag de recepción completada */
    u32 settleTimer;                        /* Contador de estabilización */
};

/* Estructura principal del Menú de Guardado (`struct save_menu`, 0xE4 bytes) */
struct save_menu {
    u32 frame;                              /* 0x00 - Contador de fotogramas global */
    s32 flags;                              /* 0x04 - Contador 0-0xFF; bit 2 es parpadeo de resaltado */
    u8 done;                                /* 0x08 - Bandera de salida del bucle modal */
    u8 gameLoaded;                          /* 0x09 - Bandera: se ha cargado una partida con éxito */
    u8 pad_0A[2];
    u32 state;                              /* 0x0C - Estado actual (enum save_menu_state) */
    s32 cursor;                             /* 0x10 - Cursor de opción (0..4) o ranura (0..3, 4=Cancelar) */
    const u8 *messageLine1;                 /* 0x14 - Primera línea de texto en pantalla de mensaje */
    const u8 *messageLine2;                 /* 0x18 - Segunda línea de texto en pantalla de mensaje */
    union dispcnt dispcnt;                  /* 0x1C - Sombra del registro REG_DISPCNT */
    u32 pendingSlot;                        /* 0x24 - Ranura pendiente para borrado/sobrescritura */
    struct settings_row_stats currentStats; /* 0x28 - Resumen de estadísticas de la partida en curso */
    struct settings_row_stats rowStats[SAVE_SLOT_COUNT]; /* 0x3C - Resúmenes de las 4 ranuras */
    struct save_data *cartSave;             /* 0x8C - Puntero a datos guardados del cartucho */
    struct save_data *linkSave;             /* 0x90 - Puntero a datos recibidos por cable Link */
    u8 unused_94[0xA8 - 0x94];
    struct sprite_obj *rowObjA[5];          /* 0xA8 - Iconos de gemas para cada fila */
    struct sprite_obj *rowObjB[5];          /* 0xBC - Iconos de reliquias para cada fila */
    struct sprite_obj *rowObjC[5];          /* 0xD0 - Iconos de cristales para cada fila */
};

/* Instancia global singleton del Menú de Guardado */
extern struct save_menu *gSaveMenu;

/* =========================================================================
 * Prototipos de Funciones del Ciclo de Vida y Control (save_menu.c)
 * ========================================================================= */
void SaveMenu_Init(struct save_menu *self);
void SaveMenu_Destroy(struct save_menu *self);
void SaveMenu_Reset(struct save_menu *self);
void SaveMenu_Update(struct save_menu *self);
u8 SaveMenu_Run(struct save_menu *self, u32 state, u32 cursor);
u8 RunSaveMenu(u32 state, u32 cursor);

void SaveMenu_Open(void);
void SaveMenu_Close(void);
void SaveMenu_CommitFrame(struct save_menu *self);
void SaveMenu_MessageInput(struct save_menu *self, u32 keys);

/* =========================================================================
 * Prototipos de Funciones Gráficas y Dibujo (save_menu_draw.c)
 * ========================================================================= */
void SaveMenu_Draw(struct save_menu *self);
void SaveMenu_DrawSlots(struct save_menu *self, struct save_data *handle, s32 selectedIndex);
void SaveMenu_DrawCursor(struct save_menu *self, s32 x, s32 y);
void SaveMenu_DrawPrompt(struct save_menu *self, s32 promptTextId);
void SaveMenu_DrawStatus(struct save_menu *self, s32 label1, s32 label2, s32 rowIdx, u8 isSelected);

void SaveMenu_DrawMain(struct save_menu *self);
void SaveMenu_DrawLoad(struct save_menu *self);
void SaveMenu_DrawLoadLink(struct save_menu *self);
void SaveMenu_DrawSave(struct save_menu *self);
void SaveMenu_DrawDelete(struct save_menu *self);
void SaveMenu_DrawOverwrite(struct save_menu *self);
void SaveMenu_DrawConfirmDelete(struct save_menu *self);
void SaveMenu_DrawMessage(struct save_menu *self);
void SaveMenu_DrawCancel(struct save_menu *self, u8 highlight);
void SaveMenu_DrawTitle(struct save_menu *self, s32 labelIndex);
void SaveMenu_DrawEmptySlotLabel(struct save_menu *self, s32 x, s32 y, u8 highlight);
void SaveMenu_DrawMessageLines(struct save_menu *self, const u8 *label1, const u8 *label2);
void SaveMenu_DrawYesNoPrompt(struct save_menu *self, s32 value);
void SaveMenu_DrawSlotStats(struct save_menu *self, s32 label1, s32 label2, s32 rowIdx, u8 flag);

s32 SaveMenu_GetBlinkPalette(struct save_menu *self);
s32 SaveMenu_IsBlinkOn(struct save_menu *self);
void SaveMenu_LoadBg(struct save_menu *self);
void SaveMenu_InitIcons(struct save_menu *self);
s32 SaveMenu_LinkExchange(struct save_menu *self);
void SaveMenu_BeginLinkTransfer(struct save_menu *self);
void SaveMenu_EndLinkTransfer(struct save_menu *self);
void SaveMenu_RefreshSlotSummaries(struct save_menu *self, struct save_data *handle);
void SaveMenu_LoadData(struct save_menu *self);
void SaveMenu_SummarizeProgress(struct settings_row_stats *dest, const void *progress);
void SaveMenu_DeleteSlot(struct save_menu *self, s32 row);

/* =========================================================================
 * Prototipos de Funciones de Entrada e Interacción (save_menu_input.c)
 * ========================================================================= */
void SaveMenu_HandleInput(struct save_menu *self, u32 keys);
void SaveMenu_SelectSlot(struct save_menu *self, s32 slot);
void SaveMenu_ConfirmAction(struct save_menu *self);
void SaveMenu_CancelAction(struct save_menu *self);

void SaveMenu_Input(struct save_menu *self, u32 keys);
void SaveMenu_MainInput(struct save_menu *self, u32 keys);
void SaveMenu_MoveCursor(struct save_menu *self, u32 keys);
void SaveMenu_LoadInput(struct save_menu *self, u32 keys, struct save_data *handle);
void SaveMenu_LinkInput(struct save_menu *self);
void SaveMenu_SaveToSlot(struct save_menu *self, s32 rowIndex);
void SaveMenu_OverwriteInput(struct save_menu *self, u32 keys);
void SaveMenu_SaveInput(struct save_menu *self, u32 keys);
void SaveMenu_DeleteInput(struct save_menu *self, u32 keys);
void SaveMenu_ConfirmDeleteInput(struct save_menu *self, u32 keys);

/* =========================================================================
 * Operaciones de Datos de Guardado (SaveData)
 * ========================================================================= */
s32 SaveData_Read(struct save_data *self, s32 len);
s32 SaveData_Write(struct save_data *self, s32 len);
s32 SaveData_Load(struct save_data *self);
s32 SaveData_Store(struct save_data *self);
void SaveData_Reset(struct save_data *self);
void SaveData_Validate(struct save_data *self);
u8 SaveData_CheckChecksum(struct save_data *self);
void SaveData_UpdateChecksum(struct save_data *self);
u32 SaveData_GetGameId(struct save_data *self);
u8 SaveData_IsSlotEmpty(struct save_data *self, s32 rowIndex);
void SaveData_ReadSlot(struct save_data *self, s32 row, void *dst);
void SaveData_WriteSlot(struct save_data *self, s32 row, const void *src);
void SaveData_EraseSlot(struct save_data *self, s32 row);
void SaveData_SetFlags(struct save_data *self, u8 mask);

/* Operaciones de Transferencia Link (SaveTransfer) */
void SaveTransfer_Init(struct save_transfer *self);
void SaveTransfer_Reset(struct save_transfer *self);
void SaveTransfer_SetRecord(struct save_transfer *self, struct save_data *record);
void *SaveTransfer_GetData(struct save_transfer *self);
s32 SaveTransfer_Poll(struct save_transfer *self);
void SaveTransfer_SendChunk(struct save_transfer *self);
void SaveTransfer_ReceiveChunk(struct save_transfer *self, s32 playerIndex);

#endif /* GUARD_GAME_UI_SAVE_MENU_H */
