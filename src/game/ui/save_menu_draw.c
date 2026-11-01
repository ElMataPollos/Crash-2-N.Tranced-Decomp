#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/sys/irq.h"
#include "engine/util/util.h"
#include "engine/save/save.h"
#include "game/entities/entity.h"
#include "game/ui/save_menu.h"

/* Menú de Guardado y Gestión de Partidas (`save_menu_draw.c`)
 * Renderizado de ranuras, cursor, etiquetas de resumen, textos OAM y fondos.
 * Referencia: ref/crashxs/src/game/ui/save_menu_draw.cpp
 */

extern struct sprite_bank_set *gSpriteBankSet;
extern const struct bg_package gMenuSkyBg;
extern union key_state gKeys;
extern s32 KeyInput_Update(void);
extern u8 gLinkSessionReset;

/* Posiciona y dibuja un sprite OAM de interfaz en coordenadas de pantalla */
static inline void place_row_obj(struct sprite_obj *o, s32 x, s32 y)
{
    if (o != NULL) {
        o->base.x = INT_TO_Q8(x);
        o->base.y = INT_TO_Q8(y);
        Sprite_DrawWithOffset(o, 0, 0);
    }
}

/* Macro de aplicación de paleta según resaltado y fotograma de parpadeo */
#define SET_HIGHLIGHT(fontPtr, flag) \
    if (flag) \
        Font_SetPalette((fontPtr), SaveMenu_IsBlinkOn(self) ? 1 : 2); \
    else \
        Font_SetPalette((fontPtr), 0)

/* Consulta si el parpadeo de selección está activo en el fotograma actual */
s32 SaveMenu_IsBlinkOn(struct save_menu *self)
{
    return (self->flags >> SAVE_MENU_BLINK_BIT) & 1;
}

/* Devuelve el índice de paleta intermitente (1 o 2) para el cursor */
s32 SaveMenu_GetBlinkPalette(struct save_menu *self)
{
    if (SaveMenu_IsBlinkOn(self)) {
        return 1;
    }
    return 2;
}

/* Dibuja dos líneas de mensaje centradas en la pantalla en gSmallFont */
void SaveMenu_DrawMessageLines(struct save_menu *self, const u8 *label1, const u8 *label2)
{
    screen_w_t w;
    screen_x_t x;
    (void)self;

    Font_SetPalette(gSmallFont, 0);
    if (label1 != NULL) {
        w = Font_MeasureText(gSmallFont, label1);
        x = (DISPLAY_WIDTH - w) >> 1;
        Font_SetPos(gSmallFont, x, DISPLAY_ART_Y + 0x87);
        Font_DrawText(gSmallFont, label1);
    }
    if (label2 != NULL) {
        w = Font_MeasureText(gSmallFont, label2);
        x = (DISPLAY_WIDTH - w) >> 1;
        Font_SetPos(gSmallFont, x, DISPLAY_ART_Y + 0x91);
        Font_DrawText(gSmallFont, label2);
    }
}

/* Dibuja la opción "Cancelar" centrada en la parte inferior */
void SaveMenu_DrawCancel(struct save_menu *self, u8 highlight)
{
    if (highlight)
        Font_SetPalette(gSmallFont, SaveMenu_IsBlinkOn(self) ? 1 : 2);
    else
        Font_SetPalette(gSmallFont, 0);

    Font_SetPos(gSmallFont,
                (DISPLAY_WIDTH - Font_MeasureText(gSmallFont, GetUiText(0x23))) >> 1,
                DISPLAY_ART_Y + 0x87);
    Font_DrawText(gSmallFont, GetUiText(0x23));
}

/* Dibuja un diálogo de confirmación Sí/No interactivo con el cursor */
void SaveMenu_DrawYesNoPrompt(struct save_menu *self, s32 value)
{
    Font_SetPalette(gSmallFont, 0);
    Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xa0 - Font_MeasureText(gSmallFont, GetUiText(value)),
                DISPLAY_ART_Y + 0x87);
    Font_DrawText(gSmallFont, GetUiText(value));

    Font_SetPalette(gSmallFont, ((self->flags >> SAVE_MENU_BLINK_BIT) & 1) ? 1 : 2);
    if (!self->cursor) {
        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xa8, DISPLAY_ART_Y + 0x87);
        Font_DrawText(gSmallFont, gMenuCursorText);
        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xb0, DISPLAY_ART_Y + 0x87);
        Font_DrawText(gSmallFont, GetUiText(0x29));
    } else {
        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xa8, DISPLAY_ART_Y + 0x91);
        Font_DrawText(gSmallFont, gMenuCursorText);
        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xb0, DISPLAY_ART_Y + 0x91);
        Font_DrawText(gSmallFont, GetUiText(0x2a));
    }

    Font_SetPalette(gSmallFont, 0);
    if (!self->cursor) {
        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xb0, DISPLAY_ART_Y + 0x91);
        Font_DrawText(gSmallFont, GetUiText(0x2a));
    } else {
        Font_SetPos(gSmallFont, DISPLAY_ART_X + 0xb0, DISPLAY_ART_Y + 0x87);
        Font_DrawText(gSmallFont, GetUiText(0x29));
    }
}

/* Dibuja el cursor de selección en una posición dada */
void SaveMenu_DrawCursor(struct save_menu *self, s32 x, s32 y)
{
    (void)self;
    Font_SetPalette(gSmallFont, SaveMenu_GetBlinkPalette(self));
    Font_SetPos(gSmallFont, x, y);
    Font_DrawText(gSmallFont, gMenuCursorText);
}

/* Envoltorio de conveniencia para dibujar avisos y preguntas */
void SaveMenu_DrawPrompt(struct save_menu *self, s32 promptTextId)
{
    SaveMenu_DrawYesNoPrompt(self, promptTextId);
}

/* Dibuja las estadísticas detalladas de una ranura (gemas, cristales, reliquias y porcentaje) */
void SaveMenu_DrawStatus(struct save_menu *self, s32 label1, s32 label2, s32 rowIdx, u8 isSelected)
{
    u8 buf[8];
    struct settings_row_stats *stats = &(&self->currentStats)[rowIdx];
    s32 x, y, i;
    s32 w;

    /* Icono de gemas y cantidad */
    x = label1 + 0x2b;
    y = label2 + 5;
    place_row_obj(self->rowObjA[rowIdx], x, y);
    x += 0xd;
    y = label2;
    itoa(stats->gems, buf, 10);
    SET_HIGHLIGHT(gSmallFont, isSelected);
    Font_SetPos(gSmallFont, x, y);
    Font_DrawText(gSmallFont, buf);

    /* Icono de cristales y cantidad */
    x = label1 + 7;
    y = label2 + 0x1e;
    place_row_obj(self->rowObjC[rowIdx], x, y);
    x += 9;
    y -= 7;
    itoa(stats->crystals, buf, 10);
    SET_HIGHLIGHT(gSmallFont, isSelected);
    Font_SetPos(gSmallFont, x, y);
    Font_DrawText(gSmallFont, buf);

    /* Icono de reliquias y cantidad */
    x = label1 + 0x2b;
    y = label2 + 0x1e;
    place_row_obj(self->rowObjB[rowIdx], x, y);
    x += 0xd;
    y -= 7;
    itoa(stats->relics, buf, 10);
    SET_HIGHLIGHT(gSmallFont, isSelected);
    Font_SetPos(gSmallFont, x, y);
    Font_DrawText(gSmallFont, buf);

    /* Porcentaje de completado formateado como "NN%" */
    itoa(stats->percent, buf, 10);
    i = 0;
    y = label2 - 2;
    for (; i < 7; i++) {
        if (buf[i] == 0) {
            buf[i] = '%';
            buf[i + 1] = 0;
            break;
        }
    }
    w = Font_MeasureText(gLargeFont, buf);
    SET_HIGHLIGHT(gLargeFont, isSelected);
    Font_SetPos(gLargeFont, label1 - w + 0x1f, y);
    Font_DrawText(gLargeFont, buf);
}

/* Alias de DrawStatus para compatibilidad estricta con decompilación */
void SaveMenu_DrawSlotStats(struct save_menu *self, s32 label1, s32 label2, s32 rowIdx, u8 flag)
{
    SaveMenu_DrawStatus(self, label1, label2, rowIdx, flag);
}

/* Dibuja la etiqueta centrada de una ranura vacía (glifo de ranura vacía 0x25) */
void SaveMenu_DrawEmptySlotLabel(struct save_menu *self, s32 x, s32 y, u8 highlight)
{
    s32 centerX = x + 0x1d;
    s32 textY = y + 0xc;

    if (highlight)
        Font_SetPalette(gSmallFont, SaveMenu_IsBlinkOn(self) ? 1 : 2);
    else
        Font_SetPalette(gSmallFont, 0);

    Font_SetPos(gSmallFont, centerX - Font_MeasureText(gSmallFont, GetUiText(0x25)) / 2, textY);
    Font_DrawText(gSmallFont, GetUiText(0x25));
}

#define DRAW_ROW(i, labelX, labelY) \
    if (SaveData_IsSlotEmpty(handle, (i))) { \
        SaveMenu_DrawEmptySlotLabel(self, (labelX), (labelY), selectedIndex == (i)); \
    } else { \
        SaveMenu_DrawStatus(self, (labelX), (labelY), (i) + 1, selectedIndex == (i)); \
    }

/* Dibuja las 4 ranuras de guardado en sus posiciones cuadrantes fijas */
void SaveMenu_DrawSlots(struct save_menu *self, struct save_data *handle, s32 selectedIndex)
{
    DRAW_ROW(0, DISPLAY_ART_X + 0x26, DISPLAY_ART_Y + 0x21);
    DRAW_ROW(1, DISPLAY_ART_X + 0x26, DISPLAY_ART_Y + 0x53);
    DRAW_ROW(2, DISPLAY_ART_X + 0x86, DISPLAY_ART_Y + 0x21);
    DRAW_ROW(3, DISPLAY_ART_X + 0x86, DISPLAY_ART_Y + 0x53);
}

/* Construye e inicializa un icono para la fila de estadísticas */
static inline void new_row_icon(struct sprite_obj **slot, u32 bank, u32 frame)
{
    struct sprite_obj *icon = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    *slot = icon;
    UiSprite_Init(icon);

    if (gSpriteBankSet != NULL && gSpriteBankSet->table != NULL) {
        icon->bank = &gSpriteBankSet->table->banks[bank];
    }
    icon->tag = (u8)frame;
    Sprite_ResetFrameTimer(icon);
    Sprite_ResetFrameIndex(icon);
    Sprite_SetAnimDone(icon, 0);

    u8 palSlot = PaletteCache_GetSlot(gPaletteCache, Sprite_GetAnimPaletteId(icon));
    icon->palette = palSlot & 0x0F;
    icon->affine = 0x80;
}

/* Configuración gráfica inicial de paletas, fuentes e iconos OAM */
void SaveMenu_InitIcons(struct save_menu *self)
{
    u16 (*pal)[16];
    struct sprite_obj **a, **b, **c;
    s32 i;

    OamBuffer_Reset(gOamBuffer);
    OamBuffer_HideUnused(gOamBuffer);
    FrameLimiter_WaitForVBlank();
    OamBuffer_Commit(gOamBuffer);

    PaletteCache_FreeUnlockedSlots(gPaletteCache);
    PaletteCache_ClaimSlot(gPaletteCache, 0);
    PaletteCache_ClaimSlot(gPaletteCache, 1);
    PaletteCache_ClaimSlot(gPaletteCache, 2);
    PaletteCache_ClaimSlot(gPaletteCache, 3);

    pal = (u16 (*)[16])gPaletteCache->slots;
    for (i = 0; i < 16; i++) {
        pal[0][i] = gSaveMenuPalette0[i];
        pal[1][i] = gSaveMenuPalette1[i];
        pal[2][i] = gSaveMenuPalette2[i];
        pal[3][i] = gSaveMenuPalette3[i];
    }

    Font_SetPalette(gSmallFont, 0);
    Font_SetPalette(gLargeFont, 0);
    gObjVramCursor->baseTile = 0;
    ObjVramCursor_Reset(gObjVramCursor);
    ObjVramCursor_Reset(gObjVramCursor);
    Font_SetTileBase(gSmallFont, 0);
    ObjVramCursor_Reserve(gObjVramCursor, gSmallFont->tileCount << 5);

    u32 v = gSmallFont->tileCount;
    Font_SetTileBase(gLargeFont, v);
    ObjVramCursor_Reserve(gObjVramCursor, gLargeFont->tileCount << 5);
    ObjVramCursor_Mark(gObjVramCursor);

    a = self->rowObjA;
    b = self->rowObjB;
    c = self->rowObjC;
    for (i = 0; i < 5; i++) {
        new_row_icon(&a[i], 32, 1);
        new_row_icon(&b[i], 33, 2);
        new_row_icon(&c[i], 37, 0);
    }

    if (self->rowObjA[0]) {
        self->rowObjA[0]->base.x = (DISPLAY_ART_X + 0x14) << 8;
        self->rowObjA[0]->base.y = (DISPLAY_ART_Y + 0x28) << 8;
    }
    if (self->rowObjB[0]) {
        self->rowObjB[0]->base.x = (DISPLAY_ART_X + 0x14) << 8;
        self->rowObjB[0]->base.y = (DISPLAY_ART_Y + 0x50) << 8;
    }
    if (self->rowObjB[1]) {
        self->rowObjB[1]->base.x = (DISPLAY_ART_X + 0x14) << 8;
        self->rowObjB[1]->base.y = (DISPLAY_ART_Y + 0x3c) << 8;
    }
    if (self->rowObjB[2]) {
        self->rowObjB[2]->base.x = (DISPLAY_ART_X + 0x14) << 8;
        self->rowObjB[2]->base.y = (DISPLAY_ART_Y + 0x4b) << 8;
    }
    if (self->rowObjC[0]) {
        self->rowObjC[0]->base.x = (DISPLAY_ART_X + 0x78) << 8;
        self->rowObjC[0]->base.y = (DISPLAY_ART_Y + 0x50) << 8;
    }
}

/* Configura el fondo celeste (gMenuSkyBg) en BG0 y el modo de vídeo */
void SaveMenu_LoadBg(struct save_menu *self)
{
    struct bg_setup buf;

    self->dispcnt.raw = 0;
    self->dispcnt.bits.objMap1D = 1;
    self->dispcnt.bits.mode = DISPCNT_MODE_1;
    self->dispcnt.bits.bg0 = 1;
    self->dispcnt.bits.bg1 = 0;
    self->dispcnt.bits.obj = 1;

    BgSetup_Init(&buf, 2, 0x1e, 1, 3);
    BgSetup_Load(&buf, &gMenuSkyBg);
    self->frame = 0;
    REG_BG0CNT = BgSetup_GetControl(&buf);
    *(vu32 *)REG_ADDR_BG0HOFS = 0;
}

/* Extrae estadísticas resumidas de un bloque de progreso empaquetado */
void SaveMenu_SummarizeProgress(struct settings_row_stats *dest, const void *progress)
{
    if (dest == NULL) return;
    if (progress == NULL) {
        dest->percent = 0;
        dest->gems = 0;
        dest->relics = 0;
        dest->lives = 4;
        dest->crystals = 0;
        return;
    }

    const struct save_slot *slot = (const struct save_slot *)progress;
    const u8 *p = slot->progress;

    dest->lives = (s8)p[0];

    s32 crystals = 0;
    s32 clearGems = 0;
    s32 relics = 0;
    s32 i;

    /* Niveles del 0 al 19 */
    for (i = 0; i < 20; i++) {
        const u8 *lvl = &p[4 + i * 4];
        u8 b = lvl[0];
        if (b & 1) crystals++;
        if (b & 2) clearGems++;
        if (b & 4) clearGems++;
        u16 time = *(const u16 *)lvl >> 3;
        if (time != 0) relics++;
    }

    /* Nivel final (índice 20) */
    const u8 *finale = &p[4 + 20 * 4];
    if (finale[0] & 2) clearGems++;
    if (finale[0] & 4) clearGems++;

    /* Gemas de colores según flags de progreso (offset 2) */
    u8 flags = p[2];
    s32 colorGems = 0;
    if (flags & (1 << 2)) colorGems++; /* ROJA */
    if (flags & (1 << 3)) colorGems++; /* VERDE */
    if (flags & (1 << 4)) colorGems++; /* AZUL */
    if (flags & (1 << 5)) colorGems++; /* AMARILLA */

    s32 totalGems = clearGems + colorGems;
    dest->gems = totalGems;
    dest->crystals = crystals;
    dest->relics = relics;

    /* Cálculo de porcentaje: cristales, gemas, reliquias y superpoderes sobre 72 */
    s32 powers = 0;
    if (flags & (1 << 6)) powers++; /* DOBLE SALTO */
    if (flags & (1 << 7)) powers++; /* SUPER PANZAZO */

    s32 totalProgress = crystals + totalGems + relics + powers;
    dest->percent = (totalProgress * 100) / 72;
    if (dest->percent > 100) dest->percent = 100;
}

/* Actualiza los resúmenes en caché de las 4 ranuras */
void SaveMenu_RefreshSlotSummaries(struct save_menu *self, struct save_data *handle)
{
    struct settings_row_stats *row;
    struct save_slot buf;
    s32 i;

    i = 0;
    row = &self->rowStats[0];
    do {
        if (!SaveData_IsSlotEmpty(handle, i)) {
            SaveData_ReadSlot(handle, i, &buf);
            SaveMenu_SummarizeProgress(row, &buf);
        }
        row++;
        i++;
    } while (i <= 3);
}

/* Carga los datos del cartucho; si es inválido o falla, lo reinicia */
void SaveMenu_LoadData(struct save_menu *self)
{
    if ((u32)(SaveData_Load(self->cartSave) - 1) <= 3) {
        SaveData_Reset(self->cartSave);
        SaveData_Store(self->cartSave);
    }
}

/* Dibuja el título de cabecera centrado en gLargeFont */
void SaveMenu_DrawTitle(struct save_menu *self, s32 labelIndex)
{
    (void)self;
    Font_SetPalette(gLargeFont, 0);
    Font_SetPos(gLargeFont,
                (DISPLAY_WIDTH - Font_MeasureText(gLargeFont, GetUiText(labelIndex))) >> 1,
                DISPLAY_ART_Y + 6);
    Font_DrawText(gLargeFont, GetUiText(labelIndex));
}

/* Proceso de intercambio de datos por cable Link */
s32 SaveMenu_LinkExchange(struct save_menu *self)
{
    struct save_transfer spinner;
    s32 result;

    SaveTransfer_Init(&spinner);
    SaveTransfer_SetRecord(&spinner, self->cartSave);
    SaveTransfer_Reset(&spinner);

    do {
        FrameLimiter_WaitForVBlank();
        KeyInput_Update();
        if ((u16)(gKeys.all & B_BUTTON)) {
            result = 3; /* Cancelado */
        } else {
            if (gLinkSessionReset) {
                gLinkSessionReset = 0;
                SaveTransfer_Reset(&spinner);
            }
            result = SaveTransfer_Poll(&spinner);
        }
    } while (result == 1);

    if (result == 0) {
        MemCopy32(self->linkSave, SaveTransfer_GetData(&spinner), SAVE_LINK_SIZE);
    }

    return result;
}

void SaveMenu_BeginLinkTransfer(struct save_menu *self)
{
    SaveData_Reset(self->linkSave);
}

void SaveMenu_EndLinkTransfer(struct save_menu *self)
{
    (void)self;
}

/* Rutinas específicas de dibujado por estado */
void SaveMenu_DrawConfirmDelete(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1d);
    SaveMenu_DrawSlots(self, self->cartSave, self->pendingSlot);
    SaveMenu_DrawYesNoPrompt(self, 0x26);
}

void SaveMenu_DrawDelete(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1d);
    SaveMenu_DrawSlots(self, self->cartSave, self->cursor);
    SaveMenu_DrawCancel(self, self->cursor == 4);
}

void SaveMenu_DrawOverwrite(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1e);
    SaveMenu_DrawSlots(self, self->cartSave, self->pendingSlot);
    SaveMenu_DrawYesNoPrompt(self, 0x27);
}

void SaveMenu_DrawSave(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1e);
    SaveMenu_DrawSlots(self, self->cartSave, self->cursor);
    SaveMenu_DrawCancel(self, self->cursor == 4);
}

void SaveMenu_DrawMessage(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1c);
    SaveMenu_DrawMessageLines(self, self->messageLine1, self->messageLine2);
}

void SaveMenu_DrawLoadLink(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1c);
    SaveMenu_DrawSlots(self, self->linkSave, self->cursor);
    SaveMenu_DrawCancel(self, self->cursor == 4);
}

void SaveMenu_DrawLoad(struct save_menu *self)
{
    SaveMenu_DrawTitle(self, 0x1b);
    SaveMenu_DrawSlots(self, self->cartSave, self->cursor);
    SaveMenu_DrawCancel(self, self->cursor == 4);
}

/* Dibuja las opciones principales en pantalla inicial */
void SaveMenu_DrawMain(struct save_menu *self)
{
    screen_y_t y = DISPLAY_ART_Y + 0x64;
    s32 i;

    for (i = 0; i <= 4; i++) {
        s32 label = gSaveMenuOptions[i];
        screen_w_t w;

        if (i == self->cursor)
            Font_SetPalette(gSmallFont, SaveMenu_GetBlinkPalette(self));
        else
            Font_SetPalette(gSmallFont, 0);

        w = Font_MeasureText(gSmallFont, GetUiText(label));
        Font_SetPos(gSmallFont, (DISPLAY_WIDTH - w) >> 1, y);
        Font_DrawText(gSmallFont, GetUiText(label));
        y += 0xa;
    }

    SaveMenu_DrawStatus(self, DISPLAY_ART_X + 0x5a, DISPLAY_ART_Y + 0x21, 0, 0);
}

/* Despachador principal de dibujado */
void SaveMenu_Draw(struct save_menu *self)
{
    OamBuffer_Reset(gOamBuffer);
    ObjVramCursor_Rewind(gObjVramCursor);

    if (self->state <= SAVE_MENU_STATE_UNK10) {
        switch (self->state) {
        case SAVE_MENU_STATE_MAIN:
            SaveMenu_DrawMain(self);
            break;
        case SAVE_MENU_STATE_LOAD:
            SaveMenu_DrawLoad(self);
            break;
        case SAVE_MENU_STATE_LOAD_LINK:
            SaveMenu_DrawLoadLink(self);
            break;
        case SAVE_MENU_STATE_LINK_TRANSFER:
        case SAVE_MENU_STATE_MESSAGE:
            SaveMenu_DrawMessage(self);
            break;
        case SAVE_MENU_STATE_SAVE:
            SaveMenu_DrawSave(self);
            break;
        case SAVE_MENU_STATE_DELETE:
            SaveMenu_DrawDelete(self);
            break;
        case SAVE_MENU_STATE_CONFIRM_OVERWRITE:
            SaveMenu_DrawOverwrite(self);
            break;
        case SAVE_MENU_STATE_CONFIRM_DELETE:
            SaveMenu_DrawConfirmDelete(self);
            break;
        case SAVE_MENU_STATE_UNK8:
        case SAVE_MENU_STATE_UNK10:
        default:
            break;
        }
    }

    OamBuffer_HideUnused(gOamBuffer);
}

/* Borra una ranura de guardado con respaldo en caso de error de escritura */
void SaveMenu_DeleteSlot(struct save_menu *self, s32 row)
{
    struct save_slot buf;

    SaveData_ReadSlot(self->cartSave, row, &buf);
    SaveData_EraseSlot(self->cartSave, row);
    if (SaveData_Store(self->cartSave) != 0) {
        SaveData_WriteSlot(self->cartSave, row, &buf);
    }
}
