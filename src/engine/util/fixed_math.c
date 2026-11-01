#include "core.h"
#include "engine/util/util.h"
#include "engine/util/math_util.h"

/* Biblioteca de Matemáticas en Punto Fijo (24.8 y 8.8) de Vicarious Visions.
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x08000A30: FixedMul
 *   - 0x08000A44: FixedInverse16
 *   - 0x08000A60: FixedDiv16
 *   - 0x080479A4: __divsi3 (libgcc)
 */

extern s32 __divsi3(s32 a, s32 b);

/* Multiplicación en formato punto fijo 24.8:
 * Descarta la parte fraccionaria del operando mayor antes de multiplicar
 * para evitar el desbordamiento (overflow) de 32 bits.
 */
s32 FixedMul(s32 a, s32 b)
{
    if (a > b) {
        a = Q8_TO_INT(a);
    } else {
        b = Q8_TO_INT(b);
    }
    return a * b;
}

/* Inversa en punto fijo 8.8: 1.0 / denominator */
s32 FixedInverse16(s32 denominator)
{
    return (s16)__divsi3(0x10000, (s16)denominator);
}

/* División en punto fijo 8.8: (numerator << 8) / denominator */
s32 FixedDiv16(s32 numerator, s32 denominator)
{
    return (s16)__divsi3((s16)numerator << 8, (s16)denominator);
}

/* Multiplicación en punto fijo 8.8: (lhs * rhs) >> 8 */
s32 FixedMul16(s32 lhs, s32 rhs)
{
    s32 a = (s16)lhs;
    s32 b = (s16)rhs;
    a = a * b;
    a = (a << 8) >> 16;
    return a;
}

/* División en punto fijo 24.8: (numerator << 8) / denominator */
s32 FixedDiv(s32 numerator, s32 denominator)
{
    return __divsi3(numerator << 8, denominator);
}

/* Distancia al cuadrado entre (x1, y1) y (x2, y2) en coordenadas 24.8 */
s32 FixedDistSq(s32 x1, s32 x2, s32 y1, s32 y2)
{
    s32 dx = Q8_TO_INT(x1 - x2);
    s32 dxSq = dx * dx;
    s32 dy = Q8_TO_INT(y1 - y2);
    s32 dySq = dy * dy;
    return INT_TO_Q8(dxSq + dySq);
}

/* Distancia Euclidiana entre (x1, y1) y (x2, y2) en coordenadas 24.8 */
u32 FixedDist(s32 x1, s32 x2, s32 y1, s32 y2)
{
    s32 dx = Q8_TO_INT(x1 - x2);
    s32 dxSq = dx * dx;
    s32 dy = Q8_TO_INT(y1 - y2);
    s32 dySq = dy * dy;
    return INT_TO_Q8((u16)Sqrt(dxSq + dySq));
}
