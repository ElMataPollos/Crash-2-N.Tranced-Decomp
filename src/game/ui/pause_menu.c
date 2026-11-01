#include "core.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/entities/entity.h"
#include "game/level/level_state.h"
#include "game/ui/pause_menu.h"
#include "globals.h"

/* Implementación del Menú de Pausa (PauseMenu - Ciclo de vida y Bucle de Entrada)
 * Referencia: ref/crashxs/src/game/ui/pause_menu.cpp
 */

extern void WaitForVBlank(void);
extern s32 KeyInput_Update(void);
extern void StopAmbientSfx(void);
extern void Audio_PlaySfx(u32 sfxId, s32 volume);
extern void Audio_SetMusicVolume(u32 volume);
extern void Audio_SetSfxVolume(u32 volume);
extern u32 Audio_GetMusicVolume(void);
extern u32 Audio_GetSfxVolume(void);
extern struct level_state *gLevelState;
extern void *LevelState_PackSaveData(struct level_state *self);
extern void UiSprite_Init(struct sprite_obj *self);
extern void UiSprite_Destroy(struct sprite_obj *self);
extern u8 UiSprite_GetAnimPaletteSlot(struct sprite_obj *self);

#ifndef SFX_MENU_MOVE
#define SFX_MENU_MOVE 0x46
#endif
#ifndef SFX_MENU_SELECT
#define SFX_MENU_SELECT 0x49
#endif
#ifndef SFX_MENU_ERROR
#define SFX_MENU_ERROR 0x48
#endif

static inline void reserve_icon_vram(u32 n)
{
    gObjVramCursor->baseTile = n;
    ObjVramCursor_Reset(gObjVramCursor);
}

static inline void SetIconBank(struct sprite_obj *p, s32 index)
{
    p->bank = &gSpriteBankSet->table->banks[index];
}

s32 RunPauseMenu(void)
{
    return PauseMenu_Run();
}

s32 PauseMenu_Run(void)
{
    struct palette_cache *oldCache;
    struct pause_menu *screen;
    s32 result;

    mem_free_bytes(MEM_HEAP_BOTH);
    StopAmbientSfx();
    WaitForVBlank();
    BACKDROP_COLOR = 0;
    *(vu16 *)REG_ADDR_DISPCNT = 0;

    oldCache = gPaletteCache;
    gPaletteCache = (struct palette_cache *)mem_alloc(sizeof(struct palette_cache), MEM_HEAP_EWRAM);
    PaletteCache_Init(gPaletteCache);
    PaletteCache_SetSource(gPaletteCache, gSpriteBankTable.paletteCount, gSpriteBankTable.palettes);
    PaletteCache_ClaimSlot(gPaletteCache, 0xF);

    CpuSet(gPauseMenuPalette, gPaletteCache->slots[15], sizeof(gPauseMenuPalette) / sizeof(u16));

    Font_ResetPalette(gSmallFont);
    Font_ResetPalette(gLargeFont);
    Font_SetTileBase(gSmallFont, 0);
    Font_SetTileBase(gLargeFont, Font_GetTileCount(gSmallFont));

    gObjVramCursor->baseTile = Font_GetTileCount(gSmallFont) + Font_GetTileCount(gLargeFont);
    ObjVramCursor_Reset(gObjVramCursor);

    screen = (struct pause_menu *)mem_alloc(sizeof(struct pause_menu), MEM_HEAP_EWRAM);
    PauseMenu_Init(screen);
    result = PauseMenu_Loop(screen);
    PauseMenu_Destroy(screen);
    mem_free(screen);

    reserve_icon_vram(0);
    PaletteCache_Destroy(gPaletteCache);
    mem_free(gPaletteCache);
    gPaletteCache = oldCache;
    mem_free_bytes(MEM_HEAP_BOTH);

    return result;
}

void PauseMenu_Init(struct pause_menu *self)
{
    struct sprite_obj *s;

    BgSetup_Init(&self->bg, 0, 0x1F, 0, 3);
    self->blend.raw = 0;
    self->blend.bits.effect = 3;
    self->blend.bits.bdFirst = 1;
    self->blend.bits.bg0First = 1;
    self->blend.bits.bg1First = 1;
    self->blend.bits.bg2First = 1;
    self->blend.bits.bg3First = 1;
    self->blend.bits.objFirst = 1;
    self->bldy.evy = 16;
    *(vu32 *)REG_ADDR_BLDCNT = self->blend.raw;
    *(vu16 *)REG_ADDR_BLDY = self->bldy.evy;

    self->dispcnt.raw = 0;
    self->dispcnt.bits.objMap1D = 1;
    self->dispcnt.bits.mode = DISPCNT_MODE_0;
    self->dispcnt.bits.bg0 = 1;
    self->dispcnt.bits.obj = 1;

    BgSetup_Load(&self->bg, &gPauseMenuBg);
    self->progress = (struct game_progress *)LevelState_PackSaveData(gLevelState);
    PauseMenu_InitInfo(self);

    self->blinkEyes = (struct sprite_obj *)mem_alloc(sizeof(struct sprite_obj), MEM_HEAP_EWRAM);
    s = self->blinkEyes;
    UiSprite_Init(s);
    SetIconBank(s, 46);
    s->palette = UiSprite_GetAnimPaletteSlot(s);
    SetEntityPixelPos(s, DISPLAY_ART_X + 119, DISPLAY_ART_Y + 94);
    self->blinkTimer = RandRange(0x78) + 0x78;

    self->rows = gPauseMenuRows;
    self->cursor = 0;
    if (gLevelState->timeTrial != 0)
        self->rowCount = 5;
    else
        self->rowCount = 4;
    self->rowSpacing = 0x10;
    self->page = 0;
    self->pageTimer = 0xB4;

    REG_BG0CNT = BgSetup_GetControl(&self->bg);
    *(vu32 *)REG_ADDR_BG0HOFS = 0;
}

void PauseMenu_Destroy(struct pause_menu *self)
{
    s32 i;

    UiSprite_Destroy(self->blinkEyes);
    mem_free(self->blinkEyes);

    UiSprite_Destroy(self->trialIcon);
    mem_free(self->trialIcon);

    for (i = 0; i < 3; i++) {
        UiSprite_Destroy(self->relicIcons[i]);
        mem_free(self->relicIcons[i]);
    }
    for (i = 0; i < 5; i++) {
        UiSprite_Destroy(self->gemIcons[i]);
        mem_free(self->gemIcons[i]);
    }
    for (i = 0; i < 4; i++) {
        UiSprite_Destroy(self->powerIcons[i]);
        mem_free(self->powerIcons[i]);
    }

    UiSprite_Destroy(self->crystalIcon);
    mem_free(self->crystalIcon);
}

#define KEYS (gKeys.half)

s32 PauseMenu_Loop(struct pause_menu *self)
{
    s32 result;

    while (self->bldy.evy != 0) {
        self->bldy.evy--;
        PauseMenu_Draw(self);
        PauseMenu_CommitFrame(self);
        PauseMenu_Animate(self);
    }

    for (;;) {
        PauseMenu_Draw(self);
        PauseMenu_CommitFrame(self);
        PauseMenu_Animate(self);
        KeyInput_Update();

        if (KEYS.pressed & DPAD_UP) {
            PauseMenu_CursorUp(self);
            self->flashTimer = 0x1E;
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        }
        if (KEYS.pressed & DPAD_DOWN) {
            PauseMenu_CursorDown(self);
            self->flashTimer = 0x1E;
            Audio_PlaySfx(SFX_MENU_MOVE, 0x100);
        }

        struct held_pressed_pair k = KEYS;
        if (k.pressed & DPAD_LEFT) {
            PauseMenu_VolumeDown(self);
            self->flashTimer = 0x1E;
        } else if (k.held & DPAD_LEFT) {
            if (self->flashTimer == 0) {
                PauseMenu_VolumeDown(self);
                self->flashTimer = 5;
            } else {
                self->flashTimer--;
            }
        }

        {
            struct held_pressed_pair k2 = KEYS;
            if (k2.pressed & DPAD_RIGHT) {
                PauseMenu_VolumeUp(self);
                self->flashTimer = 0x1E;
            } else if (k2.held & DPAD_RIGHT) {
                if (self->flashTimer == 0) {
                    PauseMenu_VolumeUp(self);
                    self->flashTimer = 5;
                } else {
                    self->flashTimer--;
                }
            }
        }

        if (KEYS.pressed & A_BUTTON) {
            result = self->rows[self->cursor].type;
            if ((u32)(result - PAUSE_ROW_TYPE_MUSIC) <= (PAUSE_ROW_TYPE_SOUND - PAUSE_ROW_TYPE_MUSIC)) {
                Audio_PlaySfx(SFX_MENU_ERROR, 0x100);
            } else {
                Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
                break;
            }
        }

        if (KEYS.pressed & START_BUTTON) {
            Audio_PlaySfx(SFX_MENU_SELECT, 0x100);
            result = PAUSE_ROW_TYPE_RESUME;
            break;
        }
    }

    while (self->bldy.evy != 0x10) {
        self->bldy.evy++;
        PauseMenu_Draw(self);
        PauseMenu_CommitFrame(self);
        PauseMenu_Animate(self);
    }

    self->dispcnt.raw = 0;
    self->dispcnt.bits.objMap1D = 1;
    PauseMenu_CommitFrame(self);

    return result;
}
