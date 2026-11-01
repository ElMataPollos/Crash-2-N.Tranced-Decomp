#ifndef GUARD_GAME_UI_CUTSCENE_H
#define GUARD_GAME_UI_CUTSCENE_H

/* Subsistema de Cinemáticas (Slideshow / CutscenePlayer) y Diálogos de Poder (PowerDialog)
 * Portado desde C++ (ref/crashxs/include/game/ui/cutscene.hpp y menus.hpp) a C limpio para GBA.
 */

#include "core.h"
#include "engine/util/aabb.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "game/entities/entity.h"

#ifndef SFX_NONE
#define SFX_NONE 99
#endif

#ifndef SONG_INTRO
#define SONG_INTRO 15
#endif

#define CUTSCENE_COUNT 11
#define LANGUAGE_COUNT 6

/* Una diapositiva / slide individual de cinemática (0x1C bytes) */
struct cutscene_slide {
    const u16 *picture; // 0x00 - Paleta de 256 colores + bitmap LZ77 Modo 4 (+0x200)
    s32 wait;           // 0x04 - Conteo de frames para WaitForKeyPress
    s32 fade;           // 0x08 - Flags de BrightnessFade::Start (| 0x80) al iniciar
    s32 fadeAfter;      // 0x0C - Flags de fade posterior (-1 = ninguno)
    u8 buttons;         // 0x10 - Máscara de botones para WaitForKeyPress (1 = saltable)
    u8 duckMusic;       // 0x11 - Atenuar música (FadeOutMusic) al finalizar
    u8 rearmSfx;        // 0x12 - Reanudar/parar SFX al finalizar
    u8 pad_13;          // 0x13 - Alineación
    u32 cue;            // 0x14 - Pista musical (PlaySong)
    u32 sfx;            // 0x18 - Efecto de sonido (99 = ninguno)
};

/* Colección de diapositivas que conforman una cinemática */
struct cutscene_slides {
    const struct cutscene_slide *const *slides; // 0x00
    s32 count;                                  // 0x04
};

/* Página de texto de una diapositiva: cadenas mostradas secuencialmente */
struct cutscene_page {
    const u8 *const *strings; // 0x00
    s32 count;                // 0x04
};

/* Reproductor de diapositivas base (Slideshow - 0x10 bytes) */
struct slideshow {
    const struct cutscene_slide *const *slides; // 0x00
    s32 count;                                  // 0x04
    u8 unk_08[4];                               // 0x08
    s32 toggle;                                 // 0x0C - Alternancia de banco VRAM (1 tras Reset)
};

COMPILE_TIME_ASSERT(cutscene_h_slideshow, sizeof(struct slideshow) == 0x10);

/* Reproductor de cinemáticas completo con texto (CutscenePlayer - 0x28 bytes) */
struct cutscene_player {
    struct slideshow base;             // 0x00 - Slideshow base (0x10 bytes)
    const struct cutscene_page *pages; // 0x10 - Páginas de texto por cada slide
    struct bitmap_font *font;          // 0x14 - Fuente tipográfica
    struct aabb box;                   // 0x18 - Rectángulo contenedor de texto (0x10 bytes)
};

COMPILE_TIME_ASSERT(cutscene_h_cutscene_player, sizeof(struct cutscene_player) == 0x28);

/* Diálogo de poderes desbloqueados tras derrotar a un jefe (PowerDialog - 0x2C bytes) */
struct power_dialog {
    struct bg_setup bg;         // 0x00 - BG0 setup (0x10 bytes)
    const u8 *titleText;        // 0x10 - Puntero al título
    const u8 *descText;         // 0x14 - Puntero a la descripción
    struct sprite_obj *icon;    // 0x18 - Sprite UiSprite del icono
    u32 frame;                  // 0x1C - Contador de fotogramas (desplazamiento BG0HOFS)
    union blend blend;          // 0x20 - Configuración REG_BLDCNT
    struct bldy bldy;           // 0x24 - Nivel de fundido REG_BLDY (16 -> 0 -> 16)
    union dispcnt dispcnt;      // 0x28 - Configuración REG_DISPCNT
};

COMPILE_TIME_ASSERT(cutscene_h_power_dialog, sizeof(struct power_dialog) == 0x2C);

/* Tablas de cinemáticas y textos (gCutscenes, gCutsceneTexts) */
extern const struct cutscene_slides gCutscenes[CUTSCENE_COUNT];
extern const struct cutscene_page *const *gCutsceneTexts[LANGUAGE_COUNT];
extern const struct cutscene_page *const gCutsceneTextEnglish[CUTSCENE_COUNT];
extern const struct cutscene_page *const gCutsceneTextFrench[CUTSCENE_COUNT];
extern const struct cutscene_page *const gCutsceneTextGerman[CUTSCENE_COUNT];
extern const struct cutscene_page *const gCutsceneTextSpanish[CUTSCENE_COUNT];
extern const struct cutscene_page *const gCutsceneTextItalian[CUTSCENE_COUNT];
extern const struct cutscene_page *const gCutsceneTextDutch[CUTSCENE_COUNT];

/* Paquete de fondo para el cielo del menú / diálogo de poder */
extern const struct bg_package gMenuSkyBg;

/* Registro shadow de DISPCNT para la reproducción de diapositivas */
extern u32 gSlideshowDispcnt;

/* Métodos y funciones del reproductor de diapositivas (Slideshow) */
void Slideshow_Init(struct slideshow *self);
void Slideshow_Destroy(struct slideshow *self);
void Slideshow_Reset(struct slideshow *self);
void Slideshow_BeginSlide(struct slideshow *self, s32 idx);
void Slideshow_EndSlide(struct slideshow *self, s32 idx);
void Slideshow_ShowPicture(struct slideshow *self, s32 idx);
s32 Slideshow_Skip(struct slideshow *self, s32 startIdx, u8 condFlag);
void Slideshow_Run(struct slideshow *self);
void SetSlideshowDispcnt(u32 value);

/* Métodos y funciones del reproductor de cinemáticas (CutscenePlayer) */
void CutscenePlayer_Init(struct cutscene_player *self);
void CutscenePlayer_Destroy(struct cutscene_player *self);
void CutscenePlayer_Run(struct cutscene_player *self);

/* Funciones de alto nivel para reproducir cinemáticas en niveles */
void PlayCutscene(s32 idx);
void PlayCutsceneByIndex(s32 idx);

/* Métodos y funciones del diálogo de poder (PowerDialog) */
void PowerDialog_Init(struct power_dialog *self, const u8 *titleText, const u8 *descText, s32 type);
void PowerDialog_Destroy(struct power_dialog *self);
void PowerDialog_Reset(struct power_dialog *self);
void PowerDialog_Update(struct power_dialog *self);
void PowerDialog_Step(struct power_dialog *self);
void PowerDialog_Animate(struct power_dialog *self);
void PowerDialog_CommitFrame(struct power_dialog *self);
void PowerDialog_Loop(struct power_dialog *self);
void PowerDialog_Draw(struct power_dialog *self);
void PowerDialog_DrawIcon(struct power_dialog *self);
void PowerDialog_DrawText(struct power_dialog *self);
void PowerDialog_LoadGraphics(struct power_dialog *self);

/* Diálogos de poder específicos por habilidad */
void ShowPowerDialog(s32 title, s32 desc, s32 type);
void ShowTurboRunDialog(void);
void ShowTornadoSpinDialog(void);
void ShowDoubleJumpDialog(void);
void ShowSuperBodySlamDialog(void);

#endif /* GUARD_GAME_UI_CUTSCENE_H */
