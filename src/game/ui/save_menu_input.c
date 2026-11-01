#include "core.h"
#include "engine/sys/system.h"
#include "engine/save/save.h"
#include "game/entities/entity.h"
#include "game/level/level_state.h"
#include "game/ui/save_menu.h"

/* Menú de Guardado y Gestión de Partidas (`save_menu_input.c`)
 * Manejo de entradas del D-pad, botones A/B/START y lógica de navegación de ranuras.
 * Referencia: ref/crashxs/src/game/ui/save_menu_input.cpp
 */

extern struct level_state *gLevelState;
extern const u8 *gCrash2LinkTextPtr;
extern const u8 *gCrash3LinkTextPtr;

/* Prototipos de audio */
extern void Audio_PlaySfx(u32 sfxId, s32 volume);
extern void Audio_SetSfxVolume(u32 volume);
extern void Audio_SetMusicVolume(u32 volume);
extern u32 Audio_GetSfxVolume(void);
extern u32 Audio_GetMusicVolume(void);

/* Level state helpers */
extern void *LevelState_PackSaveData(struct level_state *self);
extern void LevelState_UnpackSaveData(struct level_state *self, const void *src);
extern u8 LevelState_GetCurrentLevel(const struct level_state *self);
extern void LevelState_SetCurrentLevel(struct level_state *self, u8 level);

/* Selecciona una ranura o la opción de cancelar (0..4) con efecto sonoro */
void SaveMenu_SelectSlot(struct save_menu *self, s32 slot)
{
    if (slot >= 0 && slot <= 4) {
        self->cursor = slot;
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
    }
}

/* Ejecuta la acción de confirmación para el estado actual (como pulsar A) */
void SaveMenu_ConfirmAction(struct save_menu *self)
{
    SaveMenu_HandleInput(self, A_BUTTON);
}

/* Ejecuta la acción de cancelación para el estado actual (como pulsar B) */
void SaveMenu_CancelAction(struct save_menu *self)
{
    SaveMenu_HandleInput(self, B_BUTTON);
}

/* Navegación mediante el D-pad para las cuatro ranuras y el botón cancelar:
 * Arriba/Abajo se desplaza en cuadrícula vertical; Izquierda/Derecha conmuta columnas (`cursor ^ 2`).
 */
void SaveMenu_MoveCursor(struct save_menu *self, u32 keys)
{
    if (keys & DPAD_UP) {
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        if ((u32)self->cursor <= 4) {
            switch (self->cursor) {
            case 0:
            case 2:
                self->cursor = 4;
                break;
            case 1:
            case 3:
                self->cursor = self->cursor - 1;
                break;
            case 4:
                self->cursor = 1;
                break;
            }
        }
        return;
    }

    if (keys & DPAD_DOWN) {
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        if ((u32)self->cursor <= 4) {
            switch (self->cursor) {
            case 0:
            case 2:
                self->cursor = self->cursor + 1;
                break;
            case 1:
            case 3:
                self->cursor = 4;
                break;
            case 4:
                self->cursor = 0;
                break;
            }
        }
        return;
    }

    if ((keys & DPAD_SIDEWAYS) && self->cursor != 4) {
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        self->cursor ^= 2;
    }
}

/* Entrada en el menú principal (estado 0):
 * B/START sale; A entra al submenú según el cursor; Arriba/Abajo mueve el cursor.
 */
void SaveMenu_MainInput(struct save_menu *self, u32 keys)
{
    if (keys & (B_BUTTON | START_BUTTON)) {
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        self->done = 1;
        return;
    }

    if (keys & A_BUTTON) {
        Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        switch (self->cursor) {
        case 0: /* Cargar Partida */
            self->state = SAVE_MENU_STATE_LOAD;
            self->cursor = 0;
            SaveMenu_RefreshSlotSummaries(self, self->cartSave);
            break;
        case 1: /* Cargar Partida Link */
            self->state = SAVE_MENU_STATE_LINK_TRANSFER;
            self->cursor = 0;
            self->messageLine1 = GetUiText(0x2b);
            self->messageLine2 = GetUiText(0x2d);
            SaveMenu_BeginLinkTransfer(self);
            break;
        case 2: /* Guardar Partida */
            self->state = SAVE_MENU_STATE_SAVE;
            self->cursor = 0;
            SaveMenu_RefreshSlotSummaries(self, self->cartSave);
            break;
        case 3: /* Borrar Partida */
            self->state = SAVE_MENU_STATE_DELETE;
            self->cursor = 0;
            SaveMenu_RefreshSlotSummaries(self, self->cartSave);
            break;
        case 4: /* Salir */
            self->done = 1;
            break;
        }
        return;
    }

    if (keys & DPAD_UP) {
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        self->cursor -= 1;
        if (self->cursor < 0) {
            self->cursor = 4;
        }
    } else if (keys & DPAD_DOWN) {
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        self->cursor += 1;
        if (self->cursor > 4) {
            self->cursor = 0;
        }
    }
}

/* Entrada para cargar partida (estados 1 y 2):
 * A/START carga la ranura seleccionada; si está vacía reproduce sonido de error.
 * B regresa al menú principal.
 */
void SaveMenu_LoadInput(struct save_menu *self, u32 keys, struct save_data *handle)
{
    struct save_slot buf;

    if ((keys & A_BUTTON) || (keys & START_BUTTON)) {
        if (self->cursor == 4) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            self->state = SAVE_MENU_STATE_MAIN;
            self->cursor = 0;
            return;
        }

        if (SaveData_IsSlotEmpty(handle, self->cursor)) {
            Audio_PlaySfx(SFX_MENU_ERROR, 0x100);
            return;
        }

        Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        SaveData_ReadSlot(handle, self->cursor, &buf);

        if (gLevelState != NULL) {
            LevelState_UnpackSaveData(gLevelState, buf.progress);
            LevelState_SetCurrentLevel(gLevelState, buf.level);
        }

        Audio_SetSfxVolume(buf.sfxVolume);
        Audio_SetMusicVolume(buf.musicVolume);
        SaveMenu_SummarizeProgress(&self->currentStats, &buf);
        self->gameLoaded = 1;
        self->done = 1;
        return;
    }

    if (keys & B_BUTTON) {
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        self->state = SAVE_MENU_STATE_MAIN;
        self->cursor = 0;
        return;
    }

    SaveMenu_MoveCursor(self, keys);
}

/* Entrada para transferencia por cable Link (estado 3) */
void SaveMenu_LinkInput(struct save_menu *self)
{
    s32 result = SaveMenu_LinkExchange(self);

    SaveMenu_EndLinkTransfer(self);

    if (result == 3) {
        self->state = SAVE_MENU_STATE_MAIN;
        self->cursor = 1;
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        return;
    }

    if (result == 2 || !SaveData_CheckChecksum(self->linkSave)) {
        self->state = SAVE_MENU_STATE_MESSAGE;
        self->messageLine1 = GetUiText(0x2c);
        self->messageLine2 = GetUiText(0x2e);
        return;
    }

    if (SaveData_GetGameId(self->cartSave) == SaveData_GetGameId(self->linkSave)) {
        self->state = SAVE_MENU_STATE_LOAD_LINK;
        self->cursor = 0;
        SaveMenu_RefreshSlotSummaries(self, self->linkSave);
        return;
    }

    switch (SaveData_GetGameId(self->linkSave)) {
    case 2:
        SaveData_SetFlags(self->cartSave, 2);
        SaveData_Store(self->cartSave);
        self->state = SAVE_MENU_STATE_MESSAGE;
        self->messageLine1 = gCrash2LinkTextPtr;
        break;
    case 3:
        SaveData_SetFlags(self->cartSave, 4);
        SaveData_Store(self->cartSave);
        self->state = SAVE_MENU_STATE_MESSAGE;
        self->messageLine1 = gCrash3LinkTextPtr;
        break;
    default:
        self->state = SAVE_MENU_STATE_MAIN;
        self->cursor = 1;
        return;
    }
    self->messageLine2 = GetUiText(0x2e);
}

/* Guarda el progreso actual en la ranura `rowIndex` del cartucho */
void SaveMenu_SaveToSlot(struct save_menu *self, s32 rowIndex)
{
    struct save_slot buf[2]; /* [0] contenido anterior, [1] nuevo contenido */
    u32 wasEmpty;

    if (!SaveData_IsSlotEmpty(self->cartSave, rowIndex)) {
        SaveData_ReadSlot(self->cartSave, rowIndex, &buf[0]);
        wasEmpty = 0;
    } else {
        wasEmpty = 1;
    }

    /* Empaquetar estado actual del juego */
    if (gLevelState != NULL) {
        void *packed = LevelState_PackSaveData(gLevelState);
        if (packed != NULL) {
            MemCopy32(&buf[1].progress, packed, sizeof(buf[1].progress));
        }
        buf[1].level = LevelState_GetCurrentLevel(gLevelState);
    } else {
        buf[1].level = 0;
    }

    buf[1].sfxVolume = (u16)Audio_GetSfxVolume();
    buf[1].musicVolume = (u16)Audio_GetMusicVolume();

    SaveData_WriteSlot(self->cartSave, rowIndex, &buf[1]);
    if (SaveData_Store(self->cartSave) != 0) {
        if (wasEmpty) {
            SaveData_EraseSlot(self->cartSave, rowIndex);
        } else {
            SaveData_WriteSlot(self->cartSave, rowIndex, &buf[0]);
        }
    } else {
        SaveMenu_SummarizeProgress(&self->rowStats[rowIndex], &buf[1]);
    }
}

/* Entrada para confirmación de sobrescritura (estado 9):
 * Opción 0 = Sí (sobrescribir), Opción 1 = No (volver a selección de ranura).
 */
void SaveMenu_OverwriteInput(struct save_menu *self, u32 keys)
{
    if ((keys & A_BUTTON) || (keys & START_BUTTON)) {
        if (self->cursor == 0) {
            SaveMenu_SaveToSlot(self, self->pendingSlot);
            self->state = SAVE_MENU_STATE_MAIN;
            self->cursor = 4;
        } else {
            self->state = SAVE_MENU_STATE_SAVE;
            self->cursor = self->pendingSlot;
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        }
        return;
    }

    if (keys & B_BUTTON) {
        self->state = SAVE_MENU_STATE_SAVE;
        self->cursor = self->pendingSlot;
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        return;
    }

    if (keys & DPAD_UP) {
        if (self->cursor == 1) {
            self->cursor = 0;
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        }
        return;
    }

    if ((keys & DPAD_DOWN) && self->cursor == 0) {
        self->cursor = 1;
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
    }
}

/* Entrada para guardar partida (estado 5):
 * Si la ranura no está vacía pide confirmación de sobrescritura (estado 9).
 */
void SaveMenu_SaveInput(struct save_menu *self, u32 keys)
{
    if ((keys & A_BUTTON) || (keys & START_BUTTON)) {
        if (self->cursor == 4) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            self->state = SAVE_MENU_STATE_MAIN;
            self->cursor = 2;
            return;
        }

        Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        if (!SaveData_IsSlotEmpty(self->cartSave, self->cursor)) {
            self->state = SAVE_MENU_STATE_CONFIRM_OVERWRITE;
            self->pendingSlot = self->cursor;
            self->cursor = 0;
        } else {
            SaveMenu_SaveToSlot(self, self->cursor);
            self->state = SAVE_MENU_STATE_MAIN;
            self->cursor = 4;
        }
        return;
    }

    if (keys & B_BUTTON) {
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        self->state = SAVE_MENU_STATE_MAIN;
        self->cursor = 2;
        return;
    }

    SaveMenu_MoveCursor(self, keys);
}

/* Entrada para borrar partida (estado 6):
 * Si la ranura contiene datos pide confirmación de borrado (estado 7).
 */
void SaveMenu_DeleteInput(struct save_menu *self, u32 keys)
{
    if ((keys & A_BUTTON) || (keys & START_BUTTON)) {
        if (self->cursor == 4) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            self->state = SAVE_MENU_STATE_MAIN;
            self->cursor = 3;
            return;
        }

        if (SaveData_IsSlotEmpty(self->cartSave, self->cursor)) {
            Audio_PlaySfx(SFX_MENU_ERROR, 0x100);
            return;
        }

        Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        self->state = SAVE_MENU_STATE_CONFIRM_DELETE;
        self->pendingSlot = self->cursor;
        self->cursor = 0;
        return;
    }

    if (keys & B_BUTTON) {
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        self->state = SAVE_MENU_STATE_MAIN;
        self->cursor = 3;
        return;
    }

    SaveMenu_MoveCursor(self, keys);
}

/* Entrada para confirmación de borrado (estado 7):
 * Opción 0 = Sí (borrar), Opción 1 = No (volver a selección de borrado).
 */
void SaveMenu_ConfirmDeleteInput(struct save_menu *self, u32 keys)
{
    if ((keys & A_BUTTON) || (keys & START_BUTTON)) {
        if (self->cursor == 0) {
            SaveMenu_DeleteSlot(self, self->pendingSlot);
            self->state = SAVE_MENU_STATE_MAIN;
            self->cursor = 4;
        } else {
            self->state = SAVE_MENU_STATE_DELETE;
            self->cursor = self->pendingSlot;
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
        }
        return;
    }

    if (keys & B_BUTTON) {
        self->state = SAVE_MENU_STATE_DELETE;
        self->cursor = self->pendingSlot;
        Audio_PlaySfx(SFX_MENU_BACK, 0x100);
        return;
    }

    if (keys & DPAD_UP) {
        if (self->cursor == 1) {
            self->cursor = 0;
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        }
        return;
    }

    if ((keys & DPAD_DOWN) && self->cursor == 0) {
        self->cursor = 1;
        Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
    }
}

/* Despachador principal de entrada de usuario para el Menú de Guardado:
 * actualiza animaciones de iconos de interfaz, redirige teclas según estado
 * e incrementa los contadores de fotogramas `frame` y `flags`.
 */
void SaveMenu_HandleInput(struct save_menu *self, u32 keys)
{
    s32 i;

    /* Actualizar animación de los 15 iconos */
    for (i = 0; i <= 4; i++) {
        if (self->rowObjA[i] != NULL) Sprite_Update(self->rowObjA[i]);
        if (self->rowObjB[i] != NULL) Sprite_Update(self->rowObjB[i]);
        if (self->rowObjC[i] != NULL) Sprite_Update(self->rowObjC[i]);
    }

    if (self->state <= SAVE_MENU_STATE_UNK10) {
        switch (self->state) {
        case SAVE_MENU_STATE_MAIN:
            SaveMenu_MainInput(self, keys);
            break;
        case SAVE_MENU_STATE_LOAD:
            SaveMenu_LoadInput(self, keys, self->cartSave);
            break;
        case SAVE_MENU_STATE_LOAD_LINK:
            SaveMenu_LoadInput(self, keys, self->linkSave);
            break;
        case SAVE_MENU_STATE_LINK_TRANSFER:
            SaveMenu_LinkInput(self);
            break;
        case SAVE_MENU_STATE_MESSAGE:
            SaveMenu_MessageInput(self, keys);
            break;
        case SAVE_MENU_STATE_SAVE:
            SaveMenu_SaveInput(self, keys);
            break;
        case SAVE_MENU_STATE_DELETE:
            SaveMenu_DeleteInput(self, keys);
            break;
        case SAVE_MENU_STATE_CONFIRM_OVERWRITE:
            SaveMenu_OverwriteInput(self, keys);
            break;
        case SAVE_MENU_STATE_CONFIRM_DELETE:
            SaveMenu_ConfirmDeleteInput(self, keys);
            break;
        case SAVE_MENU_STATE_UNK8:
        case SAVE_MENU_STATE_UNK10:
        default:
            break;
        }
    }

    self->flags = (self->flags + 1) & 0xff;
    self->frame += 1;
}

/* Alias de HandleInput */
void SaveMenu_Input(struct save_menu *self, u32 keys)
{
    SaveMenu_HandleInput(self, keys);
}
