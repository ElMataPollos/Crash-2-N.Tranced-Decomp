#include "core.h"
#include "engine/sys/memory.h"
#include "game/level/bg_layer.h"

/* Base de Desplazamiento con Paralaje de Capas de Fondo (BgLayerBase)
 * Escala el desplazamiento por los factores Q8 de paralaje (`scaleX`/`scaleY`), limita el paso máximo
 * por frame y sincroniza el `BgStreamer` asociado.
 */

extern void BgStreamer_Init(struct bg_streamer *self);
extern void BgStreamer_Destroy(struct bg_streamer *self);
extern void BgStreamer_Fill(struct bg_streamer *self, const s32 *pos);
extern void BgStreamer_SetSource(struct bg_streamer *self, const struct level_layer_desc *src);

void BgLayerBase_Destroy(struct bg_layer_base *self)
{
    if (self->streamer != NULL) {
        BgStreamer_Destroy(self->streamer);
        mem_free(self->streamer);
    }
}

void BgLayerBase_Init(struct bg_layer_base *self, s32 unused)
{
    (void)unused;
    self->streamer = (struct bg_streamer *)mem_alloc(sizeof(struct bg_streamer), MEM_HEAP_EWRAM);
    if (self->streamer != NULL)
        BgStreamer_Init(self->streamer);
}

s32 BgLayerBase_ClampScrollStep(struct bg_layer_base *self, s32 step)
{
    (void)self;
    if (step < -0x10) step = -0x10;
    if (step > 0x10) step = 0x10;
    return step;
}

void BgLayerBase_ClampScrollMax(struct bg_layer_base *self, s32 *pos)
{
    s32 a = self->maxX;
    s32 b = self->maxY;
    if (a > pos[0]) a = pos[0];
    pos[0] = a;
    if (b > pos[1]) b = pos[1];
    pos[1] = b;
}

void BgLayerBase_ScaleScroll(struct bg_layer_base *self, s32 *vec)
{
    s32 v = vec[0] * self->scaleX;
    vec[0] = (v >= 0) ? Q8_TO_INT(v) : Q8_TO_INT(v + 0xFF);

    v = vec[1] * self->scaleY;
    vec[1] = (v >= 0) ? Q8_TO_INT(v) : Q8_TO_INT(v + 0xFF);
}

void BgLayerBase_StepScroll(struct bg_layer_base *self, const s32 *target)
{
    s32 dx = BgLayerBase_ClampScrollStep(self, target[0] - self->x);
    s32 dy = BgLayerBase_ClampScrollStep(self, target[1] - self->y);
    self->x += dx;
    self->y += dy;
}

void BgLayerBase_Scroll(struct bg_layer_base *self, const s32 *delta)
{
    s32 scaled[2];
    scaled[0] = delta[0];
    scaled[1] = delta[1];
    BgLayerBase_ScaleScroll(self, scaled);
    BgLayerBase_StepScroll(self, scaled);
}

void BgLayerBase_Reset(struct bg_layer_base *self, const s32 *pos)
{
    self->x = pos[0];
    self->y = pos[1];
    BgLayerBase_ScaleScroll(self, &self->x);
    BgStreamer_Fill(self->streamer, &self->x);
}

void BgLayerBase_SetSource(struct bg_layer_base *self, const struct level_layer_desc *source)
{
    self->enabled = 0;
    if (source != NULL) {
        s32 w = source->widthTiles;
        s32 h = source->heightTiles;
        self->widthTiles = w;
        self->heightTiles = h;
        w <<= 3;
        h <<= 3;
        self->widthPx = w;
        self->heightPx = h;
        self->maxX = w - DISPLAY_WIDTH;
        self->maxY = h - DISPLAY_HEIGHT;
        self->scaleX = source->scaleX;
        self->scaleY = source->scaleY;
        self->x = 0;
        self->y = 0;
        BgStreamer_SetSource(self->streamer, source);
        BgStreamer_Fill(self->streamer, &self->x);
        self->enabled = 1;
    }
}

u8 BgLayerBase_IsEnabled(struct bg_layer_base *self) { return self->enabled; }
s32 BgLayerBase_GetY(struct bg_layer_base *self) { return self->y; }
s32 BgLayerBase_GetX(struct bg_layer_base *self) { return self->x; }
s32 BgLayerBase_GetHeightTiles(struct bg_layer_base *self) { return self->heightTiles; }
s32 BgLayerBase_GetWidthTiles(struct bg_layer_base *self) { return self->widthTiles; }
s32 BgLayerBase_GetHeight(struct bg_layer_base *self) { return self->heightPx; }
s32 BgLayerBase_GetWidth(struct bg_layer_base *self) { return self->widthPx; }
