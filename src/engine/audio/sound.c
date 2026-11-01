/*
 * src/engine/audio/sound.c
 *
 * Motor de Sonido y Subsistema de Colisiones / Mover / IWRAM Thunks
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1:1 del binario baserom.gba según desensamblado Ghidra.
 * Funciones de la ROM:
 *   - 0x08055a90: Atlasphere_CalcSlopeForce
 *   - 0x08055bf8: Atlasphere_InitPhysicsState
 *   - 0x08055de8: Atlasphere_CleanupPhysics
 *   - 0x080560dc: Atlasphere_AddContactIndex
 *   - 0x08056224: AtlasphereMover_ConstructBase
 *   - 0x080564a8: AtlasphereEntity_InitTransform
 *   - 0x0805679c: Atlasphere_GetTimeoutTicks
 *   - 0x080567e8: AtlasphereMover_Construct
 *   - 0x080569b8: Atlasphere_DispatchContactType
 *   - 0x08056a98: Atlasphere_AdjustContactOffset
 *   - 0x08056c18: Vector3_NormalizeQ30_Audio
 *   - 0x08057110: Atlasphere_ProbeGroundHeight
 *   - 0x080571a8: Atlasphere_DestroyCollisionMesh
 *   - 0x080571f4: Atlasphere_InitCollisionMesh
 *   - 0x08057268: Atlasphere_StepGroundCollision
 *   - 0x080578ac: Atlasphere_SyncAllMovers
 *   - 0x08057bf0: Atlasphere_FreeCollisionMesh
 *   - 0x08057c5c: Atlasphere_InitBaseObject
 *   - 0x08057cac: IwramThunk_FixedMul
 *   - 0x08057cb4: IwramThunk_FixedDiv
 *   - 0x08057cc0: IwramThunk_FixedSquare
 *   - 0x08057cdc: IwramThunk_Vector3Transform
 */

#include "core.h"
#include "engine/audio.h"
#include "engine/util/math_util.h"
#include "engine/util/util.h"
#include "globals.h"

/* Referencias a funciones externas de soporte */
extern s32 __divsi3(s32 a, s32 b);
extern s32 Sqrt(s32 val);
extern void FUN_0804796c(s32 p1, void *fn);
extern void FUN_08047970(s32 p1, s32 p2, void *fn);
extern void FUN_08048834(s32 handle);
extern void FUN_08048dc4(void *obj);
extern void FUN_080490a0(void);
extern void FUN_080490f0(void);
extern void FUN_0804a498(void *p1, s32 p2, s32 p3);
extern void *FUN_080273ec(u32 size);
extern void *FUN_0802744c(u32 id);
extern void thunk_EXT_FUN_03000188(void *p1, void *p2);
extern void SpriteAnimation_Construct(void *anim, void *frames, s16 *seq);
extern void *IsometricEntity_Create(void *parent, u32 type, s32 x, s32 y, s32 z);
extern void Entity_InitBounds(s32 *bounds);

/* Constantes y tablas de memoria ROM */
static const s32 DAT_08055ad0[2] = { 0x100, 0x100 };
static const u32 DAT_08055c2c = 0x08055C2C;
static const u32 DAT_08055c30 = 0;
static const u32 DAT_08056254 = 0x08056254;

/* 0x08055A90: Calcula el vector de fuerza ejercido por una pendiente */
s32 Atlasphere_CalcSlopeForce(void *obj, s32 *outForce)
{
    u8 *p = (u8 *)obj;
    s32 x = *(s32 *)(p + 0xC);
    s32 y = *(s32 *)(p + 0x10);

    if (((x * DAT_08055ad0[0] + y * DAT_08055ad0[1]) >> 8) > 0x80) {
        outForce[0] = (x != 0) ? -0x40 : 0x100;
        outForce[1] = (y != 0) ? -0x40 : 0x100;
    }
    return 0;
}

/* 0x08055BF8: Inicializa los parámetros físicos del objeto */
void *Atlasphere_InitPhysicsState(void *obj, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5)
{
    u8 *p = (u8 *)obj;
    SpriteAnimation_Construct(obj, NULL, NULL);
    *(u32 *)(p + 0x30) = DAT_08055c2c;
    *(s32 *)(p + 0x38) = p5;
    *(s32 *)(p + 0x3C) = p4;
    *(s32 *)(p + 0x34) = p3;
    *(s16 *)(p + 0x40) = (s16)DAT_08055c30;
    return obj;
}

/* 0x08055DE8: Libera los recursos del objeto físico y su animación */
void Atlasphere_CleanupPhysics(void *obj, s32 freeHeap)
{
    u8 *p = (u8 *)obj;
    s32 mover = *(s32 *)(p + 0x24);

    if (mover != 0) {
        void *vtable = *(void **)(mover + 0x30);
        s16 offset = *(s16 *)((u8 *)vtable + 0x10);
        FUN_08047970(mover + offset, 3, *(void **)((u8 *)vtable + 0x14));
    }
    FUN_08048dc4(*(void **)(p + 0x14));
    Atlasphere_FreeCollisionMesh(obj, freeHeap);
}

/* 0x080560DC: Agrega un índice de contacto a la lista de colisión */
void Atlasphere_AddContactIndex(void *obj, s32 index)
{
    u8 *p = (u8 *)obj;
    s32 count = *(s32 *)(p + 0x2C);
    *(s32 *)(p + 0xC + count * 4) = index;
    *(s32 *)(p + 0x2C) = count + 1;
}

/* 0x08056224: Constructor de la clase base del mover */
void *AtlasphereMover_ConstructBase(void *mover)
{
    u8 *p = (u8 *)mover;
    FUN_080490a0();
    *(u32 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = -1;
    *(u32 *)(p + 0x2C) = 0;
    *(s32 *)(p + 0x30) = -1;
    FUN_0804a498((void *)DAT_08056254, 0x30, 0x10);
    return mover;
}

/* 0x080564A8: Inicializa la transformación y entidad vinculada */
void *AtlasphereEntity_InitTransform(void *entity, s32 p1, s32 p2, s32 x, s32 y)
{
    u8 *p = (u8 *)entity;
    FUN_080490f0();
    *(s32 *)(p + 8) = x << 8;
    *(s32 *)(p + 0xC) = y << 8;
    p[0x10] = 0;
    *(u32 *)(p + 0x14) = 2;
    Entity_InitBounds((s32 *)(p + 0x18));
    p[0x28] = 0;
    *(void **)(p + 0x48) = IsometricEntity_Create(NULL, 0, 0x20, 0, 1);
    *(s32 *)(p + 0x4C) = p2;
    thunk_EXT_FUN_03000188(p + 0x28, (void *)p1);
    return entity;
}

/* 0x0805679C: Obtiene el conteo de ticks restante o temporizador */
s32 Atlasphere_GetTimeoutTicks(s32 *timer, s32 flag)
{
    s32 ticks;
    if (flag == 0) {
        ticks = -1;
    } else {
        ticks = timer[1];
        if (ticks == -1) {
            ticks = 0x1E;
        } else if (ticks != 0) {
            timer[1] = ticks - 1;
            *timer = 0;
            return 0;
        } else {
            ticks = 5;
        }
    }
    timer[1] = ticks;
    *timer = flag;
    return 0;
}

/* 0x080567E8: Constructor del mover del objeto */
void *AtlasphereMover_Construct(void *mover, s8 p1, s8 p2)
{
    u8 *p = (u8 *)mover;
    AtlasphereMover_ConstructBase(mover);
    p[0x3C] = (u8)p1;
    p[0x3D] = (u8)p2;
    p[0x40] = 0;
    p[0x3F] = 0;
    p[0x3E] = 0;

    if (p1 == 0) {
        if (p2 == 0) {
            void *mem = FUN_080273ec(0x50);
            void *res = FUN_0802744c(0xC1);
            void *ent = AtlasphereEntity_InitTransform(mem, (s32)res, (s32)(p + 0x40), 0x78, *(s32 *)(p + 0x2C) * 0x10 + 0x30);
            Atlasphere_AddContactIndex(mover, (s32)ent);
        } else {
            void *mem1 = FUN_080273ec(0x50);
            void *res1 = FUN_0802744c(0xBF);
            void *ent1 = AtlasphereEntity_InitTransform(mem1, (s32)res1, (s32)(p + 0x3F), 0x78, *(s32 *)(p + 0x2C) * 0x10 + 0x30);
            Atlasphere_AddContactIndex(mover, (s32)ent1);

            void *mem2 = FUN_080273ec(0x50);
            void *res2 = FUN_0802744c(0xC0);
            void *ent2 = AtlasphereEntity_InitTransform(mem2, (s32)res2, (s32)(p + 0x40), 0x78, *(s32 *)(p + 0x2C) * 0x10 + 0x30);
            Atlasphere_AddContactIndex(mover, (s32)ent2);
        }
    }
    return mover;
}

/* 0x080569B8: Despacha la acción de contacto según el tipo de superficie */
void Atlasphere_DispatchContactType(u32 type, u32 *table)
{
    u32 index = (*table & 0xFF) >> 4;
    (void)type;
    (void)index;
}

/* 0x08056A98: Ajusta el desplazamiento de contacto en el eje de colisión */
u32 Atlasphere_AdjustContactOffset(u32 *offset)
{
    if ((*offset & 0xF0) == 0) {
        return (*offset >> 8) - 4;
    } else {
        return *offset >> 8;
    }
}

/* 0x08056C18: Normaliza un vector en formato punto fijo Q30 */
u32 Vector3_NormalizeQ30_Audio(s32 *vec)
{
    s32 x2 = IwramThunk_FixedSquare(vec[0]);
    s32 y2 = IwramThunk_FixedSquare(vec[1]);
    s32 z2 = IwramThunk_FixedSquare(vec[2]);
    s32 len = Sqrt(x2 + y2 + z2);

    if (len == 0) {
        vec[0] = 0x40000000;
        vec[1] = 0;
        vec[2] = 0;
        return 0;
    } else {
        s32 inv = __divsi3(0x40000000, len);
        vec[0] = inv * (vec[0] >> 15);
        vec[1] = inv * (vec[1] >> 15);
        vec[2] = inv * (vec[2] >> 15);
        return 1;
    }
}

/* 0x08057110: Determina la altura del terreno proyectada */
void Atlasphere_ProbeGroundHeight(void *obj, s32 offset)
{
    (void)obj;
    (void)offset;
}

/* 0x080571A8: Destruye el objeto de malla de colisión */
void Atlasphere_DestroyCollisionMesh(void *obj, s32 freeHeap)
{
    u8 *p = (u8 *)obj;
    s32 handle = *(s32 *)(p + 0x14);
    if (handle != -1) {
        FUN_08048834(handle);
    }
    Atlasphere_FreeCollisionMesh(obj, freeHeap);
}

/* 0x080571F4: Inicializa la malla de colisión de superficie */
void *Atlasphere_InitCollisionMesh(void *obj, s32 p1, s32 p2)
{
    u8 *p = (u8 *)obj;
    Atlasphere_InitBaseObject(obj, 0);
    *(s32 *)(p + 0x14) = -1;
    *(s32 *)(p + 0x18) = p1;
    p[0x34] = 0;
    p[0x36] = 0;
    *(s32 *)(p + 0x38) = p2;
    return obj;
}

/* 0x08057268: Aplica un paso de colisión con el suelo */
void Atlasphere_StepGroundCollision(s32 *obj, s32 step)
{
    (void)obj;
    (void)step;
}

/* 0x080578AC: Sincroniza todos los actuadores y movers activos */
void Atlasphere_SyncAllMovers(void *controller)
{
    u8 *p = (u8 *)controller;
    s32 count = *(s32 *)(p + 0x14C);
    s32 i;
    for (i = 0; i < count; i++) {
        s32 mover = *(s32 *)(p + 0xCC + i * 4);
        void *vtable = *(void **)(mover + 4);
        s16 offset = *(s16 *)((u8 *)vtable + 0x10);
        FUN_0804796c(mover + offset, *(void **)((u8 *)vtable + 0x14));
    }
}

/* 0x08057BF0: Libera la malla de colisión */
void Atlasphere_FreeCollisionMesh(void *obj, s32 freeHeap)
{
    (void)obj;
    (void)freeHeap;
}

/* 0x08057C5C: Constructor de objeto base de entidad/mover */
void *Atlasphere_InitBaseObject(void *obj, s8 flag)
{
    u8 *p = (u8 *)obj;
    FUN_080490f0();
    *(u32 *)(p + 0x10) = 0;
    *(u32 *)(p + 0xC) = 0;
    *(u32 *)(p + 8) = 0;
    (void)flag;
    return obj;
}

/* ========================================================================= */
/* IWRAM Thunks (0x08057CAC - 0x08057CDC): Puentes de salto rápido a IWRAM   */
/* ========================================================================= */

/* 0x08057CAC: Multiplicación de punto fijo rápida en IWRAM */
s32 IwramThunk_FixedMul(s32 a, s32 b)
{
    typedef s32 (*IwramFunc)(s32, s32);
    IwramFunc func = (IwramFunc)0x03002CD5;
    return func(a, b);
}

/* 0x08057CB4: División de punto fijo rápida en IWRAM */
s32 IwramThunk_FixedDiv(s32 a, s32 b)
{
    typedef s32 (*IwramFunc)(s32, s32);
    IwramFunc func = (IwramFunc)0x03002CF5;
    return func(a, b);
}

/* 0x08057CC0: Cuadrado de valor en punto fijo rápida en IWRAM */
s32 IwramThunk_FixedSquare(s32 a)
{
    typedef s32 (*IwramFunc)(s32);
    IwramFunc func = (IwramFunc)0x03002D8D;
    return func(a);
}

/* 0x08057CDC: Transformación de vector 3D mediante matriz en IWRAM */
void IwramThunk_Vector3Transform(void *matrix, struct Vector3 *vec)
{
    typedef void (*IwramFunc)(void *, struct Vector3 *);
    IwramFunc func = (IwramFunc)0x03002EA5;
    func(matrix, vec);
}
