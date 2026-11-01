#ifndef GUARD_GAME_UI_GAME_OVER_H
#define GUARD_GAME_UI_GAME_OVER_H

#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/graphics_package.h"
#include "engine/text/font.h"

struct game_over {
    struct bg_setup *bg0Buf;
    struct bg_setup *bg1Buf;
    struct bg_setup *bg2Buf;
    union dispcnt dispcnt;
    union bldcnt blend;
    struct bitmap_font *font;
    s32 selection;
    s32 blinkCounter;
};

void GameOver_Init(struct game_over *self);
void GameOver_InitGraphics(struct game_over *self);
s32 GameOver_Loop(struct game_over *self);
void GameOver_Draw(struct game_over *self);
s32 GameOver_Blink(struct game_over *self, s32 option);
void GameOver_CommitFrame(struct game_over *self);
void GameOver_Destroy(struct game_over *self);
u8 RunGameOver(void);

#endif /* GUARD_GAME_UI_GAME_OVER_H */
