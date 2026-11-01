#ifndef GUARD_GAME_LEVEL_WORLD_MAP_H
#define GUARD_GAME_LEVEL_WORLD_MAP_H

/*
 * include/game/level/world_map.h
 *
 * Sistema de World Map, Mapa del Mundo, Nodos de Nivel, Selector de Portales y Hub
 * Vicarious Visions GBA Engine - Crash Bandicoot 2: N-Tranced
 * Rango ROM: 0x08010000 - 0x08014000 (~31 funciones)
 */

#include "core.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/util/math_util.h"
#include "engine/util/aabb.h"

/* Estados de interacción de nodos del mapa del mundo */
#define MAP_NODE_STATE_LOCKED      0
#define MAP_NODE_STATE_UNLOCKED    1
#define MAP_NODE_STATE_COMPLETED   2

/* Constantes de nodo y portales */
#define MAP_NODE_TYPE_PORTAL       1
#define MAP_NODE_TYPE_BONUS        2
#define MAP_NODE_TYPE_BOSS         3
#define MAP_NODE_TYPE_SECRET       10

/* Modos de trayectoria de partículas */
#define PARTICLE_MODE_BOB          0
#define PARTICLE_MODE_HOP_LEFT     1
#define PARTICLE_MODE_HOP_RIGHT    2
#define PARTICLE_MODE_HOP_UP       3
#define PARTICLE_MODE_PAYOUT       0xFF

/* Estructura de Nodo del Mapa del Mundo (0x84 bytes) */
struct MapNode {
    struct sprite_obj base;         /* 0x00 - 0x5F: Objeto sprite base (60h bytes) */
    s32 posTarget;                  /* 0x60: Posición objetivo a lo largo de la ruta */
    s32 counter;                    /* 0x64: Contador de interpolación/retraso */
    s32 state;                      /* 0x68: Estado de activación / banderas coleccionables */
    s8 priority;                    /* 0x6C: Prioridad de ordenamiento */
    u8 stateFlag;                   /* 0x6D: Bandera de nodo activo */
    u8 nodeType;                    /* 0x6E: Tipo de nodo del mapa */
    u8 subState;                    /* 0x6F: Subestado de interacción */
    u8 unk_70;                      /* 0x70 */
    u8 unk_71;                      /* 0x71 */
    u8 pad_72[2];                   /* 0x72 */
    s32 destLevelId;                /* 0x74: ID del nivel de destino */
    u8 unk_78;                      /* 0x78 */
    u8 hasSubData;                  /* 0x79: Indicador de datos dinámicos asociados */
    u8 isBonusNode;                 /* 0x7A: Bandera de fase de bonificación */
    u8 pad_7B;                      /* 0x7B */
    struct MapNode *nextNode;       /* 0x7C: Puntero al siguiente nodo en la ruta */
    struct MapNode *prevNode;       /* 0x80: Puntero al nodo previo en la ruta */
};

/* Estructura de Ítems Coleccionables del Menú/Hub (0x74 bytes) */
struct MapPickup {
    struct sprite_obj base;         /* 0x00 - 0x5F: Sprite base */
    s32 velX;                       /* 0x60: Velocidad hacia la interfaz */
    s32 velY;                       /* 0x64: Velocidad vertical hacia la interfaz */
    u8 state;                       /* 0x68: Estado de recolección */
    u8 direction;                   /* 0x69: Dirección de expulsión */
    u8 animDone;                    /* 0x6A: Indicador de fin de animación */
    u8 timer;                       /* 0x6B: Temporizador de recogida */
    u8 flyMode;                     /* 0x6C: Modo de vuelo hacia el HUD */
    u8 inFly;                       /* 0x6D: Bandera de vuelo activo */
    u8 pad_6E[2];                   /* 0x6E */
    u16 scale;                      /* 0x70: Escala de renderizado */
    u8 pad_72[2];                   /* 0x72 */
};

/* Estructura de Partículas de Portal y Efectos de Destello (0x74 bytes) */
struct MapParticle {
    struct sprite_obj base;         /* 0x00 - 0x5F: Sprite base */
    s32 startX;                     /* 0x60: Coordenada X inicial */
    s32 startY;                     /* 0x64: Coordenada Y inicial */
    u8 state;                       /* 0x68: Estado de la partícula */
    u8 hopCounter;                  /* 0x69: Contador de salto */
    u8 mode;                        /* 0x6A: Modo de trayectoria */
    u8 phase;                       /* 0x6B: Fase senoidal */
    u8 pad_6C[4];                   /* 0x6C */
    u16 scale;                      /* 0x70 */
    u8 pad_72[2];                   /* 0x72 */
};

/* Emisor de Luz de Portales (0x60 bytes) */
struct PortalEmitter {
    struct sprite_obj base;         /* 0x00 - 0x5F: Sprite base */
};

/* Disparador de Transición de Nivel / Vórtice (0x0C bytes) */
struct LevelPortalTrigger {
    struct sprite_obj *targetSprite;/* 0x00: Sprite del vórtice */
    s32 timer;                      /* 0x04: Temporizador de transición */
    s32 active;                     /* 0x08: Bandera de transición en curso */
};

/* Entrada en la lista de renderizado de nodos afines (0x24 bytes) */
struct WorldMapRenderEntry {
    struct sprite_obj *obj;         /* 0x00: Puntero al objeto sprite */
    s32 param1;                     /* 0x04 */
    s32 param2;                     /* 0x08 */
    s32 param3;                     /* 0x0C */
    s32 param4;                     /* 0x10 */
    s32 param5;                     /* 0x14 */
    s32 param6;                     /* 0x18 */
    s32 param7;                     /* 0x1C */
    u8 flag1;                       /* 0x20 */
    u8 flag2;                       /* 0x21 */
    u8 pad[2];                      /* 0x22 */
};

/* Lista de Renderizado de Nodos del Mapa del Mundo */
struct WorldMapRenderList {
    s32 count;                                  /* 0x00: Cantidad de nodos */
    u8 active;                                  /* 0x04: Bandera de lista activa */
    u8 pad[3];                                  /* 0x05 */
    struct WorldMapRenderEntry entries[32];     /* 0x08: Entradas de nodos */
};

/* Estado del Menú de Selección de Nivel */
struct LevelSelectMenuState {
    s32 entryCount;                             /* 0x00: Conteo de fases disponibles */
    u8 active;                                  /* 0x04: Menú activo */
    u8 pad[3];                                  /* 0x05 */
};

/* Prototipos de funciones del Mapa del Mundo (src/game/level/world_map.c) */
void WorldMap_UpdateNodeOffsets(struct MapNode *node);
void WorldMap_ActivateNode(struct MapNode *node, u8 animParam);
void WorldMap_NodeInteract(struct MapNode *node, s8 flag);
void WorldMap_InitNode(struct MapNode *node);
struct MapNode *WorldMap_CreateNode(u16 id, u32 x, u32 y, u32 param, u32 nodeType);
struct MapNode *WorldMap_GetPrevNode(const struct MapNode *node);
struct MapNode *WorldMap_GetNextNode(const struct MapNode *node);
void WorldMap_DestroyNode(struct MapNode *node, u32 flags);
u32 WorldMap_GetNodeRelicState(const struct MapNode *node);
void WorldMap_DecrementNodeRelicState(struct MapNode *node);
u32 WorldMap_GetNodeGemState(const struct MapNode *node);
void WorldMap_DecrementNodeGemState(struct MapNode *node);
void WorldMap_RenderNodes(struct WorldMapRenderList *list);

/* Prototipos de funciones del Menú de Selección y Portales (src/game/level/level_select.c) */
void LevelSelect_OperatorDelete(void *ptr, u32 flags);
void LevelSelect_ResetState(struct LevelSelectMenuState *state);
void LevelSelect_CheckLifeOverlap(struct MapPickup *pickup);
void LevelSelect_SendLifeToHud(struct MapPickup *pickup, s8 mode);
void LevelSelect_InitPickup(struct MapPickup *pickup);
struct MapPickup *LevelSelect_ConstructPickup(struct MapPickup *pickup);
void LevelSelect_CheckWumpaOverlap(struct MapPickup *pickup);
void LevelSelect_SendWumpaToHud(struct MapPickup *pickup, s8 mode);
struct MapParticle *LevelSelect_SpawnParticle(u16 id, u32 x, u32 y, u32 layer);
void LevelSelect_StartParticlePayout(struct MapParticle *particle);
void LevelSelect_UpdateParticleHop(struct MapParticle *particle);
void LevelSelect_InitParticle(struct MapParticle *particle);
struct MapParticle *LevelSelect_ConstructParticle(struct MapParticle *particle);
void LevelSelect_SetParticleMode(struct MapParticle *particle, s32 mode);
void LevelSelect_DrawParticle(struct MapParticle *particle);
struct PortalEmitter *LevelSelect_SpawnPortalEmitter(u16 id, u32 x, u32 y);
void LevelSelect_PortalEmitterStub(struct PortalEmitter *emitter);
void LevelSelect_UpdatePortalTransition(struct LevelPortalTrigger *trigger);

#endif /* GUARD_GAME_LEVEL_WORLD_MAP_H */
