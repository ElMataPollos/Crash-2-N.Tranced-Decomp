#ifndef GUARD_GAME_ENTITIES_PROJECTILE_H
#define GUARD_GAME_ENTITIES_PROJECTILE_H

#include "core.h"

/* Estructuras del Subsistema de Partículas y Proyectiles (Vicarious Visions GBA)
 * Tamaños exactos en ROM:
 *   - struct ParticleNode: 0x18 (24 bytes)
 *   - struct ParticlePool: cabecera con listas (0x00..0x28), nodos (0x2C), freeNodes (0x62C)
 */

struct ParticleNode {
    s32 field0;
    s32 field4;
    s32 id;
    s32 value;
    struct ParticleNode *prev;
    struct ParticleNode *next;
};

struct ParticlePool {
    struct ParticleNode *heads[5];
    struct ParticleNode *tails[5];
    s32 freeCount;
    struct ParticleNode nodes[64];
    struct ParticleNode *freeNodes[64];
};

/* ========================================================================= */
/* Funciones de Proyectiles y Despacho (src/game/entities/projectile.c)      */
/* ========================================================================= */

u64 Projectile_StepTrajectory(void *channel, void *pattern, void *track, u32 mode);
void Projectile_InitChannel(void *channel);
u64 Projectile_UpdateChannel(void *channel, void *pattern);
void Projectile_MixSamples(u32 *params);
void Projectile_MixSampleBranch1(void);
void Projectile_MixSampleBranch2(void);

void _call_via_r0(void (*func)(void));
void _call_via_r1(void *arg, void (*func)(void *));
void _call_via_r2(void *arg0, void *arg1, void (*func)(void *, void *));
void _call_via_r3(void *arg0, void *arg1, void *arg2, void (*func)(void *, void *, void *));
void _call_via_r4(void *arg0, void *arg1, void *arg2, void *arg3, void (*func)(void *, void *, void *, void *));

s32 __divsi3(s32 a, s32 b);
void __div0(void);
u32 __udivsi3(u32 num, u32 den);
u32 __umodsi3(u32 num, u32 den);

void Projectile_DispatchCallback(void *obj);
void Projectile_CalcCollisionMeshVertex(s32 *outPos, s32 modelIdx, s32 vertexIdx);

/* ========================================================================= */
/* Funciones de Partículas y Sprites OAM (src/game/entities/particle_fx.c)   */
/* ========================================================================= */

void ParticleFx_FreeNode(struct ParticlePool *pool, struct ParticleNode *node);
struct ParticleNode *ParticleFx_AllocNode(struct ParticlePool *pool);
struct ParticleNode *ParticleFx_FindNode(struct ParticlePool *pool, s32 listIdx, s32 id);
struct ParticleNode *ParticleFx_RemoveNodeFromList(struct ParticlePool *pool, s32 listIdx, struct ParticleNode *node);
void ParticleFx_UnlinkNode(struct ParticlePool *pool, s32 listIdx, struct ParticleNode *node);
void ParticleFx_InsertNode(struct ParticlePool *pool, s32 listIdx, struct ParticleNode *node);
void ParticleFx_InitPool(struct ParticlePool *pool, s32 capacity);
s32 ParticleFx_Deactivate(struct ParticlePool *pool, s32 listIdx, s32 id, s32 *outValue);
void ParticleFx_Spawn(struct ParticlePool *pool, s32 f0, s32 f4, s32 id, s32 value);

void ParticleFx_FreeSprite(s32 spriteIdx);
void ParticleFx_SetSpriteFlip(s32 spriteIdx, u32 flipFlags);
void ParticleFx_SetSpritePalette(s32 spriteIdx, u32 palette);
void *ParticleFx_GetSpriteTileVram(s32 spriteIdx);
void ParticleFx_AllocSpriteTiles(s32 width, s32 height, u32 colorMode, void *srcTiles);
void ParticleFx_DestroySprite(s32 spriteIdx);

#endif /* GUARD_GAME_ENTITIES_PROJECTILE_H */
