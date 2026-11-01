#include "core.h"
#include "gba/dma_macros.h"
#include "engine/sys/system.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/fade.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/ui/cutscene.h"
#include "globals.h"

/* Reproductor de Diapositivas (Slideshow) y Cinemáticas con Texto (CutscenePlayer)
 * Implementación exacta de la lógica de reproducción de cutscenes del juego, sincronización
 * de música/SFX, fundidos de pantalla y renderizado secuencial de páginas de texto.
 */

extern void PlaySong(u32 id);
extern u32 GetCurrentSong(void);
extern void PlaySfx(u32 id, u32 volumeParam);
extern void StopSfx(u32 id);
extern void FadeOutMusic(u32 value);
extern void WaitForVBlank(void);

u32 gSlideshowDispcnt;

void SetSlideshowDispcnt(u32 value)
{
    gSlideshowDispcnt = value;
}

void Slideshow_Reset(struct slideshow *self)
{
    self->slides = NULL;
    self->count = 0;
    self->toggle = 1;
}

void Slideshow_Init(struct slideshow *self)
{
    Slideshow_Reset(self);
}

void Slideshow_Destroy(struct slideshow *self)
{
    (void)self;
}

void Slideshow_BeginSlide(struct slideshow *self, s32 idx)
{
    const struct cutscene_slide *item;

    PlaySong(self->slides[idx]->cue);
    if (GetCurrentSong() == (item = self->slides[idx])->cue) {
        if (item->sfx != SFX_NONE)
            PlaySfx(item->sfx, 0x100);
        BrightnessFade_Start(self->slides[idx]->fade | -0x80, 1, 0);
    } else {
        BrightnessFade_Start(item->fade | -0x80, 1, 0);
        if (self->slides[idx]->sfx != SFX_NONE) {
            while (GetCurrentSong() != self->slides[idx]->cue)
                ;
            PlaySfx(self->slides[idx]->sfx, 0x100);
        }
    }
}

void Slideshow_EndSlide(struct slideshow *self, s32 idx)
{
    if (self->slides[idx]->duckMusic != 0) {
        FadeOutMusic(0);
    }

    s32 v = self->slides[idx]->fadeAfter;

    if (v != -1) {
        BrightnessFade_Start((u8)v, 1, 0);
    }

    const struct cutscene_slide *item = self->slides[idx];

    if (item->rearmSfx != 0 && item->sfx != SFX_NONE) {
        StopSfx(item->sfx);
    }
}

void Slideshow_ShowPicture(struct slideshow *self, s32 idx)
{
    const u16 *asset = self->slides[idx]->picture;
    s32 toggle = self->toggle ^ 1;

    self->toggle = toggle;

    /* El mapa de bits Modo 4 sigue a la paleta de 256 colores (+0x200 bytes) */
    if (toggle == 0) {
        LoadTaggedAsset(&asset[0x100], (void *)VRAM);
    } else {
        LoadTaggedAsset(&asset[0x100], (void *)(VRAM + 0xA000));
    }

    u8 *shadow = (u8 *)&gSlideshowDispcnt;
    u8 toggleByte = (u8)self->toggle;
    s32 bit4 = (1 & toggleByte) << 4;
    s32 mask = ~0x10;
    s32 byte = *shadow;

    *shadow = (mask & byte) | bit4;

    WaitForVBlank();

    DmaCopy16(3, asset, PLTT, BG_PLTT_SIZE);
    REG_DISPCNT = *(u16 *)&gSlideshowDispcnt;
}

s32 Slideshow_Skip(struct slideshow *self, s32 startIdx, u8 condFlag)
{
    s32 cur = startIdx;
    s32 next;
    s32 count;
    const struct cutscene_slide *const *items;

    if (condFlag) {
        return cur;
    }

    next = cur + 1;
    count = self->count;
    if (next >= count) {
        return cur;
    }
    items = self->slides;

    while (items[cur + 1]->buttons == 1) {
        cur = next;
        next = cur + 1;
        if (next >= count) {
            return cur;
        }
    }
    return cur;
}

void Slideshow_Run(struct slideshow *self)
{
    s32 i;

    for (i = 0; i < self->count; i++) {
        u8 checkButtons;
        const struct cutscene_slide *item;

        Slideshow_ShowPicture(self, i);
        Slideshow_BeginSlide(self, i);

        item = self->slides[i];
        checkButtons = (u8)WaitForKeyPress(item->wait, item->buttons, 8);

        if (self->slides[i]->duckMusic != 0) {
            FadeOutMusic(0);
        }

        s32 v = self->slides[i]->fadeAfter;

        if (v != -1) {
            BrightnessFade_Start((u8)v, 1, 0);
        }

        const struct cutscene_slide *item2 = self->slides[i];

        if (item2->rearmSfx != 0 && item2->sfx != SFX_NONE) {
            StopSfx(item2->sfx);
        }

        i = Slideshow_Skip(self, i, checkButtons);
    }
}

void CutscenePlayer_Init(struct cutscene_player *self)
{
    Slideshow_Init(&self->base);
    self->pages = NULL;
    self->font = NULL;
}

void CutscenePlayer_Destroy(struct cutscene_player *self)
{
    Slideshow_Destroy(&self->base);
}

void CutscenePlayer_Run(struct cutscene_player *self)
{
    s32 limit;
    s32 i;
    s32 b = self->box.x;
    struct bitmap_font *t = self->font;

    Font_SetMargin(t, (u16)b);
    limit = Font_HeightToLines(t, (u16)self->box.h);

    for (i = 0; i < self->base.count; i++) {
        u8 res = 1;

        Slideshow_ShowPicture(&self->base, i);
        OamBuffer_Reset(gOamBuffer);
        OamBuffer_HideUnused(gOamBuffer);
        WaitForVBlank();
        OamBuffer_Commit(gOamBuffer);
        Slideshow_BeginSlide(&self->base, i);

        if (self->pages[i].count == 0) {
            res = (u8)WaitForKeyPress(self->base.slides[i]->wait, self->base.slides[i]->buttons, 9);
        } else {
            s32 j;

            for (j = 0; j < self->pages[i].count && res == 1; j++) {
                const u8 *str = self->pages[i].strings[j];
                s32 pos = 0;

                while (str[pos] != 0 && res == 1) {
                    pos += DrawWrappedText(str + pos, self->font, &self->box, limit,
                                           WRAPPED_TEXT_MODE_PER_WORD);
                    res = (u8)WaitForKeyPress(self->base.slides[i]->wait, self->base.slides[i]->buttons, 9);
                }
            }
        }
        Slideshow_EndSlide(&self->base, i);
        i = Slideshow_Skip(&self->base, i, res);
    }
}
