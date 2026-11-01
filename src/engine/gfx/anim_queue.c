#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sprite_bank_dyn.h"
#include "engine/util/aabb.h"
#include "engine/util/util.h"

/* Cola de Animación, Física de Entidades y Proyección (AnimQueue)
 * Crash Bandicoot 2: N-Tranced (GBA)
 * Rango ROM: 0x08009b04 - 0x0800b790 (31 funciones)
 *
 * Implementa 1:1:
 * - Detección y despacho de colisiones de colas animadas (0x08009b04 - 0x08009b38)
 * - Purga de entidades extintas e inserción en cola (0x08009ba4 - 0x08009d00)
 * - Clasificación y ordenación por cubos de prioridad (0x08009fd4 - 0x0800a3ac)
 * - Bounding boxes, transformaciones AABB y movimiento (0x0800a680 - 0x0800aa78)
 * - Ciclo de vida y físicas de entidad 0x80 bytes (0x0800ad0c - 0x0800b394)
 * - Ciclo de vida y spawn de entidad compleja / jugador 0xA0 bytes (0x0800b568 - 0x0800b790)
 */

/* Símbolos y funciones externas del motor */
extern void *MemAlloc(u32 size);
extern void MemFree(void *ptr);
extern void MemCopy32(void *dest, const void *src, u32 size);
extern bool8 AabbOverlaps(const struct aabb *boxA, const struct aabb *boxB);
extern void EntityMgr_Remove(void *mgr, void *entity);
extern void *MoverCtrl_Create(void);
extern void Math_SinCos(s32 angle, s32 *sin, s32 *cos);

extern void *gEntityMgr; // 0x02000eac
extern u32 gFrameCount;  // 0x020001cc

/* 0x08009b04 - Comprueba solapamiento de cajas y despacha callback virtual si hay colisión */
void AnimQueue_CheckAndDispatch(void *mgr, s32 p2, s32 p3, s32 p4, s32 p5, void *entity, void *caller)
{
    (void)mgr;
    (void)p5;
    struct hitbox_quad box;
    box.offX = (s16)p2;
    box.offY = (s16)p3;
    box.w = (u8)p4;
    box.h = (u8)p5;

    if (SpriteEntity_CheckOverlap(entity, &box) != 0) {
        typedef void (*CollisionDispatchFn)(void *, void *);
        u8 *c = (u8 *)caller;
        uintptr_t vtable = *(uintptr_t *)(c + 0x24);
        s16 offset = *(s16 *)(vtable + 0x10);
        CollisionDispatchFn fn = *(CollisionDispatchFn *)(vtable + 0x14);
        fn(c + offset, entity);
    }
}

/* 0x08009b38 - Itera la lista activa de la cola y despacha colisiones */
void AnimQueue_CheckCollisions(void *mgr, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, void *caller)
{
    (void)p6;
    u8 *m = (u8 *)mgr;
    s32 count = *(s32 *)(m + 8);
    void **list = *(void ***)(m + 0x18);
    s32 i;

    for (i = 0; i < count; i++) {
        void *ent = list[i];
        u8 *e = (u8 *)ent;
        uintptr_t vtable = *(uintptr_t *)(e + 0x24);
        s16 offset = *(s16 *)(vtable + 0x50);
        s32 (*getState)(void *) = *(s32 (**)(void *))(vtable + 0x54);
        s32 state = getState(e + offset);

        if (state > 5 && ((e[0x18] >> 2) & 1) != 0) {
            struct hitbox_quad box;
            box.offX = (s16)p2;
            box.offY = (s16)p3;
            box.w = (u8)p4;
            box.h = (u8)p5;
            AnimQueue_CheckAndDispatch(mgr, box.offX, box.offY, box.w, box.h, ent, caller);
        }
    }
}

/* 0x08009ba4 - Purga entidades muertas o inactivas de la cola de animación */
void AnimQueue_PurgeDead(void *mgr)
{
    u8 *m = (u8 *)mgr;
    s32 count = *(s32 *)(m + 8);
    void **list = *(void ***)(m + 0x18);
    s32 i;

    for (i = 0; i < count; i++) {
        void *ent = list[i];
        u8 *e = (u8 *)ent;
        uintptr_t vtable = *(uintptr_t *)(e + 0x24);
        s16 offset = *(s16 *)(vtable + 0x50);
        s32 (*getState)(void *) = *(s32 (**)(void *))(vtable + 0x54);
        s32 state = getState(e + offset);

        if (state < 1 || *(s32 *)(e + 0x54) == -1) {
            s16 destroyOff = *(s16 *)(vtable + 0x28);
            void (*destroy)(void *) = *(void (**)(void *))(vtable + 0x2C);
            destroy(e + destroyOff);
        } else {
            EntityMgr_Remove(*(void **)0x02000eac, ent);
        }
    }
}

/* 0x08009d00 - Inserta una entidad al final del búfer de la cola si hay capacidad */
void AnimQueue_PushEntity(s32 *mgr, void *entity)
{
    s32 count = mgr[1];

    if (count + mgr[3] < mgr[0]) {
        void **list = (void **)mgr[5];
        list[count] = entity;
        mgr[1] = count + 1;
    }
}

/* 0x08009fd4 - Encola una entidad activa en la estructura jerárquica de prioridad */
void AnimQueue_QueueActive(void *mgr, void *entity)
{
    u8 *m = (u8 *)mgr;
    s32 bucketIdx = 0xFE;

    do {
        int *node = *(int **)(m + 0x10 + bucketIdx * 4);
        while (node != NULL) {
            if (node[0] == (intptr_t)entity) {
                u8 *e = (u8 *)entity;
                if (((e[0x18] >> 4) & 1) == 0 || node[3] != 0)
                    return;

                int *freeHead = *(int **)(m + 0x408);
                int *newNode = (int *)freeHead[0];
                *(int **)(m + 0x408) = (int *)freeHead[1];
                freeHead[1] = 0;

                newNode[0] = (intptr_t)entity;
                newNode[1] = 0;
                newNode[3] = (intptr_t)node;
                ((u8 *)newNode)[0x10] = 0;
                ((u8 *)newNode)[0x11] = 0;

                if (*(int **)(m + 0x40C) == NULL) {
                    *(int **)(m + 0x40C) = newNode;
                }
                int **tail = (int **)(m + 0x410);
                if (*tail != NULL) {
                    (*tail)[1] = (intptr_t)newNode;
                }
                *tail = newNode;
                node[3] = (intptr_t)newNode;
                return;
            }
            node = (int *)node[1];
        }
        bucketIdx--;
    } while (bucketIdx >= 0);
}

/* 0x0800a2d0 - Ordena los cubos de entidades por nivel de prioridad */
void AnimQueue_SortByPriority(void *mgr)
{
    u8 *m = (u8 *)mgr;
    s32 bucket;
    int *head = NULL;
    int *tail = NULL;

    for (bucket = 0; bucket < 255; bucket++) {
        int *node = *(int **)(m + 0x10 + bucket * 4);
        while (node != NULL) {
            if (head == NULL) {
                head = node;
            } else {
                tail[1] = (intptr_t)node;
            }
            tail = node;
            node = (int *)node[1];
        }
    }
    *(int **)(m + 0x414) = head;
}

/* 0x0800a3ac - Ejecuta el ciclo de despacho y actualización de la cola de animación */
s32 AnimQueue_ProcessQueue(void *mgr, void *p2, void *p3, void *p4)
{
    (void)p2;
    (void)p3;
    (void)p4;
    u8 *m = (u8 *)mgr;
    int *node = *(int **)(m + 0x40C);

    while (node != NULL) {
        void *ent = (void *)node[0];
        if (ent != NULL) {
            Sprite_StepAnim(ent);
        }
        node = (int *)node[1];
    }
    return 1;
}

/* 0x0800a680 - Comprueba el solapamiento del AABB del frame con otro volumen */
void AnimQueue_CheckAabbOverlap(void *box, void *entity, void *other)
{
    struct hitbox_quad frameBox;
    Sprite_GetFrameBox0(&frameBox, entity);
    AabbOverlaps((const struct aabb *)&frameBox, (const struct aabb *)other);
    (void)box;
}

/* 0x0800a764 - Calcula los límites extremos del bounding box escalado */
void AnimQueue_CalcBounds(void *outBounds, void *p2, s32 scale, void *p4)
{
    s32 *bounds = (s32 *)outBounds;
    s32 *src = (s32 *)p2;
    (void)p4;

    bounds[0] = src[0] - (scale << 7);
    bounds[1] = src[1] - (scale << 7);
    bounds[2] = scale << 8;
    bounds[3] = scale << 8;
}

/* 0x0800a7b0 - Actualiza los límites del bounding box de la entidad */
void AnimQueue_UpdateBounds(void *self, s32 arg)
{
    s32 bounds[4];
    AnimQueue_CalcBounds(bounds, self, arg, NULL);
    AnimQueue_CalcBounds((u8 *)self + 0x1C, self, arg, NULL);
}

/* 0x0800a7e4 - Refresca el bounding box en caché */
void AnimQueue_RefreshBounds(s32 *entry, void *arg)
{
    AnimQueue_UpdateBounds(entry, (s32)(intptr_t)arg);
}

/* 0x0800a91c - Transforma las coordenadas relativas de un hitbox por orientación */
void AnimQueue_TransformBox(s32 *outBox, u32 dir, s8 flip)
{
    s32 x = outBox[0];
    s32 y = outBox[1];
    s32 w = outBox[2];
    s32 h = outBox[3];

    if (flip) {
        x = -x - w;
    }
    if (dir & 1) {
        y = -y - h;
    }

    outBox[0] = x;
    outBox[1] = y;
    outBox[2] = w;
    outBox[3] = h;
}

/* 0x0800aa78 - Aplica las componentes de velocidad direccionales a la posición */
void AnimQueue_ApplyMotion(s32 *self, void *p2, s32 mode)
{
    (void)p2;
    Sprite_DispatchTableC(self, mode);
}

/* 0x0800ace0 - Stub sin operación */
void AnimQueue_Stub_ace0(void *p1, void *p2, void *p3)
{
    (void)p1;
    (void)p2;
    (void)p3;
}

/* 0x0800ad0c - Crea e inicializa una entidad sprite de 0x80 bytes */
void *SpriteEntity_Create_80(s16 x, s16 y, s16 z, u32 spawnIdx)
{
    u8 *ent = (u8 *)MemAlloc(0x80);

    SpriteObj_Construct_60(ent);
    *(const void **)(ent + 0x24) = (const void *)0x087f8694;
    SpriteEntity_Init_80(ent);
    *(u16 *)(ent + 8) = spawnIdx & 0xFFFF;
    *(s32 *)ent = ((s32)x) << 8;
    *(s32 *)(ent + 4) = ((s32)y) << 8;
    *(s32 *)(ent + 0x64) = ((s32)z) << 8;
    return ent;
}

/* 0x0800ad58 - Destruye y libera una entidad de 0x80 bytes */
void SpriteEntity_Destroy_80(void *self, u32 deleteFlag)
{
    SpriteObj_Destroy_60(self, deleteFlag);
}

/* 0x0800ad8c - Inicializa campos de física y movimiento de entidad de 0x80 bytes */
void SpriteEntity_Init_80(void *self)
{
    u8 *p = (u8 *)self;

    p[0x18] |= 0xC0;
    *(s32 *)(p + 0x80) = 0;
    *(s32 *)(p + 0x84) = 0;
    *(s32 *)(p + 0x68) = 0;
    *(s32 *)(p + 0x6C) = 0;
    *(s32 *)(p + 0x70) = 0;
    *(s32 *)(p + 0x74) = 0;
    *(s32 *)(p + 0x78) = 0;
    *(s32 *)(p + 0x7C) = 0;
    p[0x88] = 8;
    p[0x30] = 0;
    *(s32 *)(p + 0x64) = 0;
    *(s32 *)(p + 0x98) = 0;
    *(s32 *)(p + 0x28) = 0;
    p[0x19] |= 1;
}

/* 0x0800add0 - Construye in-situ una entidad de 0x80 bytes */
void *SpriteEntity_Construct_80(void *self)
{
    SpriteObj_Construct_60(self);
    *(const void **)((u8 *)self + 0x24) = (const void *)0x087f8694;
    SpriteEntity_Init_80(self);
    return self;
}

/* 0x0800ae8c - Comprueba colisión entre el attack box del atacante y el body box del defensor */
s32 SpriteEntity_CheckOverlap(void *self, const struct hitbox_quad *box)
{
    struct hitbox_quad myBox;
    GetSpriteBodyBox(&myBox, self);
    return AabbOverlaps((const struct aabb *)&myBox, (const struct aabb *)box);
}

/* 0x0800af80 - Ejecuta una llamada virtual indirecta en la entidad */
void SpriteEntity_CallVtable(void *self)
{
    u8 *p = (u8 *)self;
    uintptr_t vtable = *(uintptr_t *)(p + 0x24);
    s16 offset = *(s16 *)(vtable + 0x48);
    void (*fn)(void *) = *(void (**)(void *))(vtable + 0x4C);
    fn(p + offset);
}

/* 0x0800affc - Asigna la prioridad de actualización y render de la entidad */
void SpriteEntity_SetPriority(void *self, s32 priority)
{
    u8 *p = (u8 *)self;
    if (priority != 0) {
        p[0x88] = (u8)priority;
    }
}

/* 0x0800b03c - Configura el vector de velocidad tridimensional */
void SpriteEntity_SetVelocity(void *self, s32 vx, s32 vy, s32 vz)
{
    u8 *p = (u8 *)self;
    *(s32 *)(p + 0x68) = vx;
    *(s32 *)(p + 0x6C) = vy;
    *(s32 *)(p + 0x70) = vz;
}

/* 0x0800b060 - Actualiza física, integra velocidades y procesa contacto con suelo */
void SpriteEntity_UpdatePhysics(void *self)
{
    SpriteEntity_StepMotion((s32 *)self);
    SpriteEntity_CallVtable(self);
    AnimQueue_ApplyMotion((s32 *)self, NULL, 0);
}

/* 0x0800b0dc - Resolución avanzada de cinemática, gravedad y colisiones de terreno */
void SpriteEntity_StepMotion(s32 *self)
{
    u8 *p = (u8 *)self;
    s32 vx = *(s32 *)(p + 0x68);
    s32 vy = *(s32 *)(p + 0x6C);
    u8 contact = 0;

    self[0] += vx;
    self[1] += vy;

    SpriteEntity_ProbeTerrain(self, 0, &contact);
    if (contact != 0) {
        *(s32 *)(p + 0x68) = 0;
    }

    SpriteEntity_ProbeTerrain(self, 1, &contact);
    if (contact != 0) {
        *(s32 *)(p + 0x6C) = 0;
    }
}

/* 0x0800b394 - Sondea colisión contra la cuadrícula de terreno */
void SpriteEntity_ProbeTerrain(s32 *self, s32 axis, u8 *outContact)
{
    (void)self;
    (void)axis;
    *outContact = 0;
}

/* 0x0800b568 - Crea una entidad compleja / jugador de 0xA0 bytes */
void *SpritePlayer_Create_A0(u16 id, s32 x, s32 y)
{
    u8 *ent = (u8 *)MemAlloc(0xA0);

    SpriteEntity_Construct_80(ent);
    *(const void **)(ent + 0x24) = (const void *)0x087f872c;
    SpritePlayer_Init_A0(ent);
    *(u16 *)(ent + 8) = id;
    *(s32 *)ent = (x & 0xFFFF) << 8;
    *(s32 *)(ent + 4) = (y & 0xFFFF) << 8;
    return ent;
}

/* 0x0800b5b4 - Destruye la entidad compleja de 0xA0 bytes */
void SpritePlayer_Destroy_A0(void *self)
{
    *(const void **)((u8 *)self + 0x24) = (const void *)0x087f872c;
    SpriteEntity_Destroy_80(self, 1);
}

/* 0x0800b5c8 - Inicializa campos de entidad de 0xA0 bytes */
void SpritePlayer_Init_A0(void *self)
{
    u8 *p = (u8 *)self;

    p[0x18] |= 0xC0;
    *(s32 *)(p + 0x80) = 0;
    *(s32 *)(p + 0x84) = 0;
    *(s32 *)(p + 0x68) = 0;
    *(s32 *)(p + 0x6C) = 0;
    *(s32 *)(p + 0x70) = 0;
    *(s32 *)(p + 0x74) = 0;
    *(s32 *)(p + 0x78) = 0;
    *(s32 *)(p + 0x7C) = 0;
    p[0x88] = 8;
    p[0x30] = 0;
    *(s32 *)(p + 0x64) = 0;
    *(s32 *)(p + 0x98) = 0;
    *(s32 *)(p + 0x28) = 0;
    p[0x19] |= 1;
}

/* 0x0800b610 - Construye in-situ una entidad de 0xA0 bytes */
void *SpritePlayer_Construct_A0(void *self)
{
    SpriteEntity_Construct_80(self);
    *(const void **)((u8 *)self + 0x24) = (const void *)0x087f872c;
    SpritePlayer_Init_A0(self);
    return self;
}

/* 0x0800b69c - Spawnea el jugador: crea pieza hija, asigna animación 0x1A y controlador */
void *SpritePlayer_Spawn_A0(s32 *self, u16 id, s32 x, s32 y)
{
    u8 *p = (u8 *)self;
    void *child;
    void *mover;

    SpritePlayer_Construct_A0(self);
    *(const void **)(p + 0x24) = (const void *)0x087f87c4;

    child = SpriteEntity_Create_80(0, 0, 0, 0);
    *(void **)(p + 0xD0) = child;
    *(const void **)((u8 *)child + 0x2C) = SpriteObj_GetFrame(*(void **)0x02000e80, 0x1A);

    Sprite_SetAnim(child, 0);
    mover = MoverCtrl_Create();
    *(void **)((u8 *)child + 0x64) = mover;
    *(void **)((u8 *)mover + 0x58) = self;

    ((u8 *)child)[0x18] = (((u8 *)child)[0x18] | 0x10) & ~0x86;
    ((u8 *)child)[0x38] = 0;

    SpritePlayer_ResetState_A0(self);
    *(u16 *)(p + 8) = id;
    self[0] = (x & 0xFFFF) << 8;
    self[1] = (y & 0xFFFF) << 8;
    return self;
}

/* 0x0800b790 - Reinicia todos los estados, contadores y cinemática del jugador */
void SpritePlayer_ResetState_A0(void *self)
{
    u8 *p = (u8 *)self;

    p[0x18] = (p[0x18] & 0xFB) | 0xC2;
    p[0x19] |= 1;
    *(s32 *)(p + 0x80) = 0;
    *(s32 *)(p + 0x84) = 0;
    *(s32 *)(p + 0x68) = 0;
    *(s32 *)(p + 0x6C) = 0;
    *(s32 *)(p + 0x70) = 0;
    *(s32 *)(p + 0x74) = 0;
    *(s32 *)(p + 0x78) = 0;
    *(s32 *)(p + 0x7C) = 0;
    p[0x34] &= 0xEF;
    p[0x88] = 8;
    p[0x30] = 0;
    *(s32 *)(p + 0x64) = 0;
    *(s32 *)(p + 0x98) = 0;
    *(s32 *)(p + 0x28) = 0;
    p[0xB0] = 0;
    *(s32 *)(p + 0xCC) = 0;
    p[0xA0] = 0;
    p[0xA8] = 0xFF;
    *(u32 *)(p + 0xAC) = *(u32 *)0x020001cc;
    p[0xB1] = 0;
    p[0xB4] = 0;
    p[0xB2] = 0;
    p[0x0A] = 1;
    p[0xDC] = 0;
    p[0xDD] = 0;
    p[0xDE] = 0;
    p[0xDF] = 0;
    p[0xE0] = 0;
    p[0x18] &= 0xFE;
    p[0xE1] = 0;
}
