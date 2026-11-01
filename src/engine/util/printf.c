#include "core.h"
#include <stdarg.h>
#include "engine/util/util.h"

/* Formateador de Cadenas del Motor (vsprintf, sprintf)
 * Verificado en baserom.gba (0x08000A84):
 *   - Soporta especificadores %s, %c, %d, %x, %X y anchos con relleno (%05d, %5d)
 */

void vsprintf(u8 *dest, u8 *fmt, u32 *args)
{
    u8 c;

    for (;;) {
        c = *fmt;
        fmt++;
        if (c == 0) {
            break;
        }
        if (c != '%') {
            *dest = c;
            dest++;
            continue;
        }
        c = *fmt;
        fmt++;
        switch (c) {
        case '0':
            {
                s32 charsConsumed;
                dest = FormatPaddedNumber(dest, fmt, (s32 *)args, '0', &charsConsumed);
                fmt += charsConsumed;
                args++;
                break;
            }
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            {
                s32 charsConsumed;
                dest = FormatPaddedNumber(dest, fmt - 1, (s32 *)args, ' ', &charsConsumed);
                fmt += charsConsumed;
                args++;
                break;
            }
        case 's':
            {
                u8 *s = (u8 *)*args;
                args++;
                while (*s != 0) {
                    *dest = *s;
                    s++;
                    dest++;
                }
                break;
            }
        case 'c':
            *dest = *(u8 *)args;
            dest++;
            args++;
            break;
        case 'd':
            dest += itoa(*(s32 *)args, dest, 10);
            args++;
            break;
        case 'x':
        case 'X':
            dest += itoa(*(s32 *)args, dest, 0x10);
            args++;
            break;
        case '%':
        default:
            *dest = c;
            dest++;
            break;
        }
    }
    *dest = 0;
}

void sprintf(u8 *dest, u8 *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vsprintf(dest, fmt, (u32 *)args);
    va_end(args);
}
