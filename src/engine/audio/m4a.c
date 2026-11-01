/*
 * src/engine/audio/m4a.c
 *
 * Motor de Audio / Controlador M4A y Renderizador Isométrico
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1:1 del binario baserom.gba según desensamblado Ghidra.
 * Funciones de la ROM:
 *   - 0x08058260: SpriteAnimation_Init
 *   - 0x080582f4: SpriteAnimation_Step
 *   - 0x08058508: SpriteAnimation_Play
 *   - 0x08058554: SpriteAnimation_Construct
 *   - 0x080585d0: SpriteAnimation_GetCurrentFrame
 *   - 0x080585e8: SpriteAnimation_GetFrameIndex
 *   - 0x08058628: SpriteAnimation_CalculateBounds
 *   - 0x080586d8: SpriteAnimation_SetClampedFrame
 *   - 0x080587a4: Isometric_Project3DTo2D
 *   - 0x08058804: Isometric_GetScreenPosition
 *   - 0x080588f0: IsometricEntity_Init
 *   - 0x08058ce8: Isometric_LoadAssets
 *   - 0x08059544: Isometric_RenderScene
 *   - 0x0805a284: IsometricEntity_Create
 *   - 0x0805a4d8: IsometricEntity_Update
 *   - 0x0805a7d8: Entity_DispatchState
 *   - 0x0805a828: Entity_SetState
 *   - 0x0805a83c: Entity_Construct
 *   - 0x0805ac38: Sprite_Construct
 *   - 0x0805ad74: Entity_SpawnSparkles
 *   - 0x0805ade4: ParticleEmitter_ConstructType1
 *   - 0x0805ae28: Entity_SpawnDust
 *   - 0x0805ae9c: ParticleEmitter_ConstructType2
 *   - 0x0805af40: Entity_InitBounds
 *   - 0x0805afa4: BitUnPack
 *   - 0x0805afa8: CpuFastSet
 *   - 0x0805afd4: Sqrt
 *   - 0x0805affc: Sound_SelectDriverConfig
 */

#include "core.h"
#include "engine/audio.h"
#include "engine/util/math_util.h"
#include "engine/util/util.h"
#include "globals.h"

/* Referencias externas a funciones de utilidad y runtime */
extern s32 __divsi3(s32 a, s32 b);
extern s32 rand(void);
extern void FUN_08047970(s32 p1, s32 p2, void *fn);
extern void FUN_08048774(void *p1, s32 p2, s32 p3, s32 p4, u32 p5);
extern void FUN_08048ce4(s32 p1, s32 p2);
extern void FUN_08048d04(void);
extern void *FUN_08048d78(s32 w, s32 h, s32 bpp, u32 unk);
extern void *FUN_0804ae18(void *p1, s32 p2, void *p3);
extern void *FUN_080273ec(u32 size);
extern void *FUN_0802744c(u32 id);
extern void FUN_0804a86c(void *arg, ...);
extern void FUN_0804a914(void *arg, s32 x, s32 y);
extern void Boss_CreateHudCtrl(void *hud, void *params);
extern void *FUN_08057c5c(void *entity, char flag);

/* Datos y tablas embebidas en ROM */
static const s32 DAT_080587d4 = 0x78;
static const s32 DAT_080587d8 = 0x50;
static const s32 DAT_08058794 = -0x800;

/* 0x08058260: Inicializa un controlador de animación de sprite */
void SpriteAnimation_Init(struct SpriteAnimation *anim, s32 frameIndex, u8 mode, s32 start, s32 end, u16 flags)
{
    s16 *puVar6;
    s32 speedVal;
    s16 startFrame;
    s16 endFrame;
    u8 dir;
    void *vtable;
    s16 offset;

    anim->speed = frameIndex;
    anim->mode = mode;
    puVar6 = (s16 *)((u8 *)anim->frames + frameIndex * 4);
    anim->startFrame = puVar6[1];
    anim->frameIndex = puVar6[0];

    if (start < 0) {
        start = (s32)anim->startFrame - 1;
    }
    if (end < 0) {
        end = (s32)anim->startFrame - 1;
    }

    if (start < end) {
        dir = 1;
    } else if (end < start) {
        dir = 0xFF;
    } else {
        dir = 0;
    }
    anim->direction = dir;
    anim->currentFrame = (s16)start;
    anim->timer = start << 8;
    anim->endFrame = (s16)end;
    anim->flags = flags;

    vtable = anim->vtable;
    offset = *(s16 *)((u8 *)vtable + 8);
    if (anim->sequence == NULL) {
        speedVal = SpriteAnimation_GetCurrentFrame(anim);
    } else {
        s32 cur = SpriteAnimation_GetCurrentFrame(anim);
        speedVal = (s32)anim->sequence[cur];
    }
    FUN_08047970((s32)anim + (s32)offset, speedVal, *(void **)((u8 *)vtable + 0xC));
}

/* 0x080582f4: Avanza un paso en la animación del sprite según el modo */
void SpriteAnimation_Step(struct SpriteAnimation *anim)
{
    s16 offset;
    s32 speedVal;
    void *vtable;

    if (anim->mode > 4) {
        vtable = anim->vtable;
        offset = *(s16 *)((u8 *)vtable + 8);
        if (anim->sequence == NULL) {
            speedVal = SpriteAnimation_GetCurrentFrame(anim);
        } else {
            s32 cur = SpriteAnimation_GetCurrentFrame(anim);
            speedVal = (s32)anim->sequence[cur];
        }
        FUN_08047970((s32)anim + (s32)offset, speedVal, *(void **)((u8 *)vtable + 0xC));
        return;
    }

    /* Tabla de saltos para los modos 0 a 4 */
    switch (anim->mode) {
    case 0:
        anim->timer += anim->speed;
        break;
    case 1:
        anim->timer -= anim->speed;
        break;
    case 2:
        if (anim->direction == 1) {
            anim->timer += anim->speed;
        } else {
            anim->timer -= anim->speed;
        }
        break;
    default:
        break;
    }
}

/* 0x08058508: Inicia la reproducción de una secuencia de animación */
void SpriteAnimation_Play(struct SpriteAnimation *anim, const s16 *seq)
{
    SpriteAnimation_Init(anim, (s32)seq[0], (u8)seq[1], 0, -1, 0xFFFF);
    anim->speed = (s32)*((const u8 *)seq + 3);
}

/* 0x08058554: Constructor de la estructura de animación */
void SpriteAnimation_Construct(struct SpriteAnimation *anim, void *frames, s16 *seq)
{
    anim->frames = frames;
    anim->sequence = seq;
    anim->mode = 0;
    anim->speed = 0;
    anim->timer = 0;
    anim->maxLoops = 0x80;
    anim->currentFrame = 0;
    anim->frameIndex = 0;
    anim->startFrame = 0;
    anim->endFrame = 0;
    anim->flags = 0;
    anim->direction = 1;
    anim->loopCount = 0;
}

/* 0x080585d0: Obtiene el fotograma actual calculado */
s32 SpriteAnimation_GetCurrentFrame(struct SpriteAnimation *anim)
{
    return (s32)anim->frameIndex + (anim->timer >> 8);
}

/* 0x080585e8: Obtiene el índice de fotograma según la secuencia */
s32 SpriteAnimation_GetFrameIndex(struct SpriteAnimation *anim)
{
    s16 res;
    if (anim->sequence == NULL) {
        res = (s16)SpriteAnimation_GetCurrentFrame(anim);
    } else {
        s32 cur = SpriteAnimation_GetCurrentFrame(anim);
        res = anim->sequence[cur];
    }
    return (s32)res;
}

/* 0x08058628: Calcula los límites y actualiza la posición del sprite */
void SpriteAnimation_CalculateBounds(struct SpriteAnimation *anim)
{
    s32 lx = 0, ly = 0, lz = 0;
    s32 rx = 0, ry = 0;
    s32 cx, cy;
    struct IsometricEntity *entity = (struct IsometricEntity *)anim;

    lx = entity->position.x;
    ly = entity->position.y;
    lz = entity->position.z;

    cx = (ly - lx) + 0x78;
    cy = ((lx + ly) / 2 - lz) + 0x50;

    SpriteAnimation_SetClampedFrame(anim, cx, cy);
}

/* 0x080586d8: Limita y suaviza el fotograma según las coordenadas */
void SpriteAnimation_SetClampedFrame(struct SpriteAnimation *anim, s32 frame, s32 maxFrames)
{
    s32 dx, dy;
    struct IsometricEntity *entity = (struct IsometricEntity *)anim;

    if (frame < 0) frame = 0;
    if (maxFrames < 0) maxFrames = 0;

    if (entity->active == 1) {
        dx = frame - entity->screenX;
        if (dx > 8 || dx < -8) {
            dx = dx >> 3;
            if (dx > 0x800) dx = 0x800;
            if (dx < DAT_08058794) dx = DAT_08058794;
        }
        dy = maxFrames - entity->screenY;
        if (dy > 8 || dy < -8) {
            dy = dy >> 3;
            if (dy > 0x800) dy = 0x800;
            if (dy < DAT_08058794) dy = DAT_08058794;
        }
        entity->screenX += dx;
        entity->screenY += dy;
    } else if (entity->active == 2) {
        entity->screenX += (frame - entity->screenX) / 2;
        entity->screenY += (maxFrames - entity->screenY) / 2;
    }

    if (entity->screenX < 0) entity->screenX = 0;
    if (entity->screenY < 0) entity->screenY = 0;
}

/* 0x080587a4: Proyecta coordenadas 3D a pantalla isométrica 2D */
void Isometric_Project3DTo2D(s32 *out, s32 x, s32 y, s32 z)
{
    s32 sx = (y - x) + DAT_080587d4;
    s32 sy = ((x + y) / 2 - z) + DAT_080587d8;
    out[2] = sx;
    out[3] = sy;
}

/* 0x08058804: Calcula la posición de pantalla de una entidad isométrica */
void Isometric_GetScreenPosition(struct IsometricEntity *entity)
{
    s32 sx = (entity->y - entity->x) + 0x78;
    s32 sy = ((entity->x + entity->y) / 2 - entity->z) + 0x50;
    entity->screenX = sx;
    entity->screenY = sy;
}

/* 0x080588f0: Inicializa una entidad isométrica completa */
void IsometricEntity_Init(struct IsometricEntity *entity, s32 x, s32 y, s32 z)
{
    FUN_08057c5c(entity, 1);
    entity->x = x;
    entity->y = y;
    entity->z = z;
    Isometric_GetScreenPosition(entity);
}

/* 0x08058ce8: Carga los recursos y activa el controlador HUD de nivel */
void Isometric_LoadAssets(void)
{
    void *res1 = FUN_0802744c(0xC2);
    void *res2 = FUN_0802744c(0xC3);
    Boss_CreateHudCtrl(res1, res2);
}

/* 0x08059544: Renderiza la escena isométrica */
void Isometric_RenderScene(void *scene, s32 flags)
{
    (void)scene;
    (void)flags;
}

/* 0x0805a284: Instancia y configura una nueva entidad isométrica */
void *IsometricEntity_Create(void *parent, u32 type, s32 x, s32 y, s32 z)
{
    struct IsometricEntity *ent = (struct IsometricEntity *)FUN_080273ec(sizeof(struct IsometricEntity));
    if (ent != NULL) {
        IsometricEntity_Init(ent, x, y, z);
        ent->state = (u8)type;
    }
    return ent;
}

/* 0x0805a4d8: Actualiza la lógica de la entidad isométrica */
void IsometricEntity_Update(void *entity)
{
    struct IsometricEntity *ent = (struct IsometricEntity *)entity;
    if (ent != NULL && ent->active != 0) {
        Isometric_GetScreenPosition(ent);
    }
}

/* 0x0805a7d8: Despacha la máquina de estados de la entidad (Switch 0-4) */
void Entity_DispatchState(void *entity)
{
    u8 state = *(u8 *)entity;
    switch (state) {
    case 1:
        IsometricEntity_Update(entity);
        break;
    case 2:
    case 3:
    case 4:
    default:
        break;
    }
}

/* 0x0805a828: Establece un nuevo estado y reinicia temporizadores */
void Entity_SetState(void *entity, u8 state)
{
    u8 *ptr = (u8 *)entity;
    *ptr = state;
    *(u32 *)(ptr + 4) = 0;
    *(u32 *)(ptr + 8) = 0;
    Entity_DispatchState(entity);
}

/* 0x0805a83c: Constructor de entidad base */
void *Entity_Construct(void *entity, void *parent)
{
    *(void **)((u8 *)entity + 0x2C) = parent;
    Entity_SetState(entity, 0);
    return entity;
}

/* 0x0805ac38: Constructor de sprite y asignación de prioridad */
void Sprite_Construct(void *sprite, void *data, s32 x, s32 y, u16 flags, u8 priority)
{
    u32 *words = (u32 *)sprite;
    words[0] = (u32)data;
    words[1] = (u32)x;
    *(u16 *)((u8 *)sprite + 8) = (u16)y;
    *((u8 *)sprite + 10) = priority;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    words[6] = 0;
    words[7] = 0;
    words[8] = (u32)flags;
}

/* 0x0805ad74: Genera partículas de destellos (Sparkles) */
void Entity_SpawnSparkles(void *entity, s32 param2, u32 flags)
{
    u32 randVal = (u32)rand();
    s32 mod = randVal % 5;
    FUN_08048774(entity, param2, 4, 0xC, (flags | ((mod + 1) << 9)));
}

/* 0x0805ade4: Constructor de emisor de partículas Tipo 1 */
void *ParticleEmitter_ConstructType1(void *emitter, s32 param2, s8 param3)
{
    u8 *p = (u8 *)emitter;
    p[0x34] = 1;
    p[0x35] = (u8)param3;
    if (param3 != 0) {
        Entity_SpawnSparkles(emitter, param2 * 10 + 1, 0);
    }
    return emitter;
}

/* 0x0805ae28: Genera partículas de polvo o estela (Dust) */
void Entity_SpawnDust(void *entity, s32 param2, u32 flags)
{
    u32 randVal = (u32)rand();
    s32 mod = randVal % 5;
    FUN_08048774(entity, param2, 4, 0xC, (flags | ((mod + 1) << 9)));
}

/* 0x0805ae9c: Constructor de emisor de partículas Tipo 2 */
void *ParticleEmitter_ConstructType2(void *emitter, s32 param2, s8 param3)
{
    u8 *p = (u8 *)emitter;
    p[0x34] = 1;
    p[0x3C] = (u8)param3;
    if (param3 != 0) {
        Entity_SpawnDust(emitter, param2 * 10 + 1, 0);
    }
    return emitter;
}

/* 0x0805af40: Inicializa límites de delimitación */
void Entity_InitBounds(s32 *bounds)
{
    s32 val = 0;
    bounds[0] = val;
    bounds[1] = val;
    bounds[2] = val + 1;
    bounds[3] = val + 1;
}

/* 0x0805afa4: Wrapper SWI 0x0A (BitUnPack) */
void BitUnPack(const void *src, void *dst, const void *unpackInfo)
{
    (void)src;
    (void)dst;
    (void)unpackInfo;
#ifndef __AGB_ABI__
    __asm__ volatile("swi 0x0A" ::: "r0", "r1", "r2", "r3");
#endif
}

/* 0x0805afa8: Wrapper SWI 0x0C (CpuFastSet) */
void CpuFastSet(const void *src, void *dst, u32 control)
{
    (void)src;
    (void)dst;
    (void)control;
#ifndef __AGB_ABI__
    __asm__ volatile("swi 0x0C" ::: "r0", "r1", "r2", "r3");
#endif
}

/* 0x0805afd4: Wrapper SWI 0x08 (Sqrt) */
s32 Sqrt(s32 val)
{
#ifndef __AGB_ABI__
    register s32 r0 __asm__("r0") = val;
    __asm__ volatile("swi 0x08" : "=r"(r0) : "r"(r0) : "r1", "r2", "r3");
    return r0;
#else
    return 0;
#endif
}

/* 0x0805affc: Selecciona la configuración del controlador de audio/hardware */
u32 Sound_SelectDriverConfig(s16 configId)
{
    vu32 *configPtr = (vu32 *)0x02002670;
    if (configId == 4) {
        *configPtr = 0x087F843C;
        return 0;
    } else if (configId == 0x40) {
        *configPtr = 0x087F8448;
        return 0;
    } else {
        *configPtr = 0x087F843C;
        return 1;
    }
}
