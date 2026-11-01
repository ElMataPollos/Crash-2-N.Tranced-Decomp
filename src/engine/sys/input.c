#include "core.h"
#include "engine/sys/system.h"
#include "engine/sys/irq.h"

/* Espera Sincronizada de Entrada de Usuario (WaitForKeyPress)
 * Verificado en baserom.gba (0x08001138):
 *   - Sincroniza cada sondeo con FrameLimiter_WaitForVBlank y KeyInput_Update
 *   - Retorna 0 si se pulsa cancelar (START_BUTTON) o 1 al confirmar (A_BUTTON) / agotar frames
 */

struct key_input_state {
    u16 held;
    u16 pressed;
};

extern struct key_input_state gKeys;
extern s32 KeyInput_Update(void);

s32 WaitForKeyPress(s32 count, u8 checkButtons, s32 mask)
{
    s32 result = 1;
    s32 i;
    s32 keys;

    if (count != 0) {
        for (i = 0; i < count; i++) {
            FrameLimiter_WaitForVBlank();
            KeyInput_Update();
            keys = (u16)mask & gKeys.pressed;
            if (checkButtons) {
                if (keys & A_BUTTON) {
                    break;
                }
                if (keys & START_BUTTON) {
                    goto fail;
                }
            }
        }
    } else if (checkButtons) {
        for (;;) {
            FrameLimiter_WaitForVBlank();
            KeyInput_Update();
            keys = (u16)mask & gKeys.pressed;
            if (keys & A_BUTTON) {
                break;
            }
            if (keys & START_BUTTON) {
            fail:
                result = 0;
                break;
            }
        }
    }
    return result;
}
