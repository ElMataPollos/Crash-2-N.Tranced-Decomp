#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/sys/display.h"

/* Subsistema de Control de Visualización y Registros de Pantalla (Display)
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x08001568: Display_SetMode
 *   - 0x08001624: Display_ShowBg0
 *   - 0x08001658: Display_CommitDispcnt
 *   - 0x08001668: Display_CommitBlendRegs
 */

extern union dispcnt gDispcnt;
extern struct blend_regs gBlendRegs;

/* Configura el modo de pantalla (0-5) en los 3 bits inferiores de DISPCNT */
void Display_SetMode(s32 val)
{
    gDispcnt.bits.mode = val;
}

/* Oculta la capa de fondo BG3 */
void Display_HideBg3(void)
{
    gDispcnt.bits.bg3 = 0;
}

/* Oculta la capa de fondo BG2 */
void Display_HideBg2(void)
{
    gDispcnt.bits.bg2 = 0;
}

/* Oculta la capa de fondo BG1 */
void Display_HideBg1(void)
{
    gDispcnt.bits.bg1 = 0;
}

/* Oculta la capa de fondo BG0 */
void Display_HideBg0(void)
{
    gDispcnt.bits.bg0 = 0;
}

/* Oculta los sprites (capa OBJ) */
void Display_HideObj(void)
{
    gDispcnt.bits.obj = 0;
}

/* Muestra la capa de fondo BG3 */
void Display_ShowBg3(void)
{
    gDispcnt.bits.bg3 = 1;
}

/* Muestra la capa de fondo BG2 */
void Display_ShowBg2(void)
{
    gDispcnt.bits.bg2 = 1;
}

/* Muestra la capa de fondo BG1 */
void Display_ShowBg1(void)
{
    gDispcnt.bits.bg1 = 1;
}

/* Muestra la capa de fondo BG0 */
void Display_ShowBg0(void)
{
    gDispcnt.bits.bg0 = 1;
}

/* Muestra los sprites (capa OBJ) */
void Display_ShowObj(void)
{
    gDispcnt.bits.obj = 1;
}

/* Configura el mapeo de memoria de baldosas de objetos a 2D */
void Display_SetObjMapping2D(void)
{
    gDispcnt.bits.objMap1D = 0;
}

/* Configura el mapeo de memoria de baldosas de objetos a 1D */
void Display_SetObjMapping1D(void)
{
    gDispcnt.bits.objMap1D = 1;
}

/* Vuelca la sombra de DISPCNT al registro de hardware REG_DISPCNT */
void Display_CommitDispcnt(void)
{
    *(vu16 *)REG_ADDR_DISPCNT = gDispcnt.raw;
}

/* Vuelca la sombra de blendRegs a los registros REG_BLDCNT, REG_BLDALPHA y REG_BLDY */
void Display_CommitBlendRegs(void)
{
    u32 bldy;

    *(vu32 *)REG_ADDR_BLDCNT = gBlendRegs.blend.raw;
    bldy = gBlendRegs.bldy;
    REG_BLDY = (bldy << 27) >> 27;
}
