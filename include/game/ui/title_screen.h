#ifndef GUARD_GAME_UI_TITLE_SCREEN_H
#define GUARD_GAME_UI_TITLE_SCREEN_H

#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/graphics_package.h"
#include "engine/text/font.h"

struct title_logo_piece {
    u8 active;
    u8 countdown;
    u8 pad[2];
    const void *record;
    s32 velA;
    struct {
        s32 q;
    } posA;
    struct {
        s32 q;
    } posB;
    s32 unk14[8];
};

struct title_screen {
    struct bitmap_font *font;
    void *starfield;
    s32 selection;
    s32 blinkCounter;
    s32 menuShown;
    s32 shake;
    s32 bgX;
    s32 bgY;
    s32 bgScale;
    struct title_logo_piece pieces[9];
    s32 landTimer[9];
    u32 cheatHash;
};

void TitleScreen_Init(struct title_screen *self);
void TitleScreen_LoadBg(struct title_screen *self);
void TitleScreen_LoadObjTiles(struct title_screen *self);
void TitleScreen_ResetLogoPieces(struct title_screen *self);
void TitleScreen_UpdateLogoPieces(struct title_screen *self);
void TitleScreen_DrawLogoPieces(struct title_screen *self);
u32 TitleScreen_CheatInput(struct title_screen *self, u32 pressed);
void TitleScreen_HashCheatInput(struct title_screen *self, u32 val);
void TitleScreen_CommitFrame(struct title_screen *self);
void TitleScreen_DrawMenuItem(struct title_screen *self, const u8 *text, s32 item);
void TitleScreen_Draw(struct title_screen *self);
s32 TitleScreen_Run(struct title_screen *self);
void TitleScreen_Destroy(struct title_screen *self);
s32 RunTitleScreen(void);

#endif /* GUARD_GAME_UI_TITLE_SCREEN_H */
