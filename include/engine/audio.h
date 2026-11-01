#ifndef GUARD_ENGINE_AUDIO_H
#define GUARD_ENGINE_AUDIO_H

#include "core.h"
#include "gba/gba.h"

/* Motor de Audio y Reproductor de Sonido (Sound & M4A/GAX Audio Driver)
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 *
 * Mapeo de ROM:
 *   - 0x08054BD4 - 0x0805B000: Motor de Animación, Proyección Isométrica,
 *     Thunks IWRAM, BIOS Call Wrappers y Configurador del Driver de Audio.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Registros de Control de Audio Direct Sound / PSG del GBA */
#define REG_SOUND1CNT_L    (*(vu16 *)(REG_BASE + 0x60))
#define REG_SOUND1CNT_H    (*(vu16 *)(REG_BASE + 0x62))
#define REG_SOUND1CNT_X    (*(vu16 *)(REG_BASE + 0x64))
#define REG_SOUND2CNT_L    (*(vu16 *)(REG_BASE + 0x68))
#define REG_SOUND2CNT_H    (*(vu16 *)(REG_BASE + 0x6C))
#define REG_SOUND3CNT_L    (*(vu16 *)(REG_BASE + 0x70))
#define REG_SOUND3CNT_H    (*(vu16 *)(REG_BASE + 0x72))
#define REG_SOUND3CNT_X    (*(vu16 *)(REG_BASE + 0x74))
#define REG_SOUND4CNT_L    (*(vu16 *)(REG_BASE + 0x78))
#define REG_SOUND4CNT_H    (*(vu16 *)(REG_BASE + 0x7C))
#define REG_SOUNDCNT_L     (*(vu16 *)(REG_BASE + 0x80))
#define REG_SOUNDCNT_H     (*(vu16 *)(REG_BASE + 0x82))
#define REG_SOUNDCNT_X     (*(vu16 *)(REG_BASE + 0x84))
#define REG_SOUNDBIAS      (*(vu16 *)(REG_BASE + 0x88))

/* Estructura para entradas en la tabla de efectos de sonido (SFX) */
struct SfxTableEntry {
    u32 slotId;
    u32 chanArg;
    u32 baseVolume;
};

/* Vector 3D en formato punto fijo */
struct Vector3 {
    s32 x;
    s32 y;
    s32 z;
};

/* Controlador de Animación de Sprites y Voces */
struct SpriteAnimation {
    void *frames;
    s16 *sequence;
    u8 mode;
    u8 unk9;
    s16 currentFrame;
    s16 frameIndex;
    s32 timer;
    s32 speed;
    s16 loopCount;
    s16 maxLoops;
    s16 startFrame;
    s16 endFrame;
    u16 flags;
    u8 direction;
    u8 pad[3];
    void *vtable;
};

/* Estructura de Entidad Isométrica / Emisor */
struct IsometricEntity {
    void *vtable;
    s32 x;
    s32 y;
    s32 z;
    struct Vector3 position;
    struct Vector3 velocity;
    s32 screenX;
    s32 screenY;
    u8 state;
    u8 active;
    u16 flags;
};

/* ========================================================================= */
/* Funciones en src/engine/audio/m4a.c (0x08058260 - 0x0805B000)             */
/* ========================================================================= */
void SpriteAnimation_Init(struct SpriteAnimation *anim, s32 frameIndex, u8 mode, s32 start, s32 end, u16 flags);
void SpriteAnimation_Step(struct SpriteAnimation *anim);
void SpriteAnimation_Play(struct SpriteAnimation *anim, const s16 *seq);
void SpriteAnimation_Construct(struct SpriteAnimation *anim, void *frames, s16 *seq);
s32 SpriteAnimation_GetCurrentFrame(struct SpriteAnimation *anim);
s32 SpriteAnimation_GetFrameIndex(struct SpriteAnimation *anim);
void SpriteAnimation_CalculateBounds(struct SpriteAnimation *anim);
void SpriteAnimation_SetClampedFrame(struct SpriteAnimation *anim, s32 frame, s32 maxFrames);

void Isometric_Project3DTo2D(s32 *out, s32 x, s32 y, s32 z);
void Isometric_GetScreenPosition(struct IsometricEntity *entity);
void IsometricEntity_Init(struct IsometricEntity *entity, s32 x, s32 y, s32 z);
void Isometric_LoadAssets(void);
void Isometric_RenderScene(void *scene, s32 flags);
void *IsometricEntity_Create(void *parent, u32 type, s32 x, s32 y, s32 z);
void IsometricEntity_Update(void *entity);

void Entity_DispatchState(void *entity);
void Entity_SetState(void *entity, u8 state);
void *Entity_Construct(void *entity, void *parent);
void Sprite_Construct(void *sprite, void *data, s32 x, s32 y, u16 flags, u8 priority);
void Entity_SpawnSparkles(void *entity, s32 param2, u32 flags);
void *ParticleEmitter_ConstructType1(void *emitter, s32 param2, s8 param3);
void Entity_SpawnDust(void *entity, s32 param2, u32 flags);
void *ParticleEmitter_ConstructType2(void *emitter, s32 param2, s8 param3);
void Entity_InitBounds(s32 *bounds);

/* BIOS SWI Helpers en ROM */
void BitUnPack(const void *src, void *dst, const void *unpackInfo);
void CpuFastSet(const void *src, void *dst, u32 control);
s32 Sqrt(s32 val);
u32 Sound_SelectDriverConfig(s16 configId);

/* ========================================================================= */
/* Funciones en src/engine/audio/sound.c (0x08055A90 - 0x08057C5C)           */
/* ========================================================================= */
s32 Atlasphere_CalcSlopeForce(void *obj, s32 *outForce);
void *Atlasphere_InitPhysicsState(void *obj, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5);
void Atlasphere_CleanupPhysics(void *obj, s32 freeHeap);
void Atlasphere_AddContactIndex(void *obj, s32 index);
void *AtlasphereMover_ConstructBase(void *mover);
void *AtlasphereEntity_InitTransform(void *entity, s32 p1, s32 p2, s32 x, s32 y);
s32 Atlasphere_GetTimeoutTicks(s32 *timer, s32 flag);
void *AtlasphereMover_Construct(void *mover, s8 p1, s8 p2);
void Atlasphere_DispatchContactType(u32 type, u32 *table);
u32 Atlasphere_AdjustContactOffset(u32 *offset);
u32 Vector3_NormalizeQ30_Audio(s32 *vec);
void Atlasphere_ProbeGroundHeight(void *obj, s32 offset);
void Atlasphere_DestroyCollisionMesh(void *obj, s32 freeHeap);
void *Atlasphere_InitCollisionMesh(void *obj, s32 p1, s32 p2);
void Atlasphere_StepGroundCollision(s32 *obj, s32 step);
void Atlasphere_SyncAllMovers(void *controller);
void Atlasphere_FreeCollisionMesh(void *obj, s32 freeHeap);
void *Atlasphere_InitBaseObject(void *obj, s8 flag);

/* Thunks IWRAM */
s32 IwramThunk_FixedMul(s32 a, s32 b);
s32 IwramThunk_FixedDiv(s32 a, s32 b);
s32 IwramThunk_FixedSquare(s32 a);
void IwramThunk_Vector3Transform(void *matrix, struct Vector3 *vec);

#ifdef __cplusplus
}
#endif

#endif /* GUARD_ENGINE_AUDIO_H */
