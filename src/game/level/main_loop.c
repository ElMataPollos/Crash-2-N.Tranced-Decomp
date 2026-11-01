#include "core.h"
#include "engine/sys/memory.h"
#include "game/level/level_state.h"
#include "game/level/terrain.h"

/*
 * Bucle principal de ejecución del juego (`MainLoop`) y obtención de texto de interfaz (`GetUiText`).
 *
 * Configura el estado global de nivel `gLevelState`, ejecuta las cinemáticas iniciales
 * y el selector de idioma en el arranque, y corre indefinidamente el fotograma de juego `UpdateGameFrame`
 * liberando la memoria de montículo temporal antes y después de cada frame.
 */

extern struct level_state *gLevelState;
extern u8 gLanguage;
extern const u8 *const gUiTextTables[6][70];

/* Funciones del selector de idioma */
void OpenLanguageSelect(void);
u8 RunLanguageSelect(void);
void CloseLanguageSelect(void);

/* Funciones de cinemáticas y logos de arranque */
void PlayBootCutscene(void);
void ShowCompanyLogos(void);
void PlayIntroCutscene(void);

s32 MainLoop(void)
{
    PlayBootCutscene();
    ShowCompanyLogos();

    OpenLanguageSelect();
    gLanguage = RunLanguageSelect();
    CloseLanguageSelect();

    PlayIntroCutscene();

    for (;;) {
        mem_free_bytes(MEM_HEAP_BOTH);
        UpdateGameFrame();
        mem_free_bytes(MEM_HEAP_BOTH);
    }
}

const u8 *GetUiText(s32 index)
{
    return gUiTextTables[gLanguage][index];
}
