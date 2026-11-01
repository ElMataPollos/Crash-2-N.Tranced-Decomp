#include "core.h"
#include "engine/sys/system.h"
#include "engine/sys/irq.h"
#include "engine/sys/memory.h"

/* Punto de Entrada Principal del Motor (AgbMain)
 * Verificado en baserom.gba (0x08000284):
 *   - Configura estados de espera del cartucho (REG_WAITCNT)
 *   - Configura registros de mezcla por defecto hacia negro (REG_BLDCNT / REG_BLDY)
 *   - Inicializa el heap de memoria y la tabla de interrupciones IRQ
 *   - Ejecuta el bucle principal del juego (MainLoop)
 */

extern s32 mem_heap_init(u32 stackSize);
extern void mem_heap_shutdown(void);
extern s32 Irq_Setup(void);
extern void Irq_EnableVBlankHandler(void);
extern void Irq_Disable(void);
extern s32 MainLoop(void);

s32 AgbMain(void)
{
    REG_WAITCNT = WAITCNT_WS0_N_3 | WAITCNT_WS0_S_1 | WAITCNT_PREFETCH_ENABLE;
    *(vu32 *)REG_ADDR_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0x10;
    REG_DISPCNT = DISPCNT_MODE_0;

    if (mem_heap_init(0x400) != 0 || Irq_Setup() != 0) {
        return -1;
    }

    Irq_EnableVBlankHandler();

    if (MainLoop() != 0) {
        return -1;
    }

    Irq_Disable();
    mem_heap_shutdown();

    return 0;
}
