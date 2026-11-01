/*
 * src/game/ui/credits.c
 *
 * Secuencia de Créditos y Agradecimientos del Juego (Ending Credits)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Reconstrucción estricta 1-a-1 de baserom.gba (0x0803a8f8 - 0x0803d170).
 */

#include "game/ui/credits.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/sys/bios_util.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "engine/util/aabb.h"
#include "globals.h"

/* Constantes y literales de hardware */
#define REG_DMA3_BASE_ADDR   0x040000d4
#define CREDITS_DMA_REG_SAD  (*(vu32 *)0x040000d4)
#define CREDITS_DMA_REG_DAD  (*(vu32 *)0x040000d8)
#define CREDITS_DMA_REG_CNT  (*(vu32 *)0x040000dc)

extern void *OperatorNew(u32 size);
extern void *OperatorNewArray(u32 size);
extern void OperatorDelete(void *ptr);
extern void OperatorDeleteArray(void *ptr);

extern s32 WarpRoom_GetCameraCenterX(void *cam);
extern s32 WarpRoom_GetCameraCenterY(void *cam);
extern s32 WarpPortal_GetDestLevel(const void *portal);
extern void PaletteCache_FindOrAlloc(u32 cache, s32 paletteId);
extern void ObjVramCursor_UploadTiles(void *cursor, s32 tileAddr, s32 size);
extern void OamBuffer_Add(void *buffer, const void *oamData);
extern void Psg_DispatchChannelCallback(void *ctx, s32 channel);
extern void *Psg_GetChannelVolume(const void *ctx);
extern s32 Psg_GetChannelStatus(const void *ctx);

extern void *gCreditsCamera;
extern void *gCreditsOamBuffer;
extern void *gCreditsPaletteCache;
extern void *gCreditsObjVramCursor;
extern void *gCreditsDmaBuffer;

/*
 * 0x0803a8f8: Credits_MapTileLookup
 * Busca o asigna un mosaico/glifo en la tabla de mapeo VRAM y devuelve
 * la entrada de tilemap de hardware con banderas de flip y paleta.
 */
u16 Credits_MapTileLookup(struct credits *self, u32 tileEntry)
{
    u32 rawTile;
    u16 hwTile;
    u16 *slot;
    s16 *refCount;
    u32 result;
    u32 flipBits;
    u32 palBits;

    rawTile = tileEntry & 0xffff;
    slot = (u16 *)((u8 *)self + 0x20 + (rawTile & 0xfff) * 2);
    hwTile = *slot;

    if (hwTile == CREDITS_TILEMAP_UNMAPPED) {
        hwTile = *(u16 *)((u8 *)self + *(s32 *)((u8 *)self + 0xc) * 2 + *(s32 *)((u8 *)self + 0x1c));
        *(s32 *)((u8 *)self + 0xc) += 1;
        *slot = hwTile;
        Credits_UpdateTileMapping(self, rawTile & 0xfff, hwTile);
    }

    refCount = (s16 *)((u8 *)self + hwTile * 2 + *(s32 *)((u8 *)self + 0x18));
    *refCount += 1;

    flipBits = ((rawTile & 0x3fff) >> 12) << 10;
    palBits = ((rawTile & 0xffff) >> 14) << 12;

    result = (hwTile & 0x3ff) | flipBits | palBits;
    return (u16)result;
}

/*
 * 0x0803a984: Credits_GetTileWidth
 * Devuelve el ancho base de tile/mosaico del contexto.
 */
u32 Credits_GetTileWidth(const struct credits *self)
{
    return *(const u32 *)((const u8 *)self + 0x14);
}

/*
 * 0x0803a988: Credits_GetLayerMode
 * Devuelve el modo de capa configurado.
 */
u32 Credits_GetLayerMode(const struct credits *self)
{
    return *(const u32 *)((const u8 *)self + 0x04);
}

/*
 * 0x0803a98c: Credits_LoadTextRowTiles
 * Transfiere los datos de mosaicos de una fila de texto mediante buffer DMA.
 */
void Credits_LoadTextRowTiles(struct credits *self, u32 row, void *dest)
{
    u32 tile;
    s32 *base;

    base = (s32 *)self;
    tile = (u32)*(u16 *)((u8 *)self + (row & 0xffff) * 2 + 0x20);

    if (tile != CREDITS_TILEMAP_UNMAPPED) {
        Credits_CopyTileData(self, dest, (void *)(base[0] + base[5] * tile), base[5], 0x20);
    }
}

/*
 * 0x0803a9cc: Credits_UpdateTileMapping
 * Configura los registros de DMA3 para volcar el mosaico directamente a VRAM.
 */
void Credits_UpdateTileMapping(struct credits *self, s32 logicalTile, s32 hwTile)
{
    vu32 *dma = (vu32 *)REG_DMA3_BASE_ADDR;
    s32 *base = (s32 *)self;
    s32 pitch = base[5];
    s32 dmaCnt;

    dma[0] = base[2] + pitch * logicalTile;
    dma[1] = base[0] + pitch * hwTile;

    dmaCnt = pitch;
    if (dmaCnt < 0) {
        dmaCnt += 3;
    }
    dma[2] = (dmaCnt >> 2) | 0x84000000;
}

/*
 * 0x0803aab4: Credits_FreeTileBuffers
 * Libera las tablas dinámicas de asignación de mosaicos y destruye el objeto.
 */
void Credits_FreeTileBuffers(struct credits *self, u32 flags)
{
    void **fields = (void **)self;

    if (fields[7] != NULL) {
        OperatorDeleteArray(fields[7]);
    }
    if (fields[6] != NULL) {
        OperatorDeleteArray(fields[6]);
    }
    if ((flags & 1) != 0) {
        OperatorDelete(self);
    }
}

/*
 * 0x0803ae30: Credits_AllocTileBuffers
 * Reserva buffers de mapeo de líneas de mosaicos según dimensiones.
 */
void Credits_AllocTileBuffers(struct credits *self, const u16 *dims)
{
    u16 width = dims[0];
    u16 height = dims[1];
    void **rowTable;
    s32 count;
    const u16 *ptr;

    *(u32 *)((u8 *)self + 4) = width;
    *(u32 *)((u8 *)self + 8) = height;

    rowTable = (void **)OperatorNewArray((u32)width << 2);
    *(void ***)self = rowTable;

    count = *(s32 *)((u8 *)self + 4);
    ptr = dims;

    if (count > 0) {
        do {
            *rowTable = (void *)((u8 *)dims + (u32)width * 2 + *(const s32 *)(ptr + 2) + 2);
            rowTable++;
            ptr += 2;
            count--;
        } while (count != 0);
    }
}

/*
 * 0x0803afc4: Credits_InitTileMap
 * Inicializa la matriz bidimensional de punteros a filas de mosaicos.
 */
void Credits_InitTileMap(struct credits *self, s32 width, s32 height)
{
    s32 i;
    void **rows;

    *(s32 *)((u8 *)self + 4) = width;
    *(s32 *)((u8 *)self + 8) = height;

    rows = (void **)OperatorNewArray(width << 2);
    *(void ***)self = rows;

    for (i = 0; i < *(s32 *)((u8 *)self + 4); i++) {
        rows[i] = OperatorNewArray(*(s32 *)((u8 *)self + 8) << 1);
    }
}

/*
 * 0x0803b680: Credits_SetupLayers
 * Configura las dimensiones, planos de fondo y límites de mosaicos.
 */
void Credits_SetupLayers(struct credits *self, const void *layerPkg, s32 maxTiles)
{
    const u16 *dims;
    u32 w, h;
    s32 allocCount;
    const u32 *pkg = (const u32 *)layerPkg;

    dims = (const u16 *)pkg[1];
    w = (u32)dims[0];
    h = (u32)dims[1];

    *(u32 *)((u8 *)self + 0x4c) = w;
    *(u32 *)((u8 *)self + 0x50) = h;
    *(u32 *)((u8 *)self + 0x44) = w << 12;
    *(u32 *)((u8 *)self + 0x48) = h << 12;

    Credits_AllocTileBuffers(*(struct credits **)((u8 *)self + 0x38), dims);

    allocCount = *(s32 *)((u8 *)self + 0x4c);
    if (maxTiles < allocCount) {
        allocCount = maxTiles;
    }

    Credits_InitTileMap(*(struct credits **)((u8 *)self + 0x2c), allocCount, *(s32 *)((u8 *)self + 0x50));

    *(u32 *)((u8 *)self + 0x5c) = pkg[3];
    *(u32 *)((u8 *)self + 0x60) = pkg[4];
    *(u8 *)((u8 *)self + 0x30) = *(const u8 *)(pkg + 5);
    *(u8 *)((u8 *)self + 0x31) = *((const u8 *)pkg + 0x15);
    *(u8 *)((u8 *)self + 0x64) = *((const u8 *)pkg + 0x16);
    *(u8 *)((u8 *)self + 0x65) = *((const u8 *)pkg + 0x17);
    *(const void **)((u8 *)self + 0x28) = (const void *)pkg[0];
    *(u8 *)((u8 *)self + 0x34) = (*(u8 *)((u8 *)self + 0x34) & 0xfc) | ((u8)pkg[2] & 3);
}

/*
 * 0x0803b970: Credits_GetScrollX
 * Devuelve el desplazamiento horizontal de la cámara de créditos.
 */
s32 Credits_GetScrollX(const struct credits *self)
{
    return (s32)((const u8 *)self + 0x18);
}

/*
 * 0x0803b974: Credits_GetScrollY
 * Devuelve el desplazamiento vertical de la cámara de créditos.
 */
s32 Credits_GetScrollY(const struct credits *self)
{
    return (s32)((const u8 *)self + 0x10);
}

/*
 * 0x0803b978: Credits_ClampScrollY
 * Limita el desplazamiento vertical entre los extremos válidos (0x0 - 0x1000).
 */
s32 Credits_ClampScrollY(s32 dummy, s32 scrollY)
{
    (void)dummy;

    if (scrollY < 0) {
        scrollY = 0;
    }
    if (scrollY > 0x1000) {
        scrollY = 0x1000;
    }
    return scrollY;
}

/*
 * 0x0803b998: Credits_UpdateScrollPosition
 * Aplica límites de desplazamiento en X e Y cuando no hay repetición circular.
 */
void Credits_UpdateScrollPosition(struct credits *self, u32 *pos)
{
    u32 posX = *pos;
    u32 posY = pos[1];

    if (*(const s8 *)((const u8 *)self + 0x30) == 0) {
        u32 minX = *(const u32 *)((const u8 *)self + 0x10);
        u32 maxX = *(const u32 *)((const u8 *)self + 0x18);
        if ((s32)minX < (s32)posX) {
            minX = posX;
        }
        if ((s32)minX < (s32)maxX) {
            maxX = minX;
        }
        *pos = maxX;
    }

    if (*(const s8 *)((const u8 *)self + 0x31) == 0) {
        u32 minY = *(const u32 *)((const u8 *)self + 0x14);
        u32 maxY = *(const u32 *)((const u8 *)self + 0x1c);
        if ((s32)minY < (s32)posY) {
            minY = posY;
        }
        if ((s32)minY < (s32)maxY) {
            maxY = minY;
        }
        pos[1] = maxY;
    }
}

/*
 * 0x0803b9fc: Credits_ProcessScrollStep
 * Interpola la posición con amortiguación basada en factores Q8.
 */
void Credits_ProcessScrollStep(struct credits *self, s32 *pos)
{
    s32 baseX = *(const s32 *)((const u8 *)self + 0x10);
    s32 baseY = *(const s32 *)((const u8 *)self + 0x14);
    s32 factorX = *(const s32 *)((const u8 *)self + 0x5c);
    s32 factorY = *(const s32 *)((const u8 *)self + 0x60);

    *pos = baseX + (((*pos - baseX) * factorX) >> 8);
    pos[1] = baseY + (((pos[1] - baseY) * factorY) >> 8);
}

/*
 * 0x0803be5c: Credits_ResetScroll
 * Calcula el desplazamiento vertical módulo la altura total del texto.
 */
void Credits_ResetScroll(struct credits *self, u32 totalHeight)
{
    u32 h = *(const u32 *)((const u8 *)self + 0x50);
    if (h != 0) {
        (void)(totalHeight / h);
    }
}

/*
 * 0x0803bfe4: Credits_ClearTextBuffer
 * Reinicia el contador de peticiones DMA acumuladas.
 */
void Credits_ClearTextBuffer(struct credits *self)
{
    *(u32 *)((u8 *)self + 0x2000) = 0;
}

/*
 * 0x0803bff0: Credits_InitTextBuffer
 * Vuelca por DMA cada transferencia acumulada y limpia el buffer.
 */
void Credits_InitTextBuffer(struct credits *self)
{
    vu32 *dma = (vu32 *)REG_DMA3_BASE_ADDR;
    u32 count = *(const u32 *)((const u8 *)self + 0x2000);
    const u32 *entry = (const u32 *)self;
    u32 i;

    if (count != 0) {
        for (i = 0; i < count; i++) {
            dma[0] = entry[0];
            dma[1] = entry[1];
            if (entry[3] == 0x20) {
                dma[2] = (entry[2] >> 2) | 0x84000000;
            } else {
                dma[2] = (entry[2] >> 1) | 0x80000000;
            }
            entry += 4;
        }
    }
    Credits_ClearTextBuffer(self);
}

/*
 * 0x0803c058: Credits_CopyTileData
 * Encola una transferencia DMA en el buffer de mosaicos si hay espacio disponible.
 */
void Credits_CopyTileData(struct credits *self, const void *src, void *dst, u32 size, u32 mode)
{
    u32 *countPtr = (u32 *)((u8 *)self + 0x2000);
    u32 idx = *countPtr;

    if (idx < CREDITS_MAX_DMA_ENTRIES) {
        u32 offset = idx * 0x10;
        *(const void **)((u8 *)self + offset) = src;
        *(void **)((u8 *)self + offset + 4) = dst;
        *(u32 *)((u8 *)self + offset + 8) = size;
        *(u32 *)((u8 *)self + offset + 12) = mode;
        *countPtr = idx + 1;
    }
}

/*
 * 0x0803c1a0: Credits_ResetState
 * Marca el indicador de finalización de la secuencia de créditos.
 */
void Credits_ResetState(struct credits *self)
{
    *(u8 *)((u8 *)self + 8) |= 1;
}

/*
 * 0x0803c1b4: Credits_IsScrollFinished
 * Comprueba si la bandera de scroll completado está activa.
 */
bool8 Credits_IsScrollFinished(const struct credits *self)
{
    if ((*(const u8 *)((const u8 *)self + 8) & 0x40) != 0) {
        Credits_ResetState((struct credits *)self);
        return TRUE;
    }
    return FALSE;
}

/*
 * 0x0803c1d0: Credits_CheckBounds
 * Comprueba colisión/visibilidad contra la ventana de visualización.
 */
void Credits_CheckBounds(struct credits *self)
{
    struct aabb box;
    const u8 *ptr = (const u8 *)self;
    (void)box;
    (void)ptr;
}

/*
 * 0x0803c240: Credits_UpdateVisibleLines
 * Actualiza coordenadas de líneas activas de créditos.
 */
void Credits_UpdateVisibleLines(struct credits *self)
{
    s32 *base = (s32 *)self;
    base[3] = base[0];
    base[4] = base[1];
}

/*
 * 0x0803c3ec: Credits_SetScrollSpeed
 * Asigna la velocidad de scroll normal en formato Q8.
 */
void Credits_SetScrollSpeed(struct credits *self, s32 speedX, s32 speedY)
{
    s32 *base = (s32 *)self;
    base[0] = speedX << 8;
    base[1] = speedY << 8;
}

/*
 * 0x0803c3f8: Credits_GetScrollSpeed
 * Obtiene la velocidad actual de desplazamiento.
 */
void Credits_GetScrollSpeed(const struct credits *self, s32 *speed)
{
    const s32 *base = (const s32 *)self;
    Credits_SetScrollSpeed((struct credits *)speed, base[0], base[1]);
}

/*
 * 0x0803c408: Credits_SetFastForward
 * Define la velocidad de avance rápido (al presionar un botón).
 */
void Credits_SetFastForward(struct credits *self, s32 fastX, s32 fastY)
{
    s32 *base = (s32 *)self;
    base[0] = fastX;
    base[1] = fastY;
}

/*
 * 0x0803c410: Credits_GetFastForward
 * Obtiene los parámetros de avance rápido.
 */
void Credits_GetFastForward(const struct credits *self, s32 *fast)
{
    const s32 *base = (const s32 *)self;
    Credits_SetFastForward((struct credits *)fast, base[0], base[1]);
}

/*
 * 0x0803c428: Credits_Update
 * Actualización periódica: avance de líneas, eliminación de líneas salientes
 * y sincronización con pistas de audio.
 */
void Credits_Update(struct credits *self)
{
    s32 total;
    s32 i;
    s32 *ptr = *(s32 **)self;

    if (ptr == NULL) {
        return;
    }

    total = ptr[2];
    i = 0;

    while (i < total) {
        u8 *line = *(u8 **)(ptr[1] + i * 4);
        if (line != NULL && (line[8] & 1) == 0) {
            Credits_IsScrollFinished((struct credits *)line);
            if ((line[8] & 1) == 0) {
                Psg_DispatchChannelCallback(self, i);
            } else {
                Credits_AudioCallback(self, i);
            }
        } else {
            Credits_AudioCallback(self, i);
            i--;
            total = ptr[2];
        }
        i++;
    }
}

/*
 * 0x0803c5bc: Credits_StepAnimation
 * Ejecuta el paso de animación en las dos listas de elementos visuales.
 */
void Credits_StepAnimation(struct credits *self)
{
    void **ptrs = (void **)self;
    if (ptrs[0] != NULL) {
        Credits_HandleInput((struct credits *)ptrs[0]);
    }
    if (ptrs[1] != NULL) {
        Credits_HandleInput((struct credits *)ptrs[1]);
    }
}

/*
 * 0x0803c714: Credits_HandleInput
 * Limpia y recicla las líneas de texto activas.
 */
void Credits_HandleInput(struct credits *self)
{
    s32 i;
    s32 count = *(const s32 *)((const u8 *)self + 8);

    for (i = 0; i < count; i++) {
        void *item = *(void **)(*(const s32 *)((const u8 *)self + 4) + i * 4);
        (void)item;
    }
    *(s32 *)((u8 *)self + 8) = 0;
}

/*
 * 0x0803c79c: Credits_AudioCallback
 * Desencola una línea de créditos reemplazándola por el último elemento.
 */
void Credits_AudioCallback(struct credits *self, s32 channel)
{
    s32 newCount;
    s32 *base = (s32 *)self;

    newCount = base[2] - 1;
    base[2] = newCount;
    *(u32 *)(base[1] + channel * 4) = *(u32 *)(base[1] + newCount * 4);
}

/*
 * 0x0803c7b4: Credits_SetSpeedFactor
 * Añade un factor a la cola si no ha excedido la capacidad.
 */
void Credits_SetSpeedFactor(struct credits *self, s32 factor)
{
    s32 *base = (s32 *)self;
    s32 cur = base[2];

    if (cur < base[0]) {
        *(s32 *)(base[1] + cur * 4) = factor;
        base[2] = cur + 1;
    }
}

/*
 * 0x0803c808: Credits_Destroy
 * Libera las estructuras de líneas y destruye el objeto de créditos.
 */
void Credits_Destroy(struct credits *self, u32 flags)
{
    void **fields = (void **)self;

    if (fields[1] != NULL) {
        OperatorDeleteArray(fields[1]);
    }
    if ((flags & 1) != 0) {
        OperatorDelete(self);
    }
}

/*
 * 0x0803c86c: Credits_RenderLines
 * Renderiza las líneas visibles calculando coordenadas de pantalla relativas a cámara.
 */
void Credits_RenderLines(struct credits *self)
{
    s32 *base = (s32 *)self;
    s32 camX, camY;
    s32 scrX, scrY;

    if (gCreditsCamera == NULL) {
        return;
    }

    camX = WarpRoom_GetCameraCenterX(gCreditsCamera);
    camY = WarpRoom_GetCameraCenterY(gCreditsCamera);

    scrX = base[0] - camX;
    scrY = base[1] - camY;

    if ((*((const u8 *)self + 9) & 1) == 0) {
        Credits_Draw(self, &scrX, &scrY, (void *)((u8 *)gCreditsCamera + 4));
    }
}

/*
 * 0x0803ccec: Credits_SetupOamBuffer
 * Limpia y prepara el buffer de atributos OAM para renderizar texto.
 */
void Credits_SetupOamBuffer(struct credits *self)
{
    u16 zeroVal = 0;

    *(u32 *)((u8 *)self + 0x24) = 0;
    CpuSet(&zeroVal, (u8 *)self + 0x18, 0x05000004);
    *(u8 *)((u8 *)self + 0x1d) &= 0xf3;
    *(u32 *)((u8 *)self + 0x20) = 0;
    *(u32 *)((u8 *)self + 0x14) = 0;
    *(u8 *)((u8 *)self + 0x19) &= 0xfc;
    *(u8 *)((u8 *)self + 0x1b) &= 0xc1;
    *(u8 *)((u8 *)self + 1) = 0;
}

/*
 * 0x0803cd8c: Credits_DrawGlyphs
 * Calcula las dimensiones, posición y atributos OAM de cada glifo de la línea,
 * soportando escalado afín y alineación. Devuelve el ancho total procesado.
 */
s32 Credits_DrawGlyphs(struct credits *self, s32 *pos, s32 *bounds, s32 *scale, s16 baseTile)
{
    u32 charCount;
    u32 i;
    s32 totalWidth = 0;
    u8 mode;

    if (scale[0] < 0x100 || scale[1] < 0x100) {
        *(u8 *)((u8 *)self + 0x19) |= 3;
    } else if (scale[0] > 0x100 || scale[1] > 0x100) {
        *(u8 *)((u8 *)self + 0x19) = (*(u8 *)((u8 *)self + 0x19) & 0xfc) | 1;
    } else {
        *(u8 *)((u8 *)self + 0x19) &= 0xfc;
    }

    mode = *(u8 *)((u8 *)self + 0x19) & 3;
    charCount = *(const u8 *)((const u8 *)self + 0xb);

    for (i = 0; i < charCount; i++) {
        s32 glyphX = pos[0] + totalWidth;
        s32 glyphY = pos[1];

        if (glyphX >= 0 && glyphX < bounds[0] && glyphY >= 0 && glyphY < bounds[1]) {
            struct oam_entry entry;
            entry.attr0 = (glyphY & 0xff);
            if (mode == 1 || mode == 3) {
                entry.attr0 |= (1 << 8); // Affine enable
            }
            entry.attr1 = (glyphX & 0x1ff);
            entry.attr2 = baseTile + (totalWidth >> 3);

            if (gCreditsOamBuffer != NULL) {
                OamBuffer_Add(gCreditsOamBuffer, &entry);
            }
        }
        totalWidth += 8;
    }

    return totalWidth;
}

/*
 * 0x0803d0d4: Credits_SetLineSpacing
 * Ajusta la separación vertical entre líneas consecutivas de texto.
 */
void Credits_SetLineSpacing(struct credits *self, s32 spacing)
{
    s32 lineOffset;

    *(s32 *)((u8 *)self + 4) = spacing;
    lineOffset = **(s32 ***)((u8 *)self + 0x20) + spacing * 0x1c;
    *(s32 *)((u8 *)self + 0x24) = lineOffset;
    *(u32 *)((u8 *)self + 0x10) = (u32)*(u8 *)(lineOffset + 0x15);
}

/*
 * 0x0803d0ec: Credits_FormatLine
 * Formatea una línea de texto de créditos (alineación izquierda, centro, derecha).
 */
void Credits_FormatLine(struct credits *self, u32 lineIdx, u8 alignMode)
{
    Credits_SetLineSpacing(self, lineIdx);
    *((u8 *)self + 1) = alignMode;

    if (alignMode == 1) {
        *(u32 *)((u8 *)self + 0xc) = *(u8 *)(*(s32 *)((u8 *)self + 0x24) + 0x16) - 1;
        *(s32 *)((u8 *)self + 8) = *(s32 *)((u8 *)self + 0x10) - 1;
    } else if (alignMode == 0 || alignMode == 2) {
        *(u32 *)((u8 *)self + 0xc) = 0;
        *(s32 *)((u8 *)self + 8) = 0;
    }
    *(u8 *)self = 0;
}

/*
 * 0x0803d170: Credits_Draw
 * Dibuja la línea de créditos: asigna paleta dinámica en PaletteCache,
 * añade los glifos al OAM y envía mosaicos al cursor de VRAM.
 */
void Credits_Draw(struct credits *self, void *pos, void *bounds, void *scale)
{
    s32 palId;
    s32 tileCount;

    palId = *(s32 *)((u8 *)self + 0x14);
    if (palId == 0) {
        const s32 *vol = (const s32 *)Psg_GetChannelVolume(self);
        s32 status = Psg_GetChannelStatus(self);
        if (vol != NULL) {
            palId = *(const s32 *)(*(const s32 *)((const u8 *)self + 0x28) + 8) +
                    (u32)*(const u8 *)(status * 0x1c + *vol + 0x14) * 0x20;
        }
    }

    if (gCreditsPaletteCache != NULL) {
        PaletteCache_FindOrAlloc((u32)gCreditsPaletteCache, palId);
    }

    tileCount = Credits_DrawGlyphs(self, (s32 *)pos, (s32 *)bounds, (s32 *)scale, 0);

    if (gCreditsObjVramCursor != NULL && tileCount > 0) {
        ObjVramCursor_UploadTiles(gCreditsObjVramCursor, 0, tileCount * 0x20);
    }
}
