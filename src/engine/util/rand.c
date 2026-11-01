#include "core.h"
#include "engine/util/util.h"

/* Generador de números pseudo-aleatorios (LCG) del motor de Vicarious Visions
 * Utiliza el multiplicador 0x41C64E6D y el incremento 0x3039 (12345 en decimal).
 * Verificado y mapeado en Ghidra:
 *   - 0x08000174: rand()
 *   - 0x08000188: RandRange()
 */

extern u32 gRandSeed;

/* Inicializa la semilla del generador aleatorio */
void srand(u32 seed)
{
    gRandSeed = seed;
}

/* Avanza el RNG y devuelve el valor raw de 16 bits */
u16 rand(void)
{
    gRandSeed = gRandSeed * 0x41C64E6D + 0x3039;
    return (u16)(gRandSeed >> 4);
}

/* Avanza el RNG y devuelve un número en el rango [0, max) */
u16 RandRange(s32 max)
{
    gRandSeed = gRandSeed * 0x41C64E6D + 0x3039;
    return (u16)((u16)(gRandSeed >> 4) % max);
}
