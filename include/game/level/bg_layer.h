#ifndef GUARD_GAME_LEVEL_BG_LAYER_H
#define GUARD_GAME_LEVEL_BG_LAYER_H

#include "core.h"
#include "engine/util/math_util.h"
#include "game/entities/entity.h"

/* Estructuras del Subsistema de Capas de Fondo, Streaming RLE/Delta, Pool de Tiles y Caché de Colisión */

#define CHUNK_TOKEN_FILL  0x8000
#define CHUNK_TOKEN_DELTA 0x4000

#define BG_STREAM_RING_COLS 64
#define BG_STREAM_RING_ROWS 32

#define TILE_SLOT_NONE 0x200

#define CAMERA_MODE_FACING      1
#define CAMERA_MODE_DIRECTIONAL 2
#define CAMERA_MODE_STILL       3

#define CAMERA_LOOK_AHEAD_X        (INT_TO_Q8(DISPLAY_WIDTH) / 6)
#define CAMERA_LOOK_AHEAD_Y        (INT_TO_Q8(DISPLAY_HEIGHT) / 6)
#define CAMERA_LOOK_AHEAD_STEP     0x100
#define CAMERA_FACING_LOOK_AHEAD_X 0x1276
#define CAMERA_FACING_OFFSET_Y     (-0x1000)

#define TERRAIN_TYPE_NONE         0
#define TERRAIN_TYPE_LAST_HEIGHTS 0x23

#define TERRAIN_MODE_DOWN  0
#define TERRAIN_MODE_RIGHT 1
#define TERRAIN_MODE_UP    2
#define TERRAIN_MODE_LEFT  3

#define TERRAIN_FLAG_OPEN_RIGHT 1
#define TERRAIN_FLAG_OPEN_LEFT  2
#define TERRAIN_FLAG_OPEN_UP    4
#define TERRAIN_FLAG_OPEN_DOWN  8

struct level_layer_desc {
    s32 widthTiles;
    s32 heightTiles;
    s32 gridWidth;
    s32 gridHeight;
    s32 scaleX;
    s32 scaleY;
    u32 assetOffset;
    const void *tileData;
    u16 cnt;
    u16 pad;
    const u16 *chunkGrid;
};

struct bg_streamer {
    const struct level_layer_desc *source;
    const u16 *records;
    u16 *ring;
    s32 tileX;
    s32 tileY;
    u8 subX;
    u8 subY;
    u8 pad_16[2];
    s32 widthTiles;
    s32 heightTiles;
    const void *vtable;
};

struct bg_layer_base {
    s32 x;
    s32 y;
    s32 maxX;
    s32 maxY;
    s32 widthPx;
    s32 heightPx;
    s32 widthTiles;
    s32 heightTiles;
    s32 scaleX;
    s32 scaleY;
    u8 enabled;
    u8 pad_29[3];
    struct bg_streamer *streamer;
    const void *vtable;
};

struct tile_slot_pool {
    u32 vramBase;
    u32 srcBase;
    u16 refCount[0x200];
    u16 slotForTile[0x2000];
    u16 freeSlots[0x200];
    s32 freeTop;
};

struct bg_layer {
    struct bg_layer_base base;
    union bgcnt cnt;
    u16 pad_36;
    vu16 *cntReg;
    s32 rowLo;
    s32 rowHi;
    s32 colLo;
    s32 colHi;
    u16 *screen;
    const void *tileData;
    u16 hofs;
    u16 vofs;
    vu32 *ofsReg;
    struct tile_slot_pool *pool;
};

struct tile_cache {
    const struct level_layer_desc *source;
    void *decodeBase;
    s32 widthPx;
    s32 heightPx;
    s32 widthTiles;
    s32 heightTiles;
    s32 width;
    s32 height;
    u8 buf[16][0x100];
    s32 id[16];
    s32 nextSlot;
};

struct level_layers {
    s32 maxScrollX;
    s32 maxScrollY;
    s32 scrollX;
    s32 scrollY;
    struct bg_layer *layer0;
    struct bg_layer *layers[3];
    struct tile_cache *tiles;
    void *asset;
    u8 assetOwned;
    u8 kind;
    u8 probeFlag;
    u8 raiseObjPriority;
};

struct camera_follow {
    s32 x;
    s32 y;
    s32 vx;
    s32 vy;
    struct sprite_obj *target;
    s32 mode;
};

#endif /* GUARD_GAME_LEVEL_BG_LAYER_H */
