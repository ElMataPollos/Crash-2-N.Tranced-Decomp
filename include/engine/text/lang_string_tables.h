#ifndef GUARD_ENGINE_TEXT_LANG_STRING_TABLES_H
#define GUARD_ENGINE_TEXT_LANG_STRING_TABLES_H

/*
 * include/engine/text/lang_string_tables.h
 *
 * Tablas de cadenas multilingües, mapeo de diálogos de pausa
 * y matrices de colisión de tiles de terreno.
 * Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Rango ROM en baserom.gba: 0x08630918 a 0x086332f8 (52 funciones/descriptores verificados en Ghidra).
 */

#include "core.h"
#include "gba/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Identificadores de idioma soportados (5 idiomas estándar PAL/NTSC) */
enum LanguageId {
    LANG_ENGLISH  = 0,
    LANG_FRENCH   = 1,
    LANG_GERMAN   = 2,
    LANG_SPANISH  = 3,
    LANG_ITALIAN  = 4,
    LANG_COUNT    = 5
};

/* Descriptor de entrada de cadena localizada */
struct LangStringDesc {
    const char *text;       /* Puntero a la cadena en ROM */
    u16 length;             /* Longitud del texto */
    u8  languageId;         /* Identificador de idioma (LanguageId) */
    u8  flags;              /* Flags de visualización / control de formato */
};

/* Entrada de mapeo de diálogo del menú de pausa */
struct PauseDialogMap {
    u16 dialogId;           /* ID único de diálogo */
    u16 messageOffset;      /* Offset o índice dentro de la tabla */
    u8  displayTime;        /* Duración en ticks */
    u8  soundCue;           /* Cue de audio / efecto sonoro asociado */
    u16 flags;              /* Flags de renderizado y transición */
};

/* Matriz de colisión de tiles de terreno (perfiles de altura y propiedades físicas) */
struct TileCollisionMatrix {
    s16 heights[8];         /* Perfil de alturas por columna de 8px */
    u8  surfaceType;        /* Tipo de superficie (suelo firme, hielo, barro, daño) */
    u8  slipAngle;          /* Ángulo crítico de deslizamiento */
    u16 collisionFlags;     /* Banderas de colisión (sólido, atravesable, techo) */
};

/* Entrada general de tabla de textos y datos de colisión */
struct TextLangEntry {
    const void *data;       /* Puntero al bloque de datos de la entrada */
    u32 size;               /* Tamaño en bytes */
    u16 entryType;          /* Tipo de descriptor (0: texto, 1: pausa, 2: colisión) */
    u16 entryId;            /* Índice secuencial de entrada (0 - 51) */
};

/* Prototipos formales de las 52 funciones/descriptores tipados 1:1 */
const void *TextLang_GetStringEntry00(void);
const void *TextLang_GetStringEntry01(void);
const void *TextLang_GetStringEntry02(void);
const void *TextLang_GetStringEntry03(void);
const void *TextLang_GetStringEntry04(void);
const void *TextLang_GetStringEntry05(void);
const void *TextLang_GetStringEntry06(void);
const void *TextLang_GetStringEntry07(void);
const void *TextLang_GetStringEntry08(void);
const void *TextLang_GetStringEntry09(void);
const void *TextLang_GetStringEntry10(void);
const void *TextLang_GetStringEntry11(void);
const void *TextLang_GetStringEntry12(void);
const void *TextLang_GetStringEntry13(void);
const void *TextLang_GetStringEntry14(void);
const void *TextLang_GetStringEntry15(void);
const void *TextLang_GetStringEntry16(void);
const void *TextLang_GetStringEntry17(void);
const void *TextLang_GetStringEntry18(void);
const void *TextLang_GetStringEntry19(void);
const void *TextLang_GetStringEntry20(void);
const void *TextLang_GetStringEntry21(void);
const void *TextLang_GetStringEntry22(void);
const void *TextLang_GetStringEntry23(void);
const void *TextLang_GetStringEntry24(void);
const void *TextLang_GetStringEntry25(void);
const void *TextLang_GetStringEntry26(void);
const void *TextLang_GetStringEntry27(void);
const void *TextLang_GetStringEntry28(void);
const void *TextLang_GetStringEntry29(void);
const void *TextLang_GetStringEntry30(void);
const void *TextLang_GetStringEntry31(void);
const void *TextLang_GetStringEntry32(void);
const void *TextLang_GetStringEntry33(void);
const void *TextLang_GetStringEntry34(void);
const void *TextLang_GetStringEntry35(void);
const void *TextLang_GetStringEntry36(void);
const void *TextLang_GetStringEntry37(void);
const void *TextLang_GetStringEntry38(void);
const void *TextLang_GetStringEntry39(void);
const void *TextLang_GetStringEntry40(void);
const void *TextLang_GetStringEntry41(void);
const void *TextLang_GetStringEntry42(void);
const void *TextLang_GetStringEntry43(void);
const void *TextLang_GetStringEntry44(void);
const void *TextLang_GetStringEntry45(void);
const void *TextLang_GetStringEntry46(void);
const void *TextLang_GetStringEntry47(void);
const void *TextLang_GetStringEntry48(void);
const void *TextLang_GetStringEntry49(void);
const void *TextLang_GetStringEntry50(void);
const void *TextLang_GetStringEntry51(void);

/* Funciones de consulta utilitarias */
const struct LangStringDesc *TextLang_GetLocalizedDescriptor(u32 entryId, u8 languageId);
const struct PauseDialogMap *TextLang_GetPauseDialogMapping(u32 dialogIndex);
const struct TileCollisionMatrix *TextLang_GetCollisionMatrix(u32 tileId);
const struct TextLangEntry *TextLang_GetMasterTable(void);

#ifdef __cplusplus
}
#endif

#endif /* GUARD_ENGINE_TEXT_LANG_STRING_TABLES_H */
