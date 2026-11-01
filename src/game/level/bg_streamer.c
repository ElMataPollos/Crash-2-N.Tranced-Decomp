#include "core.h"
#include "engine/sys/memory.h"
#include "game/level/bg_layer.h"

/* Decodificador de Flujo RLE/Delta y Ring-Buffer Circular de Mapas de Fondo (BgStreamer)
 * Mantiene una ventana circular de 4x4 bloques (64x32 celdas, 0x1000 bytes) alrededor de la cámara
 * y decodifica bajo demanda las filas y columnas expuestas al hacer scroll.
 */

#define RING_CELL(out, i) (out)[((i) >> 4) * 64 + ((i) & 0xf)]

extern struct level_layers *gLevelLayers;

void BgStreamer_DecodeChunk(struct bg_streamer *self, s32 recordId, u16 *dest)
{
    u16 *out = dest;
    const u16 *src = self->records;
    s32 budget = 0x7F;
    s32 written = 0;

    src = (const u16 *)((const u32 *)src + src[recordId]);

    do {
        u16 token = *src;
        u16 n = *(const u8 *)src;

        src++;
        if (token & CHUNK_TOKEN_FILL) {
            u16 value = *src++;
            budget -= n;
            do {
                RING_CELL(out, written) = value;
                written++;
                n--;
            } while (n != 0);
        } else if (token & CHUNK_TOKEN_DELTA) {
            s16 acc;
            budget -= n;
            acc = (s16)*src++;
            RING_CELL(out, written) = (u16)acc;
            n--;
            written++;
            do {
                u16 pair = *src++;
                s32 lo = (s32)(pair << 24);
                s32 hi = (s32)(pair << 16);
                acc = (s16)(acc + (lo >> 24));
                RING_CELL(out, written) = (u16)acc;
                written++;
                acc = (s16)(acc + (hi >> 24));
                RING_CELL(out, written) = (u16)acc;
                written++;
                n -= 2;
            } while (n > 1);
            if (n != 0) {
                u16 last = *src++;
                s32 lo = (s32)(last << 24);
                acc = (s16)(acc + (lo >> 24));
                RING_CELL(out, written) = (u16)acc;
                written++;
            }
        } else {
            budget -= n;
            do {
                s32 k = (written >> 4) * 64 + (written & 0xF);
                out[k] = *src++;
                written++;
                n--;
            } while (n != 0);
        }
    } while (budget >= 0);
}

void BgStreamer_StreamRow(struct bg_streamer *self, s32 row)
{
    s32 idx, i;

    if (row < self->source->gridHeight) {
        idx = self->source->gridWidth * row + self->tileX;
        for (i = 0; i <= 3; i++) {
            if (i + self->tileX < self->source->gridWidth) {
                u16 *dest = self->ring + ((self->subY + 4) & 3) * 0x200 + ((self->subX + i + 4) & 3) * 0x10;
                BgStreamer_DecodeChunk(self, self->source->chunkGrid[idx++], dest);
            }
        }
    }
}

void BgStreamer_StreamColumn(struct bg_streamer *self, s32 col)
{
    s32 idx, i;

    if (col < self->source->gridWidth) {
        idx = self->tileY * self->source->gridWidth + col;
        for (i = 0; i <= 3; i++) {
            if (i + self->tileY < self->source->gridHeight) {
                u16 *dest = self->ring + ((self->subY + i + 4) & 3) * 0x200 + ((self->subX + 4) & 3) * 0x10;
                u16 id = self->source->chunkGrid[idx];
                idx += self->source->gridWidth;
                BgStreamer_DecodeChunk(self, id, dest);
            }
        }
    }
}

void BgStreamer_Scroll(struct bg_streamer *self, const s32 *worldpos)
{
    s32 newX = worldpos[0] >> 7;
    s32 newY = worldpos[1] >> 6;
    s32 oldX = self->tileX;
    s32 oldY = self->tileY;

    if (newX > oldX) {
        BgStreamer_StreamColumn(self, oldX + 4);
        self->subX = (self->subX + 1) & 3;
    } else if (newX < oldX) {
        self->subX = (self->subX - 1) & 3;
        BgStreamer_StreamColumn(self, oldX - 1);
    }
    self->tileX = newX;

    if (newY > oldY) {
        BgStreamer_StreamRow(self, oldY + 4);
        self->subY = (self->subY + 1) & 3;
    } else if (newY < oldY) {
        self->subY = (self->subY - 1) & 3;
        BgStreamer_StreamRow(self, oldY - 1);
    }
    self->tileY = newY;
}

u16 *BgStreamer_GetColumn(struct bg_streamer *self, s32 x, s32 y, s32 *rowOut)
{
    s32 col = (x - self->tileX * 16 + self->subX * 16) & (BG_STREAM_RING_COLS - 1);
    s32 row = (y - self->tileY * 8 + self->subY * 8) & (BG_STREAM_RING_ROWS - 1);
    *rowOut = row;
    return &self->ring[col];
}

u16 *BgStreamer_GetRow(struct bg_streamer *self, s32 x, s32 y, s32 *colOut)
{
    s32 col = (x - self->tileX * 16 + self->subX * 16) & (BG_STREAM_RING_COLS - 1);
    s32 row = (y - self->tileY * 8 + self->subY * 8) & (BG_STREAM_RING_ROWS - 1);
    *colOut = col;
    return &self->ring[row * BG_STREAM_RING_COLS];
}

u16 BgStreamer_GetCell(struct bg_streamer *self, s32 x, s32 y)
{
    s32 col = (x - self->tileX * 16 + self->subX * 16) & (BG_STREAM_RING_COLS - 1);
    s32 row = (y - self->tileY * 8 + self->subY * 8) & (BG_STREAM_RING_ROWS - 1);
    return self->ring[(row << 6) + col];
}

void BgStreamer_Fill(struct bg_streamer *self, const s32 *pos)
{
    s32 j, i;

    self->subX = 0;
    self->subY = 0;
    self->tileX = pos[0] >> 7;
    self->tileY = pos[1] >> 6;
    for (j = 0; j <= 3; j++) {
        if (j + self->tileY < self->source->gridHeight) {
            s32 rowBase = 0x40 * (j << 3);
            for (i = 0; i <= 3; i++) {
                s32 x = i + self->tileX;
                if (x < self->source->gridWidth) {
                    u16 id = self->source->chunkGrid[(self->tileY + j) * self->source->gridWidth + x];
                    BgStreamer_DecodeChunk(self, id, &self->ring[rowBase + 0x10 * i]);
                }
            }
        }
    }
}

void BgStreamer_SetSource(struct bg_streamer *self, const struct level_layer_desc *src)
{
    self->source = src;
    self->widthTiles = src->widthTiles;
    self->heightTiles = src->heightTiles;
    self->records = (const u16 *)((u8 *)gLevelLayers->asset + src->assetOffset);
}

void BgStreamer_Destroy(struct bg_streamer *self)
{
    if (self->ring != NULL)
        mem_free(self->ring);
}

void BgStreamer_Init(struct bg_streamer *self)
{
    self->ring = (u16 *)mem_alloc(0x800 * sizeof(u16), MEM_HEAP_EWRAM);
}

s32 BgStreamer_GetHeight(struct bg_streamer *self) { return self->heightTiles; }
s32 BgStreamer_GetWidth(struct bg_streamer *self) { return self->widthTiles; }
void BgStreamer_SetSizeVec(struct bg_streamer *self, const s32 *size) { self->widthTiles = size[0]; self->heightTiles = size[1]; }
void BgStreamer_SetSize(struct bg_streamer *self, s32 w, s32 h) { self->widthTiles = w; self->heightTiles = h; }
