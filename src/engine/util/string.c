#include "core.h"
#include "engine/util/util.h"

/* Rutinas de Manipulación de Cadenas de Caracteres (FindSubstring, CountNonSpaceChars, strcat, strncpy, CopyString, StringLength)
 */

static inline u32 ToLower(u32 c)
{
    u32 r = (u8)(c - 'A');

    if (r <= 25)
        r = c + 0x20;
    else
        r = c;
    return (u8)r;
}

u8 *FindSubstring(u8 *str, u8 *pattern, s32 caseInsensitive)
{
    u8 *needle = pattern;
    u8 *haystack = str;
    u32 first = *needle++;
    u32 a;
    u32 b;
    u8 *h;
    u8 *n;

    if (first == 0)
        return 0;
    if (caseInsensitive != 0)
        first = ToLower(first);
    for (;;) {
        a = *haystack++;
        if (caseInsensitive != 0)
            a = ToLower(a);
        if (a != first) {
            if (a == 0)
                return 0;
        } else {
            h = haystack;
            n = needle;
            do {
                a = *n++;
                if (a == 0)
                    goto found;
                b = *h++;
                if (caseInsensitive != 0) {
                    a = ToLower(a);
                    b = ToLower(b);
                }
            } while (a == b);
        }
    }
found:
    return haystack - 1;
}

s32 CountNonSpaceChars(u8 *s)
{
    s32 count = 0;
    u8 c;

    while ((c = *s) != 0) {
        s++;
        if (c != ' ') {
            count++;
        }
    }
    return count;
}

void strcat(u8 *dst, u8 *src)
{
    s32 i = 0;

    if (dst[i] != 0) {
        do {
            i++;
        } while (dst[i] != 0);
    }

    u8 *q = dst + i;

    while (*src != 0) {
        *q = *src;
        src++;
        q++;
    }
    *q = 0;
}

void strncpy(u8 *dst, u8 *src, s32 n)
{
    u8 c = *src;
    if (c != 0) {
        n--;
        if (n != -1) {
            do {
                *dst = c;
                src++;
                dst++;
                c = *src;
                if (c == 0) {
                    break;
                }
                n--;
            } while (n != -1);
        }
    }
    if (n != 0) {
        *dst = 0;
    }
}

void CopyString(u8 *dst, u8 *src)
{
    u8 *p = dst;
    u8 c;
    while ((c = *src) != 0) {
        *p = c;
        src++;
        p++;
    }
    *p = 0;
}

s32 StringLength(u8 *s)
{
    u8 *p = s;
    s32 i = 0;
    if (p[i] != 0) {
        do {
            i++;
        } while (p[i] != 0);
    }
    return i;
}
