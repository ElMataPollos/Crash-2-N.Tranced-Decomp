/*
 * src/engine/sys/sio.c
 *
 * Driver de Entrada/Salida Serie (SIO), Enrutamiento de Paquetes y Trazador Bresenham
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x0802f528 - 0x08031f34 (34 funciones)
 */

#include "engine/link.h"
#include "engine/sys/system.h"

/* =========================================================================
 * Declaraciones Externas de Memoria, Gráficos y Utilidades
 * ========================================================================= */

extern s32 __divsi3(s32 a, s32 b);
extern void *mem_alloc(u32 size, u32 flags);
extern void mem_free(void);
extern void OperatorDelete(void *ptr);
extern void OperatorDeleteArray(void);

extern s32 Psg_CalculateFrequencySweep(void);
extern void SubmarinePhysics_SpawnParticle(void *data, u32 param1, u32 param2, s32 scale);
extern void SubmarinePhysics_RenderParticles(u32 a, u32 b, u32 c);
extern void VramDmaQueue_Add(void *src, void *dst, u32 size, u32 mode);
extern u32 BrightnessFade_IsActive(void *ctx, u32 a, u32 b);
extern void MagmaSphere_SetGameMode(void *ctx, s32 mode);
extern u32 CrateNitro_ExplodeDamagePlayer(void *ctx);

/* =========================================================================
 * Punteros y Variables Globales en EWRAM/IWRAM (Mapeadas a DAT_ de Ghidra)
 * ========================================================================= */

extern s32 *DAT_0802f530;
extern s32 *DAT_0802f53c;
extern s32 *DAT_0802f548;
extern s32 *DAT_0802f554;
extern s32 *DAT_0802f598;
extern s32 *DAT_0802f5a4;
extern s32 *DAT_0802f5b8;
extern s32 *DAT_0802f5bc;
extern s32 *DAT_0802f5cc;
extern s32 *DAT_0802f5d0;
extern s32 *DAT_0802f5e0;
extern s32 *DAT_0802f5e4;

extern const void *DAT_0802f688;
extern struct SioNode **DAT_0802f68c;

extern s32 *DAT_0802f72c;
extern s32 *DAT_0802f730;
extern s32  DAT_0802f734;
extern const void *DAT_0802f7c4;
extern s32 *DAT_0802f79c;

extern const void *DAT_0802f97c;
extern s32  DAT_0802f9dc;
extern u8 **DAT_0802fa14;
extern u32  DAT_0802fa94;

extern s32  DAT_0802fde0;
extern const void *DAT_0802fde4;

extern s32 *DAT_0802fe7c;
extern u8  *DAT_0802fe80;
extern s32 *DAT_0802ff20;
extern u8  *DAT_0802ff24;

extern void **DAT_0802ffd8;
extern u8   *DAT_0802fff8;
extern s32  *DAT_0802fffc;
extern s32  *DAT_0803000c;

extern void (**DAT_08030448)(s32, s32);
extern void (**DAT_0803046c)(s32, s32);
extern void (**DAT_080304a0)(s32, s32);
extern void (**DAT_080304c4)(s32, s32);
extern void (**DAT_08030500)(s32, s32);
extern void (**DAT_08030524)(s32, s32);
extern void (**DAT_08030570)(s32, s32);

extern void *DAT_080307b8;
extern void *DAT_080307bc;
extern u32  *DAT_080307c0;
extern s32  *DAT_080307c4;
extern s32  *DAT_080307c8;
extern s32  *DAT_080307cc;
extern s32  *DAT_080307d0;
extern s32  *DAT_080307d4;
extern s32  *DAT_080307d8;
extern s32  *DAT_080307dc;
extern s32  *DAT_080307e0;
extern void *DAT_080307e4;
extern s32  *DAT_08030878;
extern s32  *DAT_0803087c;
extern void *DAT_08030880;
extern s32  *DAT_08030884;
extern s32  *DAT_08030888;
extern u32  *DAT_0803088c;
extern u32   DAT_08030890;
extern u8    DAT_08030894[];
extern u32   DAT_08030898;
extern s32  *DAT_0803089c;

extern s32  *DAT_080308dc;
extern void *DAT_080308e0;
extern void *DAT_080308e4;
extern void **DAT_080308e8;
extern u8    DAT_080308ec[];

extern s32  *DAT_08031b5c;
extern u8   *DAT_08031b60;

extern void **DAT_08031ee8;
extern void **DAT_08031eec;
extern void  *DAT_08031ef0;
extern void  *DAT_08031ef4;
extern s32   *DAT_08031ef8;
extern s32   *DAT_08031f10;
extern s32   *DAT_08031f30;
extern void **DAT_08031f54;
extern void  *DAT_08031f94;
extern void  *DAT_08031f98;
extern s32   *DAT_08031f9c;
extern s32   *DAT_08031fbc;

/* =========================================================================
 * 38. Sio_SetParam0 (0x0802f528)
 * Asigna el valor del parámetro 0 de SIO.
 * ========================================================================= */
void Sio_SetParam0(s32 param)
{
    *DAT_0802f530 = param;
}

/* =========================================================================
 * 39. Sio_SetParam1 (0x0802f534)
 * Asigna el valor del parámetro 1 de SIO.
 * ========================================================================= */
void Sio_SetParam1(s32 param)
{
    *DAT_0802f53c = param;
}

/* =========================================================================
 * 40. Sio_GetParam0 (0x0802f540)
 * Retorna el valor del parámetro 0 de SIO.
 * ========================================================================= */
s32 Sio_GetParam0(void)
{
    return *DAT_0802f548;
}

/* =========================================================================
 * 41. Sio_GetParam1 (0x0802f54c)
 * Retorna el valor del parámetro 1 de SIO.
 * ========================================================================= */
s32 Sio_GetParam1(void)
{
    return *DAT_0802f554;
}

/* =========================================================================
 * 42. Sio_SetParam2 (0x0802f590)
 * Asigna el valor del parámetro 2 de SIO.
 * ========================================================================= */
void Sio_SetParam2(s32 param)
{
    *DAT_0802f598 = param;
}

/* =========================================================================
 * 43. Sio_GetParam2 (0x0802f59c)
 * Retorna el valor del parámetro 2 de SIO.
 * ========================================================================= */
s32 Sio_GetParam2(void)
{
    return *DAT_0802f5a4;
}

/* =========================================================================
 * 44. Sio_GetDeltaX (0x0802f5ac)
 * Retorna la diferencia de desplazamiento en el eje X.
 * ========================================================================= */
s32 Sio_GetDeltaX(void)
{
    return *DAT_0802f5b8 - *DAT_0802f5bc;
}

/* =========================================================================
 * 45. Sio_GetDeltaY (0x0802f5c0)
 * Retorna la diferencia de desplazamiento en el eje Y.
 * ========================================================================= */
s32 Sio_GetDeltaY(void)
{
    return *DAT_0802f5cc - *DAT_0802f5d0;
}

/* =========================================================================
 * 46. Sio_GetDeltaZ (0x0802f5d4)
 * Retorna la diferencia de desplazamiento en el eje Z.
 * ========================================================================= */
s32 Sio_GetDeltaZ(void)
{
    return *DAT_0802f5e0 - *DAT_0802f5e4;
}

/* =========================================================================
 * 47. Sio_NodeInsert (0x0802f5e8)
 * Inserta un nodo en la lista circular doblemente enlazada de entidades multijugador.
 * ========================================================================= */
struct SioNode *Sio_NodeInsert(struct SioNode *node, void *target, s32 x, s32 y, s32 z)
{
    u8 *tgt = (u8 *)target;
    s32 distZ;
    s32 absX;
    s32 absY;
    s32 absZ;

    Sio_NodeConstruct(node, *(void **)(tgt + 4), *(void **)(tgt + 8), *(s32 *)(tgt + 0xc));

    node->vtableExt = DAT_0802f688;
    node->posX = x;
    node->posY = y;
    node->posZ = z;
    node->targetRef = target;

    node->velX = *(s16 *)(tgt + 0x14);
    node->velY = *(s16 *)(tgt + 0x18);
    node->velZ = *(s16 *)(tgt + 0x1c);

    node->state = 0;
    node->lifeTimer = 0;
    node->active = 1;
    node->unk_2d = 0;

    distZ = z - (Link_GetPhase() << 8);
    absZ = (distZ < 0) ? -distZ : distZ;
    node->distanceZ = absZ;

    absX = (x < 0) ? -x : x;
    absY = (y < 0) ? -y : y;

    node->flags = ((absZ >> 1) & 0x7f80) | (((absX + absY) >> 0xb) & 0x7f);

    if (absZ > Sio_GetParam2()) {
        node->flags |= 0x8000;
    }

    if (*DAT_0802f68c == NULL) {
        *DAT_0802f68c = node;
        node->next = node;
        node->prev = node;
    } else {
        struct SioNode *root = *DAT_0802f68c;
        node->next = root;
        node->prev = root->prev;
        root->prev->next = node;
        root->prev = node;
    }

    return node;
}

/* =========================================================================
 * 48. Sio_NodeUpdate (0x0802f6a0)
 * Actualiza posición relativa, flags de prioridad y comprueba límites de vida.
 * ========================================================================= */
void Sio_NodeUpdate(struct SioNode *node)
{
    s32 distZ = node->posZ - (Link_GetPhase() << 8);
    s32 absZ = (distZ < 0) ? -distZ : distZ;
    s32 absX;
    s32 absY;

    node->distanceZ = absZ;
    absX = (node->posX < 0) ? -node->posX : node->posX;
    absY = (node->posY < 0) ? -node->posY : node->posY;

    node->flags = ((absZ >> 1) & 0x7f80) | (((absX + absY) >> 0xb) & 0x7f);

    if (absZ > Sio_GetParam2()) {
        node->flags |= 0x8000;
    }

    if ((absZ > *DAT_0802f72c + 0x5a00) || (absZ < *DAT_0802f730 + DAT_0802f734)) {
        u8 *vtab = (u8 *)node->vtableExt;
        s16 offset = *(s16 *)(vtab + 0x28);
        void (*cb)(void *, u32) = *(void (**)(void *, u32))(vtab + 0x2c);
        cb((u8 *)node + offset, 0);
    }

    node->lifeTimer++;
    Sio_NodeStepAnim(node);
}

/* =========================================================================
 * 49. Sio_NodeInterpolate (0x0802f738)
 * Interpola las coordenadas 3D y despacha el renderizado del sprite.
 * ========================================================================= */
void Sio_NodeInterpolate(struct SioNode *node)
{
    s32 distZ = node->distanceZ;
    s32 invDuration = __divsi3(distZ << 8, *(s32 *)((u8 *)node->targetRef + 0x10));
    s32 factor = __divsi3(*DAT_0802f79c << 0xc, distZ);
    s32 screenY = ((node->posY * factor >> 0xc) + Sio_GetDeltaY() >> 8) + Sio_GetParam0();
    s32 screenX = ((node->posX * factor >> 0xc) + Sio_GetDeltaZ() >> 8) + Sio_GetParam1();

    Sio_RenderParticleSprite(node, screenX, screenY, invDuration);
}

/* =========================================================================
 * 50. Sio_NodeInit (0x0802f7a0)
 * Inicializa un nuevo nodo y lo inserta en la lista activa.
 * ========================================================================= */
struct SioNode *Sio_NodeInit(struct SioNode *node, void *target, s32 x, s32 y, s32 z, void *extra)
{
    Sio_NodeInsert(node, target, x, y, z);
    node->vtableExt = DAT_0802f7c4;
    node->extraData = extra;
    return node;
}

/* =========================================================================
 * 51. Sio_MemFree (0x0802f7c8)
 * Libera memoria reservada para nodos SIO.
 * ========================================================================= */
void Sio_MemFree(void *ptr)
{
    (void)ptr;
    mem_free();
}

/* =========================================================================
 * 52. Sio_MemAlloc (0x0802f7d4)
 * Reserva memoria con alineación para estructuras SIO.
 * ========================================================================= */
void *Sio_MemAlloc(u32 size)
{
    return mem_alloc(size, 0x80000000);
}

/* =========================================================================
 * 53. Sio_NodeSetState (0x0802f7f8)
 * Configura el estado del nodo y actualiza la animación activa.
 * ========================================================================= */
void Sio_NodeSetState(struct SioNode *node, s32 state, s32 animIdx)
{
    node->state = state;
    node->lifeTimer = 0;
    if (node->animIndex != animIdx) {
        Sio_NodeResetAnim(node, animIdx);
    }
}

/* =========================================================================
 * 54. Sio_IntegrateVector (0x0802f90c)
 * Suma vector de velocidad a la posición y almacena en el búfer de salida.
 * ========================================================================= */
void Sio_IntegrateVector(struct SioVector3D *outVec, struct SioNode *node)
{
    outVec->x = node->velX + (node->posX >> 8);
    outVec->y = node->velY + (node->posY >> 8);
    outVec->z = node->velZ + (node->posZ >> 8);
    outVec->extra = node->extraData;
}

/* =========================================================================
 * 55. Sio_NodeUnlink (0x0802f954)
 * Desvincula un nodo de la lista doblemente enlazada y libera si es requerido.
 * ========================================================================= */
void Sio_NodeUnlink(struct SioNode *node, u32 freeFlag)
{
    node->vtableExt = DAT_0802f97c;
    node->next->prev = node->prev;
    node->prev->next = node->next;

    if (freeFlag & 1) {
        Sio_MemFree(node);
    }
}

/* =========================================================================
 * 56. Sio_NodeStepAnim (0x0802f980)
 * Avanza el temporizador de animación del nodo y detecta ciclos completos.
 * ========================================================================= */
void Sio_NodeStepAnim(struct SioNode *node)
{
    s32 newTimer = node->animTimer + (s32)node->animDuration;
    u8 *frame;

    node->animTimer = newTimer;
    node->animDone = 0;

    frame = (u8 *)node->animData + node->animIndex * 0xc;
    if ((newTimer >> 8) >= (s32)*(s16 *)(frame + 4)) {
        s32 loopDelta = ((s32)*(s16 *)(frame + 4) - (s32)*(s16 *)(frame + 6)) << 8;
        newTimer -= loopDelta;
        node->animTimer = newTimer;

        if ((newTimer >> 8) >= (s32)*(s16 *)(frame + 4)) {
            do {
                newTimer = node->animTimer + DAT_0802f9dc;
                node->animTimer = newTimer;
            } while ((newTimer >> 8) >= (s32)*(s16 *)(frame + 4));
        }
        node->animDone = 1;
    }
}

/* =========================================================================
 * 57. Sio_RenderParticleSprite (0x0802f9e0)
 * Calcula proyección de pantalla y dibuja la partícula/sprite en pantalla.
 * ========================================================================= */
void Sio_RenderParticleSprite(struct SioNode *node, s32 screenX, s32 screenY, s32 scale)
{
    s32 sweep = Psg_CalculateFrequencySweep();
    u8 *frame = *DAT_0802fa14 + sweep;
    u32 flags = (scale < 0x100) ? 0x200 : 0;
    s32 width;
    s32 height;
    s32 clipX;
    s32 clipY;
    u32 oamParam;

    if (flags == 0) {
        width = (s32)frame[0] << 2;
        height = (s32)frame[1] << 2;
    } else {
        width = (s32)frame[0] << 3;
        height = (s32)frame[1] << 3;
    }

    clipX = screenX - width;
    clipY = screenY - height;

    if (clipY < 0xa0 && (clipY + height * 2) >= 0 && (clipY + height * 2) < 0x100 &&
        clipX < 0xf0 && (clipX + width * 2) >= 0) {

        if (scale != 0x100) {
            flags |= 0x100;
        }

        if ((node->flags & 0x8000) == 0) {
            oamParam = (u32)node->spriteHandle << 0x1c;
        } else {
            oamParam = (((u32)node->spriteHandle << 0xc) | 0x800) << 0x10;
        }

        SubmarinePhysics_SpawnParticle(
            frame,
            (clipY & 0xff) | ((clipX & DAT_0802fa94) << 0x10) |
            *(u32 *)((u8 *)node->animData + node->animIndex * 0xc + 8) | flags,
            oamParam >> 0x10,
            scale
        );
    }
}

/* =========================================================================
 * 58. Sio_NodeSetAnimIndex (0x0802faec)
 * Configura el índice de animación y resetea temporizador si sobrepasa límite.
 * ========================================================================= */
void Sio_NodeSetAnimIndex(struct SioNode *node, s32 animIndex)
{
    s16 *frame;

    node->animIndex = animIndex;
    frame = (s16 *)((u8 *)node->animData + animIndex * 0xc);
    node->animDuration = frame[0];
    node->animDone = 0;

    if ((node->animTimer >> 8) >= (s32)frame[2]) {
        node->animTimer = 0;
    }
}

/* =========================================================================
 * 59. Sio_NodeResetAnim (0x0802fb18)
 * Configura el índice de animación y fuerza el reinicio del temporizador a 0.
 * ========================================================================= */
void Sio_NodeResetAnim(struct SioNode *node, s32 animIndex)
{
    s16 *frame = (s16 *)((u8 *)node->animData + animIndex * 0xc);
    node->animIndex = animIndex;
    node->animDuration = frame[0];
    node->animDone = 0;
    node->animTimer = 0;
}

/* =========================================================================
 * 60. Sio_NodeConstruct (0x0802fb38)
 * Inicializa los campos primarios del nodo SIO.
 * ========================================================================= */
struct SioNode *Sio_NodeConstruct(struct SioNode *node, void *animData, void *vtable, s32 handle)
{
    node->animData = animData;
    node->vtable = vtable;
    node->spriteHandle = handle;
    node->flags = 0;
    Sio_NodeResetAnim(node, 0);
    return node;
}

/* =========================================================================
 * 61. Sio_NodeCreateSecondary (0x0802fda4)
 * Inserta nodo secundario y limpia variables de estado extendidas.
 * ========================================================================= */
struct SioNode *Sio_NodeCreateSecondary(struct SioNode *node, void *target, s32 x, s32 y, s32 z)
{
    Sio_NodeInsert(node, target, x, DAT_0802fde0, z);
    node->vtableExt = DAT_0802fde4;
    node->param_54 = 0;
    Sio_NodeResetAnim(node, 0);
    node->param_58 = 0;
    node->param_60 = 0;
    node->param_64 = 0;
    node->param_68 = 0;
    node->param_6c = 0;
    node->flag_5c = 0;
    return node;
}

/* =========================================================================
 * 62. Sio_ResetTxQueue (0x0802fe70)
 * Reinicia la cola de transmisión TX de SIO y limpia el flag de ocupado.
 * ========================================================================= */
void Sio_ResetTxQueue(void)
{
    *DAT_0802fe7c = 0;
    *DAT_0802fe80 = 0;
}

/* =========================================================================
 * 63. Sio_ResetRxQueue (0x0802ff14)
 * Reinicia la cola de recepción RX de SIO y limpia el flag de ocupado.
 * ========================================================================= */
void Sio_ResetRxQueue(void)
{
    *DAT_0802ff20 = 0;
    *DAT_0802ff24 = 0;
}

/* =========================================================================
 * 64. Sio_ProcessPacket (0x0802ffa4)
 * Procesa paquete de red, gestiona colisiones/daño de Nitro y sincroniza anim.
 * ========================================================================= */
void Sio_ProcessPacket(struct SioNode *node)
{
    Link_DispatchCallback24(node);

    if (CrateNitro_ExplodeDamagePlayer(*DAT_0802ffd8) == 0) {
        Sio_NodeUpdate(node);
        if (*DAT_0802fff8 == 0) {
            *DAT_0802fffc = node->animTimer;
            *DAT_0802fff8 = 1;
        } else {
            node->animTimer = *DAT_0803000c;
        }
    } else if (node != NULL) {
        u8 *vtab = (u8 *)node->vtableExt;
        s16 offset = *(s16 *)(vtab + 8);
        void (*cb)(void *, u32) = *(void (**)(void *, u32))(vtab + 0xc);
        cb((u8 *)node + offset, 3);
    }
}

/* =========================================================================
 * 65. Sio_BresenhamTrace (0x080303f0)
 * Algoritmo de línea Bresenham completo trazando en todos los cuadrantes.
 * ========================================================================= */
void Sio_BresenhamTrace(s32 x1, s32 y1, s32 x2, s32 y2)
{
    s32 startX = x1;
    s32 startY = y1;
    s32 dx;
    s32 dy;
    s32 err;
    s32 count;

    if (y1 < y2) {
        startX = x2;
        startY = y2;
        x2 = x1;
        y2 = y1;
    }

    dx = x2 - startX;
    dy = startY - y2;

    if (dx < 1) {
        if (-dy == dx || -dx < dy) {
            dx = dx * -2;
            err = dx - dy;
            while (1) {
                (*DAT_08030570)(startX, startY);
                if (dy == 0) break;
                dy--;
                if (err >= 0) {
                    startX--;
                    err -= dy * 2;
                }
                err += dx;
                startY--;
            }
        } else {
            dy = dy * 2;
            err = dy + dx;
            (*DAT_08030500)(startX, startY);
            count = -dx - 1;
            if (dx != 0) {
                do {
                    if (err >= 0) {
                        startY--;
                        err += dy + dx * 2;
                    } else {
                        err += dy;
                    }
                    startX--;
                    (*DAT_08030524)(startX, startY);
                    count--;
                } while (count != -1);
            }
        }
    } else if (dy < dx) {
        dy = dy * 2;
        err = dy - dx;
        (*DAT_08030448)(startX, startY);
        count = dx - 1;
        if (dx != 0) {
            do {
                if (err >= 0) {
                    startY--;
                    err += dy - dx * 2;
                } else {
                    err += dy;
                }
                startX++;
                (*DAT_0803046c)(startX, startY);
                count--;
            } while (count != -1);
        }
    } else {
        dx = dx * 2;
        err = dx - dy;
        (*DAT_080304a0)(startX, startY);
        count = dy - 1;
        if (dy != 0) {
            do {
                if (err >= 0) {
                    startX++;
                    err += dx - dy * 2;
                } else {
                    err += dx;
                }
                startY--;
                (*DAT_080304c4)(startX, startY);
                count--;
            } while (count != -1);
        }
    }
}

/* =========================================================================
 * 66. Sio_DrawClampedLine (0x08030714)
 * Clampa coordenadas de línea al rango GBA [240x160] y ejecuta Bresenham.
 * ========================================================================= */
void Sio_DrawClampedLine(s32 x1, s32 y1, s32 x2, s32 y2)
{
    u32 local_1c = 0;
    u8 *desc = (u8 *)DAT_080307b8;
    s32 count;
    s32 i;
    u32 renderParam;

    *(u32 **)desc = &local_1c;
    *(void **)(desc + 4) = DAT_080307bc;
    *(u32 *)(desc + 8) = (*DAT_080307c0 << 4) | 0x85000000;

    *DAT_080307c4 = 0;
    *DAT_080307c8 = 0;

    if (x1 < 0) x1 = 0;
    if (x1 > 239) x1 = 239;
    if (y1 < 0) y1 = 0;
    if (y1 > 159) y1 = 159;
    if (x2 < 0) x2 = 0;
    if (x2 > 239) x2 = 239;
    if (y2 < 0) y2 = 0;
    if (y2 > 159) y2 = 159;

    if (y1 < y2) {
        s32 tmpX = x1; s32 tmpY = y1;
        x1 = x2; y1 = y2;
        x2 = tmpX; y2 = tmpY;
    }

    *DAT_080307cc = 7;
    *DAT_080307d0 = y1 - 7;
    *DAT_080307d4 = x1;
    *DAT_080307d8 = y1;

    if (x2 <= x1) {
        *DAT_08030878 = 7;
        *DAT_0803087c = x1 - 7;
        *(u8 *)DAT_08030880 = (x2 > x1);
    } else {
        *DAT_080307dc = 0;
        *DAT_080307e0 = x1;
        *(u8 *)DAT_080307e4 = (x2 > x1);
    }

    *DAT_08030884 = *DAT_080307c4 * 0x40 + (s32)DAT_080307bc;
    Sio_BresenhamTrace(x1, y1, x2, y2);

    count = *DAT_080307c4 + 1;
    *DAT_080307c4 = count;
    *DAT_08030888 = count;

    renderParam = (*DAT_0803088c + DAT_08030890) >> 5;

    for (i = 0; i < count && i < *DAT_0803089c; i++) {
        SubmarinePhysics_RenderParticles(
            (u32)DAT_08030894[i * 4] | ((DAT_0803087c[i] & DAT_08030898) << 0x10) | 0x2000,
            (renderParam & 0xffff) | 0x400,
            0
        );
        renderParam += 2;
    }
}

/* =========================================================================
 * 67. Sio_DmaTransferSync (0x080308a0)
 * Sincroniza transferencia DMA rotando el búfer de 4 canales.
 * ========================================================================= */
void Sio_DmaTransferSync(void)
{
    s32 count = *DAT_080308dc;
    u8 b0;

    if (count != 0) {
        u32 *dma = (u32 *)DAT_080308e0;
        dma[0] = (u32)DAT_080308e4;
        dma[1] = (u32)*DAT_080308e8;
        dma[2] = (count << 5) | 0x80000000;
        *DAT_080308dc = 0;
    }

    b0 = DAT_080308ec[0];
    DAT_080308ec[0] = DAT_080308ec[1];
    DAT_080308ec[1] = DAT_080308ec[2];
    DAT_080308ec[2] = DAT_080308ec[3];
    DAT_080308ec[3] = b0;
}

/* =========================================================================
 * 68. Sio_DestroyBuffer (0x08030fe0)
 * Libera el arreglo dinámico y el objeto contenedor de SIO.
 * ========================================================================= */
void Sio_DestroyBuffer(void *buffer, u32 freeFlag)
{
    u8 *buf = (u8 *)buffer;

    if (*(void **)(buf + 8) != NULL) {
        OperatorDeleteArray();
    }

    if (freeFlag & 1) {
        OperatorDelete(buffer);
    }
}

/* =========================================================================
 * 69. Sio_ResetChannel (0x08031b50)
 * Reinicia el canal de comunicación SIO.
 * ========================================================================= */
void Sio_ResetChannel(void)
{
    *DAT_08031b5c = 0;
    *DAT_08031b60 = 0;
}

/* =========================================================================
 * 70. Sio_HandleModeChange (0x08031e84)
 * Maneja transición de modo de juego multijugador y encola DMA a VRAM.
 * ========================================================================= */
s64 Sio_HandleModeChange(struct SioNode *node)
{
    s32 gameMode;
    s32 prevMode;

    BrightnessFade_IsActive(*DAT_08031ee8, 0, 0x100);

    gameMode = *(s32 *)((u8 *)*DAT_08031eec + 0x74);
    prevMode = gameMode;
    if (gameMode != 0) {
        gameMode--;
        MagmaSphere_SetGameMode(*DAT_08031eec, gameMode);
    }

    gameMode = *(s32 *)((u8 *)*DAT_08031eec + 0x74);
    VramDmaQueue_Add(
        (u8 *)DAT_08031ef0 + (gameMode - 1) * 0x20,
        DAT_08031ef4,
        0x20,
        0x10
    );

    node->active = 1;
    Sio_NodeSetAnimIndex(node, 0);

    if (gameMode == 3) {
        *DAT_08031ef8 = 500;
        Sio_NodeSetState(node, 1, 0);
    } else if (gameMode == 0) {
        *DAT_08031f10 = 0;
        Sio_NodeSetState(node, 2, 1);
    } else {
        *DAT_08031f30 = 0;
        if (node->state != 0) {
            Sio_NodeSetState(node, 0, 0);
        }
    }

    return (s64)prevMode;
}

/* =========================================================================
 * 71. Sio_ResetGameMode (0x08031f34)
 * Restaura el modo de juego base a cero y actualiza recursos gráficos VRAM.
 * ========================================================================= */
void Sio_ResetGameMode(struct SioNode *node)
{
    s32 gameMode;

    MagmaSphere_SetGameMode(*DAT_08031f54, 0);
    gameMode = *(s32 *)((u8 *)*DAT_08031f54 + 0x74);

    if (gameMode == 0) {
        node->active = 0;
    } else {
        VramDmaQueue_Add(
            (u8 *)DAT_08031f94 + (gameMode - 1) * 0x20,
            DAT_08031f98,
            0x20,
            0x10
        );
        node->active = 1;
        Sio_NodeSetAnimIndex(node, 0);
    }

    if (gameMode == 3) {
        *DAT_08031f9c = 500;
        Sio_NodeSetState(node, 1, 0);
    } else {
        *DAT_08031fbc = 0;
        if (node->state != 0) {
            Sio_NodeSetState(node, 0, 0);
        }
    }
}
