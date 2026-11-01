#include "core.h"
#include "engine/text/text.h"

/* Módulo de Cajas de Texto y Diálogos
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x08001230: GetWordLength
 *   - 0x08001254: DrawWrappedTextInBox
 *   - 0x08000F50: DrawWrappedText
 */

extern s32 __divsi3(s32 a, s32 b);
extern s32 DrawWrappedText(const u8 *text, void *font, struct aabb *box, s32 limit, s32 mode);

/* Devuelve la longitud de la siguiente palabra hasta el primer espacio o fin de cadena */
s32 GetWordLength(const u8 *s)
{
    s32 len = 0;
    u8 c = *s;

    if (c == 0) {
        return 0;
    }

    len = 1;
    if (c == ' ') {
        return 1;
    }

    for (;;) {
        s++;
        c = *s;
        if (c == 0) {
            return len;
        }
        len++;
        if (c == ' ') {
            return len;
        }
    }
}

/* Renderiza un texto encuadrado dentro de una caja de diálogo rectangular */
s32 DrawWrappedTextInBox(const u8 *text, void *font, struct aabb *box, s32 mode)
{
    // Establecer el margen izquierdo de la fuente al inicio de la caja
    *(s32 *)((u8 *)font + 0x11C) = box->x;

    // Calcular el número máximo de líneas: box->h / font->lineHeight
    s32 lineHeight = *(s32 *)((u8 *)font + 0x120);
    s32 maxLines = __divsi3(box->h, lineHeight);

    return DrawWrappedText(text, font, box, maxLines, mode);
}
