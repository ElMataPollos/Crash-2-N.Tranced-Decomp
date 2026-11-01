#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/util/util.h"
#include "engine/sys/system.h"

/* Renderizador de Pantallas Bitmap / Escenas a Pantalla Completa (ShowBitmapScreen)
 * Verificado en baserom.gba (0x08000920):
 *   - Configura BG2 como fondo afín de 256 colores con matriz de escalado inverso
 *   - Transfiere la paleta por DMA3 y descomprime el asset etiquetado en VRAM
 */

extern void LoadTaggedAsset(const void *asset, void *dest);

void ShowBitmapScreen(void *asset, void *palette)
{
    u16 rawA;
    s32 zero;
    s32 shiftedD;
    u16 rawD;
    s32 xLow, yLow;

    REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(3) | BGCNT_256COLOR | BGCNT_SCREENBASE(8);
    REG_DISPCNT = DISPCNT_MODE_4 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;

    rawA = FixedInverse16(0x100);
    zero = 0;
    shiftedD = FixedInverse16(0x100) << 16;
    xLow = DISPLAY_ART_CENTER_X * 0xFF - (s16)rawA * DISPLAY_CENTER_X;
    yLow = DISPLAY_ART_CENTER_Y * 0xFF;
    rawD = (u16)((u32)shiftedD >> 16);
    yLow -= (s16)(shiftedD >> 16) * DISPLAY_CENTER_Y;

    REG_BG2PA = rawA;
    REG_BG2PB = zero;
    REG_BG2PC = zero;
    REG_BG2PD = rawD;
    REG_BG2X_L = xLow;
    REG_BG2X_H = (xLow & 0x0FFF0000) >> 16;
    REG_BG2Y_L = yLow;
    REG_BG2Y_H = (yLow & 0x0FFF0000) >> 16;

    DmaCopy16(3, palette, (void *)PLTT, BG_PLTT_SIZE);

    LoadTaggedAsset(asset, (void *)VRAM);
}
