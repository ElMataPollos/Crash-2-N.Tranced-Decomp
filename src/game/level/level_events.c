#include "core.h"
#include "engine/sys/memory.h"
#include "engine/audio/sound.h"
#include "game/level/level_events.h"

/*
 * level_events.c - Eventos de nivel, IWRAM thunks y cálculo de terreno 3D
 * Reconstrucción 1:1 exacta para Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Funciones asignadas (0x0804bb48 - 0x0804df30):
 *   - 0x0804bb48: LevelEvent_Destroy
 *   - 0x0804bbe6: thunk_EXT_FUN_03000e40
 *   - 0x0804bbea: thunk_EXT_FUN_03000ed8
 *   - 0x0804bc00: LevelEvent_ExecuteCallback
 *   - 0x0804bc30: thunk_EXT_FUN_030017bc
 *   - 0x0804bc34: thunk_EXT_FUN_03001858
 *   - 0x0804bc38: thunk_EXT_FUN_030018fc
 *   - 0x0804bc58: thunk_EXT_FUN_03001998
 *   - 0x0804bc5c: LevelEvent_SetState
 *   - 0x0804bc66: thunk_EXT_FUN_03001d80
 *   - 0x0804bc78: LevelEvent_SetGlobalContext
 *   - 0x0804bc98: thunk_EXT_FUN_030020ac
 *   - 0x0804bc9c: thunk_EXT_FUN_03002144
 *   - 0x0804d7a0: Level_EvaluateTileHeight
 *   - 0x0804dcc8: Level_SampleTerrainHeight
 *   - 0x0804dd60: Level_EvaluateTileNormal
 *   - 0x0804df30: Level_SampleTerrainNormal
 */

#define LEVEL_EVENT_CONTEXT_RAM 0x03001eb0
#define TILE_SIZE_3D            0x3000
#define TILE_HALF_SIZE_3D       0x1800
#define ROT_45_DEG_SCALE        23170  /* 0x5a82: cos(45 deg) * 32768 */

extern struct Level3DTerrain * const * const gLevel3DTerrain;
extern s32 Level_SampleVertexHeight(s32 localX, s32 localY, const struct Tile3DVertex *v, s32 h0);
extern void Level_ComputeVertexNormal(struct Vector3 *outNormal, s32 localX, s32 localY, s32 normalY);
extern void Vector3_NormalizeQ30_Audio(struct Vector3 *vec);

/* 0x0804bb48: Destructor de descriptores de eventos dinámicos de nivel */
void LevelEvent_Destroy(struct LevelEventResources *self, u32 flags)
{
    if (self->buffer3 != NULL) {
        mem_free(self->buffer3);
    }
    if (self->buffer2 != NULL) {
        mem_free(self->buffer2);
    }
    if (self->buffer1 != NULL) {
        mem_free(self->buffer1);
    }
    if (flags & 1) {
        mem_free(self);
    }
}

/* 0x0804bbe6: IWRAM Thunk a 0x03000e40 */
void thunk_EXT_FUN_03000e40(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bbf4;
    func();
}

/* 0x0804bbea: IWRAM Thunk a 0x03000ed8 */
void thunk_EXT_FUN_03000ed8(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bbf8;
    func();
}

/* 0x0804bc00: Salto a callback de evento en IWRAM (0x03001384) */
void LevelEvent_ExecuteCallback(void *param)
{
    typedef void (*IwramFunc)(void *);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc18;
    func(param);
}

/* 0x0804bc30: IWRAM Thunk a 0x030017bc */
void thunk_EXT_FUN_030017bc(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc4c;
    func();
}

/* 0x0804bc34: IWRAM Thunk a 0x03001858 */
void thunk_EXT_FUN_03001858(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc50;
    func();
}

/* 0x0804bc38: IWRAM Thunk a 0x030018fc */
void thunk_EXT_FUN_030018fc(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc54;
    func();
}

/* 0x0804bc58: IWRAM Thunk a 0x03001998 */
void thunk_EXT_FUN_03001998(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc6c;
    func();
}

/* 0x0804bc5c: Establece estado de evento en IWRAM (0x03001a6c) */
void LevelEvent_SetState(u32 state)
{
    typedef void (*IwramFunc)(u32);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc70;
    func(state);
}

/* 0x0804bc66: IWRAM Thunk a 0x03001d80 */
void thunk_EXT_FUN_03001d80(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bc74;
    func();
}

/* 0x0804bc78: Registra el contexto global de evento en 0x03001eb0 */
void LevelEvent_SetGlobalContext(void *context)
{
    *(void **)LEVEL_EVENT_CONTEXT_RAM = context;
}

/* 0x0804bc98: IWRAM Thunk a 0x030020ac */
void thunk_EXT_FUN_030020ac(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bca4;
    func();
}

/* 0x0804bc9c: IWRAM Thunk a 0x03002144 */
void thunk_EXT_FUN_03002144(void)
{
    typedef void (*IwramFunc)(void);
    IwramFunc func = (IwramFunc)*(const uintptr_t *)0x0804bca8;
    func();
}

/* 0x0804d7a0: Transforma las coordenadas locales según la orientación de la baldosa (0..12) */
void Level_EvaluateTileHeight(u32 kind, s32 *localX, s32 *localY)
{
    s32 x, y, tempX, tempY, resX, resY;

    if (kind > 12) {
        return;
    }

    switch (kind) {
    case 0:
    case 8:
        /* Identidad: sin rotación */
        break;

    case 1:
        /* Rotación 90 grados */
        tempX = *localX;
        *localX = TILE_SIZE_3D - *localY;
        *localY = tempX;
        break;

    case 2:
        /* Rotación 180 grados */
        *localX = TILE_SIZE_3D - *localX;
        *localY = TILE_SIZE_3D - *localY;
        break;

    case 3:
        /* Rotación 270 grados */
        tempX = *localX;
        *localX = *localY;
        *localY = TILE_SIZE_3D - tempX;
        break;

    case 4:
        /* Reflexión diagonal (intercambio de ejes) */
        tempX = *localX;
        *localX = *localY;
        *localY = tempX;
        break;

    case 5:
        /* Reflexión vertical */
        *localY = TILE_SIZE_3D - *localY;
        break;

    case 6:
        /* Rotación y reflexión secundaria */
        tempX = *localX;
        *localX = TILE_SIZE_3D - *localY;
        *localY = TILE_SIZE_3D - tempX;
        break;

    case 7:
        /* Reflexión horizontal */
        *localX = TILE_SIZE_3D - *localX;
        break;

    case 9:
        /* Rotación diagonal de 45 grados */
        x = *localX;
        y = *localY;
        resX = (x + y - TILE_SIZE_3D) * ROT_45_DEG_SCALE;
        if (resX < 0) {
            resX += 0x7fff;
        }
        *localX = (resX >> 15) + TILE_HALF_SIZE_3D;

        resY = (y - x) * ROT_45_DEG_SCALE;
        if (resY < 0) {
            resY += 0x7fff;
        }
        *localY = (resY >> 15) + TILE_HALF_SIZE_3D;
        break;

    case 10:
        /* Rotación diagonal inversa de 45 grados centrada */
        x = *localX - TILE_HALF_SIZE_3D;
        y = *localY - TILE_HALF_SIZE_3D;
        resX = (y * ROT_45_DEG_SCALE) - (x * ROT_45_DEG_SCALE);
        if (resX < 0) {
            resX += 0x7fff;
        }
        *localX = (resX >> 15) + TILE_HALF_SIZE_3D;

        resY = -(y * ROT_45_DEG_SCALE) - (x * ROT_45_DEG_SCALE);
        if (resY < 0) {
            resY += 0x7fff;
        }
        *localY = (resY >> 15) + TILE_HALF_SIZE_3D;
        break;

    case 11:
        /* Rotación diagonal alternativa */
        x = *localX;
        y = *localY;
        resX = -((x + y - TILE_SIZE_3D) * ROT_45_DEG_SCALE);
        if (resX < 0) {
            resX += 0x7fff;
        }
        *localX = (resX >> 15) + TILE_HALF_SIZE_3D;

        resY = -((y - x) * ROT_45_DEG_SCALE);
        if (resY < 0) {
            resY += 0x7fff;
        }
        *localY = (resY >> 15) + TILE_HALF_SIZE_3D;
        break;

    case 12:
        /* Espejo diagonal */
        x = *localX;
        y = *localY;
        resX = (x + y - TILE_SIZE_3D) * ROT_45_DEG_SCALE;
        if (resX < 0) {
            resX += 0x7fff;
        }
        *localX = (resX >> 15) + TILE_HALF_SIZE_3D;

        resY = (x - y) * ROT_45_DEG_SCALE;
        if (resY < 0) {
            resY += 0x7fff;
        }
        *localY = (resY >> 15) + TILE_HALF_SIZE_3D;
        break;
    }
}

/* 0x0804dcc8: Muestrea la cota de terreno 3D en la posición (x, y) */
s32 Level_SampleTerrainHeight(s32 x, s32 y)
{
    s32 tileX = IwramThunk_Vector3Transform(x);
    s32 tileY = IwramThunk_Vector3Transform(y);
    s32 localX = x - tileX * TILE_SIZE_3D;
    s32 localY = y - tileY * TILE_SIZE_3D;
    struct Level3DTerrain *terrain = *gLevel3DTerrain;
    u16 tileIndex = terrain->tileIndices[tileY * terrain->width + tileX];
    const struct Tile3DDef *tileDef = &terrain->tileDefs[tileIndex];
    const struct Tile3DVertex *vertex;
    s32 elev;

    Level_EvaluateTileHeight(tileDef->kind, &localX, &localY);

    vertex = &terrain->vertices[tileDef->vertexIndex];
    if (tileDef->kind == 8) {
        elev = Level_SampleVertexHeight(x, y, vertex, vertex->height0);
    } else {
        elev = Level_SampleVertexHeight(localX, localY, vertex, vertex->height0);
    }

    return tileDef->baseHeight + elev;
}

/* 0x0804dd60: Calcula el vector normal de una baldosa 3D según su orientación */
void Level_EvaluateTileNormal(struct Vector3 *outNormal, s32 localX, s32 localY, const struct Tile3DDef *tileDef)
{
    s32 lx = localX;
    s32 ly = localY;
    struct Level3DTerrain *terrain = *gLevel3DTerrain;
    const struct Tile3DVertex *v = &terrain->vertices[tileDef->vertexIndex];
    s32 nx, ny, nz;

    Level_EvaluateTileHeight(tileDef->kind, &lx, &ly);
    Level_ComputeVertexNormal(outNormal, lx, ly, v->normalY);

    nx = outNormal->x;
    ny = outNormal->y;
    nz = outNormal->z;

    if (tileDef->kind > 12) {
        return;
    }

    switch (tileDef->kind) {
    case 0:
    case 8:
        break;

    case 1:
        outNormal->x = ny;
        outNormal->y = -nx;
        break;

    case 2:
        outNormal->x = -nx;
        outNormal->y = -ny;
        break;

    case 3:
        outNormal->x = -ny;
        outNormal->y = nx;
        break;

    case 4:
        outNormal->x = ny;
        outNormal->y = nx;
        break;

    case 5:
        outNormal->y = -ny;
        break;

    case 6:
        outNormal->x = -ny;
        outNormal->y = -nx;
        break;

    case 7:
        outNormal->x = -nx;
        break;

    case 9:
        {
            s32 qx = (nx < 0) ? (nx + 0xff) >> 8 : nx >> 8;
            s32 qy = (ny < 0) ? (ny + 0xff) >> 8 : ny >> 8;
            s32 qz = (nz < 0) ? (nz + 0xff) >> 8 : nz >> 8;
            outNormal->x = (qx * 181) - (qy * 181);
            outNormal->y = (qy * 181) + (qz * 181);
        }
        break;

    case 10:
        {
            s32 qx = (nx < 0) ? (nx + 0xff) >> 8 : nx >> 8;
            s32 qy = (ny < 0) ? (ny + 0xff) >> 8 : ny >> 8;
            s32 qz = (nz < 0) ? (nz + 0xff) >> 8 : nz >> 8;
            outNormal->x = -((qx + qy) * 181);
            outNormal->y = -((qy - qz) * 181);
        }
        break;

    case 11:
        {
            s32 qx = (nx < 0) ? (nx + 0xff) >> 8 : nx >> 8;
            s32 qy = (ny < 0) ? (ny + 0xff) >> 8 : ny >> 8;
            s32 qz = (nz < 0) ? (nz + 0xff) >> 8 : nz >> 8;
            outNormal->x = -(qx * 181) + (qy * 181);
            outNormal->y = -(qy * 181) - (qz * 181);
        }
        break;

    case 12:
        {
            s32 qx = (nx < 0) ? (nx + 0xff) >> 8 : nx >> 8;
            s32 qy = (ny < 0) ? (ny + 0xff) >> 8 : ny >> 8;
            s32 qz = (nz < 0) ? (nz + 0xff) >> 8 : nz >> 8;
            outNormal->x = (qx + qy) * 181;
            outNormal->y = (qy - qz) * 181;
        }
        break;
    }
}

/* 0x0804df30: Muestrea el vector normal normalizado del terreno 3D en (x, y) */
void Level_SampleTerrainNormal(struct Vector3 *outNormal, s32 x, s32 y)
{
    s32 tileX = IwramThunk_Vector3Transform(x);
    s32 tileY = IwramThunk_Vector3Transform(y);
    s32 localX = x - tileX * TILE_SIZE_3D;
    s32 localY = y - tileY * TILE_SIZE_3D;
    struct Level3DTerrain *terrain = *gLevel3DTerrain;
    u16 tileIndex = terrain->tileIndices[tileY * terrain->width + tileX];
    const struct Tile3DDef *tileDef = &terrain->tileDefs[tileIndex];
    s32 nx, ny, absX, absY, maxAbs, shiftVal, scale;

    Level_EvaluateTileNormal(outNormal, localX, localY, tileDef);

    nx = outNormal->x;
    ny = outNormal->y;
    absX = (nx < 0) ? -nx : nx;
    absY = (ny < 0) ? -ny : ny;
    maxAbs = (absY < absX) ? absX : absY;

    shiftVal = maxAbs >> 20;
    if (shiftVal == 0) {
        shiftVal = 1;
    }

    scale = 0x400 / (((shiftVal < 0) ? -shiftVal : shiftVal) + 1);

    outNormal->x *= scale;
    outNormal->y *= scale;
    outNormal->z *= scale;

    Vector3_NormalizeQ30_Audio(outNormal);
}
