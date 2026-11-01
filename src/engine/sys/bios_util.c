#include "core.h"
#include "engine/sys/system.h"

/* Utilidades de interacción con la BIOS de Game Boy Advance.
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x0805AFAC: CpuSet (SWI 0x0B)
 *   - 0x08000224: MemCopy32
 */

/* Copia rápida de bloques de memoria alineados a 32 bits usando CpuSet */
void *MemCopy32(void *dst, const void *src, u32 byteCount)
{
    CpuSet(src, dst, ((byteCount << 9) >> 11) | CPU_SET_32BIT);
    return dst;
}
