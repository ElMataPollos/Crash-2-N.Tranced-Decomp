#include "core.h"
#include "engine/sys/system.h"

/* Cargador y Descompresor Universal de Recursos Gráficos
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x080011B0: LoadTaggedAsset
 *   - 0x0805AFC0: LZ77UnCompVram
 *   - 0x0805AFCC: RLUnCompVram
 */

extern void LZ77UnCompVram(const void *src);
extern void RLUnCompVram(const void *src);

/* Descomprime o transfiere por DMA un asset gráfico según su tipo en la cabecera */
void LoadTaggedAsset(const void *asset, void *dest)
{
    u32 header = *(const u32 *)asset;
    u32 type = (header << 24) >> 28;

    switch (type) {
    case ASSET_TYPE_RAW:
        DmaCopy32(3, (const u8 *)asset + 4, dest, (*(const u32 *)asset >> 8) - 4);
        break;
    case ASSET_TYPE_LZ77:
        LZ77UnCompVram(asset);
        break;
    case ASSET_TYPE_RL:
        RLUnCompVram(asset);
        break;
    }
}
