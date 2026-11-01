#include "core.h"
#include "engine/util/util.h"
#include "engine/sys/system.h"

/* Formateo de Enteros y Relleno Numérico (itoa, FormatPaddedNumber)
 * Convierte enteros de 32 bits a base decimal/hexadecimal e inserta padding para vsprintf.
 */

extern s32 DivMod(s32 numerator, s32 denominator, s32 *remainderPtr);

s32 itoa(s32 value, u8 *buffer, s32 base)
{
    s32 len;
    s32 negative;
    s32 rem;
    s32 temp;
    s32 i;
    s32 j;
    s32 k;

    len = 0;
    negative = 0;
    if (value < 0) {
        negative = 1;
        value = -value;
    }
    if (base == 16) {
        do {
            rem = value & 0xF;
            temp = value;
            if (value < 0) {
                temp += 0xF;
            }
            value = temp >> 4;
            if (rem > 9) {
                rem = rem + 0x37;
            } else {
                rem = rem + 0x30;
            }
            buffer[len] = rem;
            len++;
        } while (value > 0);
    } else {
        s32 rem2;
        do {
            value = DivMod(value, base, &rem2);
            rem2 += 0x30;
            buffer[len] = rem2;
            len++;
        } while (value > 0);
    }
    if (negative) {
        buffer[len] = '-';
        len++;
    }
    buffer[len] = 0;

    i = 0;
    while (buffer[i] != 0)
        i++;
    j = i - 1;
    k = 0;
    while (k < j) {
        u8 *p1 = &buffer[k];
        u8 tmp = *p1;
        u8 *p2 = &buffer[j];
        *p1 = *p2;
        *p2 = tmp;
        k++;
        j--;
    }
    return len;
}

static inline void InlineCopyString(u8 *dst, u8 *src)
{
    u8 c;
    while ((c = *src) != 0) {
        *dst = c;
        src++;
        dst++;
    }
    *dst = 0;
}

static inline s32 InlineStringLength(u8 *s)
{
    s32 i = 0;
    while (s[i] != 0)
        i++;
    return i;
}

u8 *FormatPaddedNumber(u8 *dest, u8 *fmt, s32 *valuePtr, u8 padChar, s32 *charsConsumedPtr)
{
    u8 buf[0x20];
    u8 *start = fmt;
    u8 c = *fmt++;
    s32 width = c - '0';
    s32 consumed;

    for (;;) {
        c = *fmt++;
        if ((u8)(c - '0') > 9)
            break;
        width = width * 10 + c;
    }

    switch (c) {
    case 'd':
        width -= itoa(*valuePtr, buf, 10);
        break;
    case 'x':
    case 'X':
        width -= itoa(*valuePtr, buf, 16);
        break;
    }
    width--;

    s32 negOne = -1;

    consumed = fmt - start;
    while (width != negOne) {
        *dest++ = padChar;
        width--;
    }
    *dest = 0;
    InlineCopyString(dest, buf);
    dest += InlineStringLength(dest);
    *charsConsumedPtr = consumed;
    return dest;
}
