#ifndef __ENGINE_SYS_DISPLAY_H__
#define __ENGINE_SYS_DISPLAY_H__

#include "core.h"
#include "engine/gfx/gfx.h"

/* Subsistema de Control de Visualización y Registros de Pantalla (Display)
 * Gestión de sombras en IWRAM para REG_DISPCNT y registros de mezcla (REG_BLDCNT/BLDALPHA/BLDY).
 */

extern union dispcnt gDispcnt;
extern struct blend_regs gBlendRegs;

/* Configuración de Modo y Capas de Fondo / Objetos */
void Display_SetMode(s32 val);
void Display_HideBg3(void);
void Display_HideBg2(void);
void Display_HideBg1(void);
void Display_HideBg0(void);
void Display_HideObj(void);
void Display_ShowBg3(void);
void Display_ShowBg2(void);
void Display_ShowBg1(void);
void Display_ShowBg0(void);
void Display_ShowObj(void);

/* Mapeo de VRAM para Sprites */
void Display_SetObjMapping2D(void);
void Display_SetObjMapping1D(void);

/* Volcado a registros de hardware I/O */
void Display_CommitDispcnt(void);
void Display_CommitBlendRegs(void);

#endif /* __ENGINE_SYS_DISPLAY_H__ */
