#include "core.h"
#include "engine/sys/system.h"
#include "engine/sys/irq.h"

/* Subsistema de Interrupciones (IRQ) y Sincronización de Pantalla (VBlank)
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x08000638: Irq_ClearHandler
 *   - 0x08000694: Irq_SetHandler
 *   - 0x08000794: Irq_RemoveVBlankCallback
 *   - 0x080007A4: Irq_AddVBlankCallback
 *   - 0x080007CC: FrameLimiter_WaitForVBlank
 *   - 0x0805AFD8: VBlankIntrWait (SWI 0x05)
 */

struct vblank_callbacks {
    irq_handler_t funcs[8];
};

extern irq_handler_t gIrqTable[14];
extern irq_handler_t gIrqPrevTable[14];
extern struct vblank_callbacks gVblankCallbacks;
extern u32 gVBlankCounter;
extern u32 gFrameLimiterTarget;
extern u32 gFrameLimiterInterval;
extern u8 gFrameLimiterEnabled;

/* Apunta un vector de interrupción al manejador vacío por defecto */
void Irq_ClearHandler(s32 interruptIndex)
{
    gIrqTable[interruptIndex] = Irq_EmptyHandler;
}

/* Configura o restaura un manejador de interrupción en la tabla y en REG_IE */
void Irq_SetHandler(s32 interruptIndex, irq_handler_t fn)
{
    gIrqPrevTable[interruptIndex] = gIrqTable[interruptIndex];

    if (fn == NULL) {
        gIrqTable[interruptIndex] = Irq_EmptyHandler;
        u16 previousIME = REG_IME;
        REG_IME = 0;
        REG_IE &= ~(1 << interruptIndex);
        REG_IME = previousIME;
    } else {
        gIrqTable[interruptIndex] = fn;
        REG_IE |= (1 << interruptIndex);
    }
}

/* Manejador de interrupción vacío */
void Irq_EmptyHandler(void)
{
}

/* Libera el slot de callback de VBlank indicado */
void Irq_RemoveVBlankCallback(s32 index)
{
    gVblankCallbacks.funcs[index] = NULL;
}

/* Registra un callback a ejecutar durante el VBlank en el primer slot libre */
s32 Irq_AddVBlankCallback(irq_handler_t fn)
{
    for (s32 i = 0; i < 8; i++) {
        if (gVblankCallbacks.funcs[i] == NULL) {
            gVblankCallbacks.funcs[i] = fn;
            return i;
        }
    }
    return -1;
}

/* Sincroniza la CPU con el refresco de pantalla esperando a la interrupción VBlank */
void FrameLimiter_WaitForVBlank(void)
{
    if (gFrameLimiterEnabled == 0) {
        VBlankIntrWait();
    } else {
        while (gVBlankCounter < gFrameLimiterTarget) {
            VBlankIntrWait();
        }
        gFrameLimiterTarget += gFrameLimiterInterval;
    }
}
