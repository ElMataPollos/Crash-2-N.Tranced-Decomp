/*
 * src/game/ui/title_screen.c
 *
 * Pantalla de Título y Menú Principal (Title Screen)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Reconstrucción estricta 1-a-1 de baserom.gba.
 */

#include "game/ui/title_screen.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/sys/input.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "globals.h"

#define SFX_MENU_MOVE         0x46
#define SFX_MENU_SELECT       0x49
#define SFX_TITLE_PIECE_LAND  0x4a
#define SFX_TITLE_ARROW_LAND  0x3d

#define SONG_MAIN_MENU_EUROPE 0x01
#define SONG_MAIN_MENU_JAPAN  0x02

#define TITLE_LOGO_BG_CENTER  0x80

struct title_logo_seed {
    u8 hold;
    u8 pad[3];
    const void *record;
};

extern void WaitForVBlank(void);
extern s32 KeyInput_Update(void);
extern void Audio_PlaySfx(u32 sfxId, s32 volume);
extern void Audio_StartSong(u32 songId);
extern void Audio_PlaySong(u32 songId);
extern const u8 *GetUiText(s32 index);
extern s32 RandRange(s32 max);

extern const struct bg_package gTitleScreenBg;
extern const u16 gTitleMenuPalette[16];
extern const u16 gTitleMenuSelectedPalette[16];
extern const u16 gTitleMenuBlinkPalette[16];
extern const struct title_logo_seed gTitleLogoPieceSeeds[9];
extern const s32 gTitleArrowPieceOffsets[2][8];
extern const void *gTitleScreenObjTiles;

extern void *Starfield_Create(void);
extern void Starfield_Update(void *self);
extern void Starfield_Destroy(void *self);

static inline void SetAffineMatrix(struct oam_buffer *buf, s32 m, u16 pa, u16 pb, u16 pc, u16 pd)
{
    s32 idx = m * 4;

    buf->table[idx].attr[3] = pa;
    buf->table[idx + 3].attr[3] = pd;
    buf->table[idx + 1].attr[3] = pb;
    buf->table[idx + 2].attr[3] = pc;
}

static inline void HashInputStep(u32 *cheatHash, u32 val)
{
    u32 v = *cheatHash ^ val;
    u32 rotated = (v * 2) | (v >> 31);

    *cheatHash = (((rotated << 6) + rotated) << 3) + rotated;
}

void TitleScreen_LoadBg(struct title_screen *self)
{
    const struct bg_package *pkg = &gTitleScreenBg;
    u16 *map;
    union bgcnt bg2cnt;

    LoadTaggedAsset(pkg->paletteAsset, (void *)BG_PALETTE(0));
    LoadTaggedAsset(pkg->tileAsset, (void *)BG_CHAR_ADDR(2));

    map = (u16 *)mem_alloc(pkg->height * pkg->width * sizeof(u16), 0);
    LoadTaggedAsset(pkg->mapAsset, map);

    bg2cnt.raw = 0;
    bg2cnt.bits.screenSize = 0;
    bg2cnt.bits.screenBase = 0x1e;
    bg2cnt.bits.charBase = 2;
    bg2cnt.bits.priority = 3;
    REG_BG2CNT = bg2cnt.raw;

    mem_free(map);
}

void TitleScreen_LoadObjTiles(struct title_screen *self)
{
    LoadTaggedAsset(gTitleScreenObjTiles, (void *)OBJ_CHAR_ADDR(0));
}

void TitleScreen_Init(struct title_screen *self)
{
    self->font = gSmallFont;
    OamBuffer_Reset(gOamBuffer);
    OamBuffer_HideUnused(gOamBuffer);
    WaitForVBlank();
    OamBuffer_Commit(gOamBuffer);

    *(vu32 *)REG_ADDR_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0x10;
    *(vu16 *)REG_ADDR_DISPCNT = 0;

    Font_SetPalette(self->font, 0xe);
    Font_SetTileBase(self->font, 0x200);

    CpuSet(gTitleMenuPalette, (void *)(OBJ_PLTT + 13 * PALETTE_SIZE_16), 8);
    CpuSet(gTitleMenuSelectedPalette, (void *)(OBJ_PLTT + 14 * PALETTE_SIZE_16), 8);
    CpuSet(gTitleMenuBlinkPalette, (void *)(OBJ_PLTT + 15 * PALETTE_SIZE_16), 8);

    TitleScreen_LoadBg(self);
    TitleScreen_LoadObjTiles(self);
    self->starfield = Starfield_Create();

    Display_SetObjMapping1D();
    Display_ShowObj();
    Display_SetMode(DISPCNT_MODE_1);
    Display_CommitDispcnt();

    self->selection = 0;
    self->blinkCounter = 0;

    Audio_StartSong(SONG_MAIN_MENU_EUROPE);
}

void TitleScreen_ResetLogoPieces(struct title_screen *self)
{
    s32 i;

    for (i = 0; i <= 8; i++) {
        self->pieces[i].active = 0;
        self->pieces[i].countdown = gTitleLogoPieceSeeds[i].hold + 1;
        self->pieces[i].record = gTitleLogoPieceSeeds[i].record;
        self->landTimer[i] = -1;
    }
    self->shake = 0;
}

void TitleScreen_UpdateLogoPieces(struct title_screen *self)
{
    s32 i;

    for (i = 0; i <= 8; i++) {
        struct title_logo_piece *p = &self->pieces[i];
        if (p->countdown != 0) {
            p->countdown--;
            if (p->countdown == 0) {
                p->active = 1;
            }
        }
    }
}

void TitleScreen_DrawLogoPieces(struct title_screen *self)
{
    s32 matrix = 0;
    s32 i;
    s32 k;
    struct oam_attrs oamA;
    struct oam_attrs oamB;
    struct oam_attrs oamC;
    struct title_logo_piece *slot;

    slot = &self->pieces[8];
    if (slot->active != 0) {
        u16 scale = (u16)FixedDiv16(0x10000, slot->velA);
        SetAffineMatrix(gOamBuffer, matrix, scale, 0, 0, scale);
        DmaFill16(3, 0, &oamA, sizeof(oamA));
        oamA.affineMode = OAM_AFFINE_MODE_DOUBLE;
        oamA.matrixLo = 0;
        oamA.palette = 3;
        oamA.size = 2;
        oamA.shape = 1;
        oamA.y = Q16_TO_INT(slot->posB.q) - 16;
        oamA.tileNum = 0x1c0;
        oamA.x = Q16_TO_INT(slot->posA.q) - 0x20 - Q16_TO_INT(slot->velA << 5);
        OamBuffer_Add(gOamBuffer, &oamA);
        oamA.tileNum += 8;
        oamA.x = Q16_TO_INT(slot->posA.q) - 0x20;
        OamBuffer_Add(gOamBuffer, &oamA);
        oamA.tileNum += 8;
        oamA.x = Q16_TO_INT(slot->posA.q) + (Q16_TO_INT(slot->velA << 5) - 0x20);
        OamBuffer_Add(gOamBuffer, &oamA);
        matrix = 2;
    }

    for (i = 0; i <= 4; i++) {
        slot = &self->pieces[7 - i];
        if (slot->active != 0) {
            s32 *cnt = &self->landTimer[7 - i];
            s32 d;
            u16 scale;
            s32 off;

            if (*cnt != 0) {
                if (*cnt == -1) {
                    *cnt = 10;
                }
                if (--(*cnt) == 0) {
                    Audio_PlaySfx(SFX_TITLE_PIECE_LAND, 0x100);
                }
            }

            d = FixedDiv16(0x10000, slot->velA);
            scale = (u16)d;
            SetAffineMatrix(gOamBuffer, matrix, scale, 0, 0, scale);
            DmaFill16(3, 0, &oamB, sizeof(oamB));
            off = 0;
            if (d != 0x100) {
                off = -32;
                oamB.affineMode = OAM_AFFINE_MODE_DOUBLE;
            } else {
                oamB.affineMode = OAM_AFFINE_MODE_AFFINE;
            }
            oamB.matrixLo = matrix;
            matrix++;
            oamB.palette = 0;
            oamB.tileNum = i << 6;
            oamB.size = 3;
            oamB.x = Q16_TO_INT(slot->posA.q) + (off - 32);
            oamB.y = Q16_TO_INT(slot->posB.q) - 32 + off;
            OamBuffer_Add(gOamBuffer, &oamB);
        }
    }

    for (k = 0; k <= 1; k++) {
        slot = &self->pieces[k];
        s32 j;
        const s32 *tbl = &gTitleArrowPieceOffsets[k][0];

        if (slot->active != 0) {
            s32 *cnt = &self->landTimer[k];
            if (*cnt != 0) {
                if (*cnt == -1) {
                    *cnt = 8;
                    Audio_PlaySfx(SFX_TITLE_ARROW_LAND, 0x100);
                } else if (--(*cnt) == 0) {
                    self->shake = 30;
                }
            }
        }

        DmaFill16(3, 0, &oamC, sizeof(oamC));
        oamC.palette = k + 1;
        oamC.tileNum = (k << 6) + 0x140;
        oamC.size = 2;
        oamC.priority = 2;

        for (j = 0; j < 4; j++) {
            s32 x = Q16_TO_INT(slot->posA.q) + *tbl++;
            s32 y = Q16_TO_INT(slot->posB.q) + *tbl++;
            if (y <= DISPLAY_ART_Y + 0x8b) {
                oamC.x = x;
                oamC.y = y;
                if (slot->active != 0) {
                    OamBuffer_Add(gOamBuffer, &oamC);
                }
            }
            oamC.tileNum += 0x10;
        }
    }

    slot = &self->pieces[2];
    if (slot->active != 0) {
        s32 a, b;
        Display_ShowBg2();
        a = slot->posA.q;
        b = slot->posB.q;
        if (self->shake != 0) {
            s32 r;
            self->shake--;
            r = RandRange(10);
            a = (a - 5) + (u16)r;
            r = RandRange(10);
            b = (b - 5) + (u16)r;
        }
        self->bgScale = FixedDiv16(0x10000, slot->velA);
        self->bgX = self->bgScale * Q16_TO_INT(-a) + INT_TO_Q8(TITLE_LOGO_BG_CENTER);
        self->bgY = Q16_TO_INT(-b) * self->bgScale + INT_TO_Q8(TITLE_LOGO_BG_CENTER);
    }
}

void TitleScreen_HashCheatInput(struct title_screen *self, u32 val)
{
    HashInputStep(&self->cheatHash, val);
}

u32 TitleScreen_CheatInput(struct title_screen *self, u32 pressed)
{
    struct held_pressed_pair input = gKeys.half;

    if (!(input.held & KEY_R)) {
        self->cheatHash = 0;
        return pressed;
    }

    if (pressed & KEY_LEFT)
        HashInputStep(&self->cheatHash, 0x12345678);
    else if (pressed & KEY_RIGHT)
        HashInputStep(&self->cheatHash, 0x31415926);
    else if (pressed & KEY_UP)
        HashInputStep(&self->cheatHash, 0xC0DEBA1D);
    else if (pressed & KEY_DOWN)
        HashInputStep(&self->cheatHash, 0xDEADBEEF);
    else if (pressed & KEY_B)
        HashInputStep(&self->cheatHash, 0xB1E4B1E4);
    else if (pressed & KEY_A)
        HashInputStep(&self->cheatHash, 0x71839406);
    else if (pressed & KEY_START)
        HashInputStep(&self->cheatHash, 0x828A048B);

    if (self->cheatHash == 0x3034AF3B) {
        Audio_PlaySong(SONG_MAIN_MENU_JAPAN);
        self->cheatHash = 0;
    }
    return 0;
}

void TitleScreen_CommitFrame(struct title_screen *self)
{
    s32 scale;

    *(vu32 *)REG_ADDR_BG2X = self->bgX;
    *(vu32 *)REG_ADDR_BG2Y = self->bgY;
    scale = self->bgScale;
    *(vu16 *)REG_ADDR_BG2PA = scale;
    *(vu16 *)REG_ADDR_BG2PB = 0;
    *(vu16 *)REG_ADDR_BG2PC = 0;
    *(vu16 *)REG_ADDR_BG2PD = scale;

    Display_CommitDispcnt();
    OamBuffer_Commit(gOamBuffer);
}

void TitleScreen_DrawMenuItem(struct title_screen *self, const u8 *text, s32 item)
{
    s32 x;

    if (item == self->selection) {
        s32 count = self->blinkCounter + 1;
        self->blinkCounter = count;
        Font_SetPalette(self->font, ((count >> 2) & 1) + 0xe);
    } else {
        Font_SetPalette(self->font, 0xd);
    }

    x = (DISPLAY_WIDTH - Font_MeasureText(self->font, text)) >> 1;
    Font_SetPos(self->font, x, item * 10 + (DISPLAY_ART_Y + 0x80));
    Font_DrawText(self->font, text);
}

void TitleScreen_Draw(struct title_screen *self)
{
    OamBuffer_Reset(gOamBuffer);
    TitleScreen_DrawLogoPieces(self);
    if (self->menuShown != 0) {
        TitleScreen_DrawMenuItem(self, GetUiText(0x1a), 0);
        TitleScreen_DrawMenuItem(self, GetUiText(0x1b), 1);
        TitleScreen_DrawMenuItem(self, GetUiText(0x3b), 2);
    }
    OamBuffer_HideUnused(gOamBuffer);
}

s32 TitleScreen_Run(struct title_screen *self)
{
    u32 pressed;
    s32 fade;

    TitleScreen_ResetLogoPieces(self);
    self->menuShown = 0;

    while (self->pieces[0].countdown != 0) {
        TitleScreen_UpdateLogoPieces(self);
        TitleScreen_Draw(self);
        if (self->starfield != NULL) {
            Starfield_Update(self->starfield);
        }
        WaitForVBlank();
        *(vu32 *)REG_ADDR_BLDCNT = 0;
        TitleScreen_CommitFrame(self);
    }

    self->menuShown = 1;
    self->cheatHash = 0;

    for (;;) {
        TitleScreen_Draw(self);
        if (self->starfield != NULL) {
            Starfield_Update(self->starfield);
        }
        KeyInput_Update();
        pressed = gKeys.half.pressed;
        pressed = TitleScreen_CheatInput(self, pressed);

        if (pressed & (KEY_A | KEY_START)) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            fade = 0;
            goto fadeLoop;
        }
        if (pressed & KEY_UP) {
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
            if (self->selection != 0)
                self->selection--;
            else
                self->selection = 2;
        }
        if (pressed & KEY_DOWN) {
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
            self->selection++;
            self->selection = self->selection % 3;
        }
        WaitForVBlank();
        TitleScreen_CommitFrame(self);
    }

fadeLoop:
    TitleScreen_Draw(self);
    if (self->starfield != NULL) {
        Starfield_Update(self->starfield);
    }
    WaitForVBlank();
    REG_BLDY = fade;
    *(vu32 *)REG_ADDR_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN;
    TitleScreen_CommitFrame(self);
    fade++;
    if (fade <= 0x10)
        goto fadeLoop;

    return self->selection;
}

void TitleScreen_Destroy(struct title_screen *self)
{
    s32 i;
    u16 *pal;
    s32 zero;

    if (self->starfield != NULL) {
        Starfield_Destroy(self->starfield);
    }
    *(vu16 *)REG_ADDR_DISPCNT = 0;
    Display_CommitDispcnt();

    zero = 0;
    pal = (u16 *)BG_PALETTE(0);
    for (i = 0xff; i >= 0; i--) {
        *pal++ = zero;
    }
    *(vu32 *)REG_ADDR_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0x10;
}

s32 RunTitleScreen(void)
{
    struct title_screen *self;
    s32 result;

    mem_free_bytes(0xc0000000);
    self = (struct title_screen *)mem_alloc(sizeof(struct title_screen), 0);
    TitleScreen_Init(self);
    result = TitleScreen_Run(self);
    TitleScreen_Destroy(self);
    mem_free(self);
    mem_free_bytes(0xc0000000);

    return result;
}
