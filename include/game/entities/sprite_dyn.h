#ifndef GUARD_GAME_ENTITIES_SPRITE_DYN_H
#define GUARD_GAME_ENTITIES_SPRITE_DYN_H

#include "core.h"
#include "engine/util/math_util.h"
#include "engine/util/aabb.h"
#include "engine/gfx/sprite_pipeline.h"
#include "game/entities/entity.h"

/* Subsistema de Entidades Dinámicas, Sprites Dinámicos y Sondeo de Terreno (Vicarious Visions GBA)
 * Mapeo 1:1 verificado contra baserom.gba en el rango 0x08024000 - 0x08028000 (66 funciones):
 *   - src/engine/sys/heap_alloc.c:        0x080273C4 - 0x080273EC (4 funciones de montículo)
 *   - src/game/entities/sprite_dyn.c:     0x0802449C - 0x08027280 y 0x0802744C - 0x08027E2C (62 funciones)
 */

/* ========================================================================= */
/* Estructuras de Datos                                                      */
/* ========================================================================= */

struct probe_viewport {
    void *tilemapHeader;            // 0x00: Puntero a cabecera del mapa de tiles
    void *decompBuffer;             // 0x04: Buffer intermedio de descompresión
    void *tileBuffer;               // 0x08: Buffer de tiles 2D
    s32 scrollX;                    // 0x0C: Posición X de desplazamiento
    s32 scrollY;                    // 0x10: Posición Y de desplazamiento
    u8 shiftX;                      // 0x14: Subcuadrante X
    u8 shiftY;                      // 0x15: Subcuadrante Y
    u8 pad16[10];                   // 0x16..0x1F
    s32 callbackOffset;             // 0x20: Desplazamiento relativo para callback
    void (*callback)(void);         // 0x24: Puntero de función de actualización
    u8 pad28[4];                    // 0x28..0x2B
    void *auxObj;                   // 0x2C: Objeto auxiliar / controlador asociado
    s32 status;                     // 0x30: Estado del viewport
};

struct probe_tile_layer {
    void *blocks[14];               // 0x00..0x37: Bloques desempaquetados en caché
    s32 blockIds[14];               // 0x38..0x6F: Identificadores de bloques
    s32 width;                      // 0x70: Ancho de capa en tiles
    s32 height;                     // 0x74: Alto de capa en tiles
    s32 pitch;                      // 0x78: Paso de fila en memoria
};

struct dyn_entity {
    s32 x;                          // 0x00: Coordenada X fija (8.8 o 16.16)
    s32 y;                          // 0x04: Coordenada Y fija
    s32 vx;                         // 0x08: Velocidad X
    s32 vy;                         // 0x0C: Velocidad Y
    void *target;                   // 0x10: Puntero a entidad / objetivo
    u32 state;                      // 0x14: Estado de la máquina de estados
    u32 flags;                      // 0x18: Banderas de entidad
    s32 gravity;                    // 0x1C: Gravedad acumulada / modo
    s32 targetX;                    // 0x20: Coordenada objetivo X
    s32 targetY;                    // 0x24: Coordenada objetivo Y
    u8 pad28[4];                    // 0x28..0x2B
    void *frame;                    // 0x2C: Frame gráfico o textura
    s32 animTimer;                  // 0x30: Temporizador de animación
    u32 bitFlags;                   // 0x34: Máscara de bits de estado
    u8 pad38[8];                    // 0x38..0x3F
    void (*updateCallback)(void *); // 0x40: Callback de actualización
    s32 timer;                      // 0x44: Temporizador interno
    u8 pad48[24];                   // 0x48..0x5F
    s32 paletteIndex;               // 0x60: Índice de paleta asignada
    u8 pad64[4];                    // 0x64..0x67
    void *groupTable;               // 0x68: Puntero a tabla de grupo de sprites
};

struct dyn_sprite_node {
    s32 x;                          // 0x00: Coordenada X
    s32 y;                          // 0x04: Coordenada Y
    s32 z;                          // 0x08: Coordenada Z / elevación
    s32 vx;                         // 0x0C: Velocidad X
    s32 vy;                         // 0x10: Velocidad Y
    s32 vz;                         // 0x14: Velocidad Z
    u8 pad18[20];                   // 0x18..0x2B
    void *frame;                    // 0x2C: Puntero de frame
    u8 pad30[20];                   // 0x30..0x43
    s32 timer;                      // 0x44: Temporizador
    u8 pad48[24];                   // 0x48..0x5F
    s32 animState;                  // 0x60: Estado de animación
};

struct dyn_sprite_group {
    s32 activeCount;                // 0x00: Cantidad de nodos activos
    s32 flags;                      // 0x04: Banderas del grupo
    s32 timer;                      // 0x08: Temporizador general
    s32 subState;                   // 0x0C: Sub-estado
    s32 state;                      // 0x10: Estado principal
    s32 mode;                       // 0x14: Modo de simulación
    u8 isSpecial;                   // 0x18: Indicador de modo especial
    u8 pad19[3];                    // 0x19..0x1B
    s32 groupMode;                  // 0x1C: Modo de grupo
    u8 pad20[72];                   // 0x20..0x67
    struct dyn_sprite_node *nodes;  // 0x68: Puntero a array de nodos (100 bytes c/u)
};

/* ========================================================================= */
/* 1. Terrain Probe & Map Resolvers (0x0802449C - 0x0802505C)                */
/* ========================================================================= */

u32 Probe_DecompressTileMap(void *viewport, s32 blockIndex, void *destBuffer);
void Probe_UpdateMapScroll(void *viewport, s32 *pos);
u64 Probe_GetScreenTileCoord(void *viewport, s32 x, s32 y, u32 *outShift);
void Probe_DecompressRow(void *viewport, s32 row);
void Probe_DecompressCol(void *viewport, s32 col);
void Probe_DestroyMapViewport(void *viewport, u32 flags);
void Probe_ClampBoundingBox(void *ctx, s32 *box);
void Probe_ScaleBoundingBox(void *ctx, s32 *box);
void Probe_TranslateBoundingBox(s32 *box, const s32 *delta);
void *Probe_GetTileLayerBlock(void *layer, s32 blockId);
u64 Probe_CheckTileCollisionType(void *layer, u32 tileX, u32 tileY);
u64 Probe_RaycastHorizontal(void *layer, u32 x, u32 y, s32 span, u8 *outFlags);
u64 Probe_RaycastVertical(void *layer, u32 x, u32 y, s32 span, u8 *outFlags);
void Probe_UnpackTileBlock(void *layer, s32 blockId, u16 *dest);
u64 Probe_GetTileHeightAt(void *layer, u32 x, u32 y, u8 *outType, u32 *outHeight);

/* ========================================================================= */
/* 2. Dynamic Entity Management & Allocation (0x08025688 - 0x0802604C)       */
/* ========================================================================= */

void DynEntity_SetBitFlag(void *entityMgr, s32 bitIdx);
u64 DynEntity_TestBitFlag(void *entityMgr, s32 bitIdx);
u64 DynEntity_SpawnRelative(void);
u64 DynEntity_Create(void *mgr, u32 spriteType, u8 subType, u32 x, u32 y, u32 z, s8 facing);
u64 DynEntity_SpawnWithParams(void *mgr, void *params, u32 extra, s32 offset, s8 facing);
void DynEntity_Destroy(void *entity, u32 flags);
u64 DynEntity_SortActiveList(void *mgr);
void DynEntity_ClearAll(void *mgr);
void DynEntity_UpdateActiveList(void *mgr);
void DynEntity_ResetManager(void);
void DynEntity_DispatchCallbacks(void *mgr, s32 arg1, s32 arg2, s32 arg3);
void DynEntity_Free(void *mgr, void *entity, s32 slot);
void *DynEntity_Alloc(void *mgr, u32 size, s32 slot);
void DynEntity_StepPhysicsX(void *entity, s32 dt, s32 step);
void DynEntity_StepPhysicsY(void *entity, s32 dt, s32 step);
void DynSprite_PrepareRender(void *sprite);

/* ========================================================================= */
/* 3. Dynamic Sprite Rendering & Terrain Collision (0x08026064 - 0x08027280) */
/* ========================================================================= */

void DynSprite_RenderList(void *mgr, s32 count);
void DynSprite_Cleanup(void *mgr, u32 flags);
void DynSprite_SortByPriority(void *mgr);
void DynSprite_TickAnimation(void *mgr, u32 ticks);
u64 Probe_ResolveTerrainContact(void *entity, s32 mode, s32 *outPos);
void Probe_CheckGroundContact(void *entity, s32 x, s32 y);
void DynEntity_RenderManagerPass(void *mgr);
u64 Probe_CheckCeilingContact(void *entity, s32 *outElevation, s32 step);
u64 Probe_CheckFloorContact(void *entity, u32 *outElevation, s32 step);
u64 Probe_GetPointElevation(void *layer, s32 x, s32 y);
u64 Probe_CheckSlopeHorizontal(void *layer, u32 *outSlope, s32 *outHeight);
u64 Probe_CheckSlopeVertical(void *layer, s32 *outSlope, s32 *outHeight);
u64 Probe_GetTileAttributes(void *layer, u32 x, u32 y);
void DynEntity_FollowCamera(s32 *entity);
void DynEntity_UpdatePatrolAI(s32 *entity);
void DynEntity_SeekTarget(s32 *entity);
void DynEntity_FleeTarget(s32 *entity);
u32 DynEntity_StepStateMachine(s32 *entity);
void DynEntity_ApplyGravity(s32 *entity);
void DynEntity_ResolveTerrainCollision(s32 *entity, void *hitbox);

/* ========================================================================= */
/* 4. Dynamic Sprite Object & Group Manager (0x0802744C - 0x08027E2C)        */
/* ========================================================================= */

u32 DynSprite_GetTableEntry(s32 index);
u32 DynSprite_HashLookup(const char *name);
void DynSprite_InitTransform(s32 *group);
u64 DynSprite_AttachToCamera(void *group);
void DynSprite_SetAnimState(void *node, u32 state);
void DynSprite_SyncPalette(void *node);
void DynSprite_SubmitToPipeline(void *node, u32 flags, s32 offset);
void DynSprite_InitGroup(void *group, s32 mode);
void DynSprite_UpdateGroup(s32 *group);
void DynSprite_PostStepGroup(void *group);
void DynSprite_DispatchStateMachine(void *group);

#endif /* GUARD_GAME_ENTITIES_SPRITE_DYN_H */
