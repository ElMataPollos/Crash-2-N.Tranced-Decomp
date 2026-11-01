#include "core.h"
#include "engine/sys/system.h"

/* Subsistema de Entrada de Botones y Cruceta (Keypad Input) de GBA
 * Funciones verificadas y mapeadas en Ghidra:
 *   - 0x0800088C: KeyInput_GetDpadDirection
 *   - 0x080008DC: KeyInput_Update
 */

struct key_input {
    u16 held;
    u16 pressed;
};

extern struct key_input gKeys;
extern const u8 gDpadDirectionTable[16];

/* Traduce las pulsaciones de la cruceta a una dirección (0-8) mediante la tabla de lookup */
u8 KeyInput_GetDpadDirection(void)
{
    u8 idx = 0;

    if (gKeys.held & DPAD_RIGHT)
        idx |= KEY_DIR_INDEX_RIGHT;
    if (gKeys.held & DPAD_LEFT)
        idx |= KEY_DIR_INDEX_LEFT;
    if (gKeys.held & DPAD_DOWN)
        idx |= KEY_DIR_INDEX_DOWN;
    if (gKeys.held & DPAD_UP)
        idx |= KEY_DIR_INDEX_UP;

    return gDpadDirectionTable[idx];
}

/* Lee el registro de hardware REG_KEYINPUT (inversión a lógica positiva),
 * detecta botones recién presionados y comprueba el combo de reinicio suave (A+B+Select+Start).
 */
s32 KeyInput_Update(void)
{
    u16 keys = ~REG_KEYINPUT;
    s32 combo = 0xF;

    gKeys.pressed = keys & ~gKeys.held;
    gKeys.held = keys;

    if ((keys & combo) == combo) {
        return 1; // Soft Reset detectado
    }

    return 0;
}

/* Limpia el estado de botones guardados */
void KeyInput_ClearKeys(void)
{
    gKeys.held = 0;
    gKeys.pressed = 0;
}
