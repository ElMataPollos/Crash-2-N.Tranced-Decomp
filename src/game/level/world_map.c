/*
 * src/game/level/world_map.c
 *
 * Módulo de Lógica del Mapa del Mundo, Nodos de Nivel, Selector y Portales
 * Vicarious Visions GBA Engine - Crash Bandicoot 2: N-Tranced
 * Rango ROM: 0x08010000 - 0x08012C00 (Funciones 0x08010bec a 0x08012a30)
 *
 * Responsabilidades:
 * - Movimiento, interpolación y actualización de nodos de nivel a lo largo de la ruta del mapa.
 * - Activación e interacción del jugador con pedestales y portales interdimensionales.
 * - Comprobación de desbloqueo según progreso de reliquias, cristales y gemas.
 * - Renderizado ordenado con transformación afín Mode 7 (BgAffine_DispatchMode7).
 */

#include "game/level/world_map.h"
#include "game/level/bg_affine.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/gfx/fade.h"
#include "engine/util/util.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* Punteros globales del motor en memoria IWRAM */
#define PTR_PLAYER_E88           (*(void **)0x02000e88)
#define PTR_ANIM_QUEUE_EB4       (*(void **)0x02000eb4)
#define PTR_GAME_PROGRESS_E64    (*(void **)0x02000e64)
#define PTR_GAME_CONTEXT_E70     (*(void **)0x02000e70)
#define PTR_AUDIO_CONTEXT_E6c    (*(void **)0x02000e6c)
#define PTR_SPRITE_BANKS_E80     (*(void **)0x02000e80)
#define VAL_GROUND_THRESH_1CC    (*(u32 *)0x020001cc)

/* Tablas constantes en ROM */
static const u8 *const sMapNodeActiveTable = (const u8 *)0x081cfaf8;
static const u8 *const sMapNodeStepTable   = (const u8 *)0x081cfac4;
static const void *const sMapNodeVtable    = (const void *)0x087f8aa4;

/* Funciones externas del motor */
extern void AnimQueue_QueueActive(void *queue, struct sprite_obj *obj);
extern void AnimQueue_RefreshBounds(void *queue, struct sprite_obj *obj);
extern void MinigameArena_UpdateStep(void *context);
extern void DynEntity_SetBitFlag(void *progress, u16 bit);
extern u8   DynEntity_TestBitFlag(void *progress, u16 bit);
extern void BrightnessFade_IsActive(void *audioContext, u32 sfxId, u32 volume);
extern void Sprite_ResetStepTimer(struct sprite_obj *obj);
extern void Sprite_ResetFrame(struct sprite_obj *obj);
extern void Sprite_SetAnimDone(struct sprite_obj *obj, u32 done);
extern void *SpriteObj_GetFrame(void *bankSet, u32 bankId);
extern void SpriteObj_Construct_60(struct sprite_obj *obj);
extern void SpriteObj_Destroy_60(struct sprite_obj *obj, u32 flags);
extern void *OperatorNew(u32 size);
extern void OperatorDeleteArray(void *ptr);
extern s32  MagmaSphere_GetSpinTimer(void *ctx);
extern s32  MagmaSphere_GetMaxSpeed(void *ctx);
extern void _call_via_r4(void *fn, u32 a0, u32 a1, u32 a2, void *a3);

/*
 * 0x08010bec: WorldMap_UpdateNodeOffsets
 * Actualiza el desplazamiento y los objetivos posicionales de la cadena
 * enlazada de nodos del mapa del mundo (propagación secuencial a lo largo de la ruta).
 */
void WorldMap_UpdateNodeOffsets(struct MapNode *node)
{
    s8 deltaPriority = -2;
    s32 stepSize;
    struct MapNode *next;
    s32 targetPos;
    s32 diff;
    s32 accum;
    struct MapNode *curr;

    stepSize = ((node->base.bank->anims[node->base.animId].frameCount + 1) * 0x100);
    next = WorldMap_GetNextNode(node);

    if (node->counter != 0) {
        deltaPriority = -4;
    }

    if (next != NULL && node != NULL) {
        if (node->counter == 0) {
            targetPos = node->base.y;
        } else {
            targetPos = node->posTarget;
        }

        next->posTarget = targetPos;
        diff = next->posTarget - next->base.y;
        if (diff < 0) {
            diff = 0;
        }

        accum = 0;
        curr = next;
        while (curr != NULL) {
            if (curr->counter == 0) {
                curr->counter = diff;
                curr->posTarget = curr->base.y + stepSize;
            } else {
                curr->counter = diff + accum;
                curr->posTarget = curr->posTarget + accum;
            }

            if (curr->priority > 0) {
                curr->priority = 0;
            }
            curr->priority += deltaPriority;
            curr->base.flags |= 0x10;

            AnimQueue_QueueActive(PTR_ANIM_QUEUE_EB4, &curr->base);

            if ((sMapNodeActiveTable[curr->nodeType] != 0) &&
                (node->state == 0) &&
                (curr->counter > 0x1600)) {
                struct MapNode *currNext = WorldMap_GetNextNode(curr);
                struct MapNode *currPrev = WorldMap_GetPrevNode(curr);

                if ((currNext != NULL || currPrev == NULL) ||
                    (curr->nodeType == MAP_NODE_TYPE_SECRET && ((curr->stateFlag & 0x7F) == 0))) {
                    curr->subState = 0;
                    curr->state = 1;
                }
            }

            curr = WorldMap_GetNextNode(curr);
            if (accum == 0) {
                accum = stepSize;
            }
        }
    }
}

/*
 * 0x08010d20: WorldMap_ActivateNode
 * Activa un nodo del mapa cuando el jugador lo desbloquea o se posiciona sobre él.
 */
void WorldMap_ActivateNode(struct MapNode *node, u8 animParam)
{
    u8 state = node->stateFlag & 0x7F;

    if (state != 1) {
        node->stateFlag = state;
        if (PTR_PLAYER_E88 != NULL) {
            *((u8 *)((uintptr_t)PTR_PLAYER_E88 + 0xA0)) = 0;
        }
        node->base.flags |= 0x10;
        AnimQueue_QueueActive(PTR_ANIM_QUEUE_EB4, &node->base);

        if (sMapNodeStepTable[node->nodeType] != 0) {
            MinigameArena_UpdateStep(PTR_GAME_CONTEXT_E70);
        }

        DynEntity_SetBitFlag(PTR_GAME_PROGRESS_E64, node->base.id);
        WorldMap_NodeInteract(node, (s8)animParam);
        WorldMap_UpdateNodeOffsets(node);
    }
}

/*
 * 0x08010da0: WorldMap_NodeInteract
 * Gestiona la interacción física entre Crash y el portal/pedestal del nodo.
 */
void WorldMap_NodeInteract(struct MapNode *node, s8 flag)
{
    u32 dx, dy;
    s32 distX, distY;
    void *player;

    node->subState = 0;
    node->stateFlag = (node->stateFlag & 0x80) | 1;

    if (node->nodeType == MAP_NODE_TYPE_SECRET) {
        node->base.animId = 1;
        Sprite_ResetStepTimer(&node->base);
        Sprite_ResetFrame(&node->base);
        Sprite_SetAnimDone(&node->base, 0);
    } else {
        node->base.animId = 0x21;
        Sprite_ResetStepTimer(&node->base);
        Sprite_ResetFrame(&node->base);
        Sprite_SetAnimDone(&node->base, 0);
    }

    BrightnessFade_IsActive(PTR_AUDIO_CONTEXT_E6c, 6, 0x100);

    player = PTR_PLAYER_E88;
    if (player != NULL) {
        u8 playerFlags = *((u8 *)((uintptr_t)player + 0x18));
        u32 groundDist = *((u32 *)((uintptr_t)player + 0xAC));

        if (((playerFlags >> 6) & 1) && (groundDist <= VAL_GROUND_THRESH_1CC)) {
            s32 px = *((s32 *)((uintptr_t)player + 0x00)) >> 8;
            s32 py = *((s32 *)((uintptr_t)player + 0x04)) >> 8;
            s32 nx = node->base.x >> 8;
            s32 ny = node->base.y >> 8;

            distX = px - nx;
            if (distX < 0) distX = -distX;
            dx = (u32)distX;

            distY = py - ny;
            if (distY < 0) distY = -distY;
            dy = (u32)distY;

            if ((dx < 0x1E && dy < 0x1E) || (flag != 0)) {
                uintptr_t vtblPtr = *((uintptr_t *)((uintptr_t)player + 0x24));
                s16 methodOffset = *((s16 *)(vtblPtr + 0x88));
                void *fn = (void *)((uintptr_t)player + methodOffset);
                _call_via_r4(fn, 0, 4, 0, node);
            }
        }
    }

    if (node->nodeType != MAP_NODE_TYPE_SECRET) {
        node->nodeType = 0x13;
    }
}

/*
 * 0x08011c1c: WorldMap_InitNode
 * Inicializa todos los campos de estado y enlaces de un nodo recién instanciado.
 */
void WorldMap_InitNode(struct MapNode *node)
{
    node->base.flags |= 0x44;
    node->stateFlag &= 0x7F;

    if (PTR_PLAYER_E88 != NULL) {
        *((u8 *)((uintptr_t)PTR_PLAYER_E88 + 0xA0)) = 0;
    }

    node->stateFlag &= 0x80;
    node->counter = 0;
    node->priority = 0;
    node->state = 0;
    node->subState = 0;
    node->unk_70 = 0;
    node->unk_71 = 0;
    node->unk_78 = 0;
    node->destLevelId = -1;
    node->isBonusNode = 0;
    node->nextNode = NULL;
    node->prevNode = NULL;
}

/*
 * 0x08011c80: WorldMap_CreateNode
 * Factoría que construye un MapNode según su tipo, consultando el progreso de gemas/reliquias.
 */
struct MapNode *WorldMap_CreateNode(u16 id, u32 x, u32 y, u32 param, u32 nodeType)
{
    struct MapNode *node;
    u32 uId = (u32)id;
    u32 type = nodeType & 0xFF;
    u32 progOffset = (param & 0xFFFF) * 2;
    void *progress = PTR_GAME_PROGRESS_E64;
    void *gameCtx = PTR_GAME_CONTEXT_E70;

    node = (struct MapNode *)OperatorNew(sizeof(struct MapNode));
    SpriteObj_Construct_60(&node->base);
    node->base.vtable = sMapNodeVtable;
    node->hasSubData = 0;
    WorldMap_InitNode(node);
    node->base.id = id;

    if ((type == 9) && (uId != 0xFFFF) && (DynEntity_TestBitFlag(progress, uId) != 0)) {
        type = 0;
    }

    if (*((s8 *)((uintptr_t)gameCtx + 0x88)) == 0) {
        s32 currentCount = MagmaSphere_GetSpinTimer(gameCtx);
        s32 requiredCount = MagmaSphere_GetMaxSpeed(gameCtx);

        if (currentCount >= requiredCount) {
            u8 *levelRec = NULL;
            if (type == 0x0B) {
                uintptr_t tableBase = *((uintptr_t *)((uintptr_t)progress + 0x0C));
                uintptr_t indexBase = *((uintptr_t *)((uintptr_t)progress + 0x08));
                u16 offsetVal = *((u16 *)(indexBase + progOffset));
                levelRec = (u8 *)(tableBase + offsetVal);
                if ((*levelRec & 0x80) != 0) {
                    type = 2;
                } else if ((levelRec[1] & 1) != 0) {
                    type = 1;
                } else if ((levelRec[1] & 2) != 0) {
                    type = 9;
                }
            } else if (type == 0x0F) {
                uintptr_t tableBase = *((uintptr_t *)((uintptr_t)progress + 0x0C));
                uintptr_t indexBase = *((uintptr_t *)((uintptr_t)progress + 0x08));
                u16 offsetVal = *((u16 *)(indexBase + progOffset));
                levelRec = (u8 *)(tableBase + offsetVal);
                if ((*levelRec & 0x80) != 0) {
                    type = 2;
                } else if ((levelRec[1] & 1) != 0) {
                    type = 1;
                } else if ((levelRec[1] & 2) != 0) {
                    type = 9;
                }
            }
        }
    }

    node->base.bank = SpriteObj_GetFrame(PTR_SPRITE_BANKS_E80, 0x17);

    /* Configuración de animación y atributos según el tipo de nodo */
    if (type == 1) {
        node->base.animId = 0x1F;
    } else if (type == 2) {
        node->base.animId = 0x1A;
    } else if (type == 3) {
        node->base.animId = 3;
    } else if (type == 4) {
        node->base.animId = 0x18;
    } else if (type == 5) {
        node->base.animId = 0x15;
    } else if (type == 6) {
        node->base.animId = 4;
    } else if (type == 7) {
        node->base.animId = 0x20;
    } else if (type == 8) {
        node->base.animId = 2;
    } else if (type == 9) {
        node->base.animId = 0x1C;
    } else if (type == 10) {
        node->base.animId = 5;
    } else if (type == 11) {
        node->base.animId = 0;
    } else if (type == 12) {
        node->base.animId = 0x19;
    } else if (type == 13) {
        node->base.animId = 6;
    } else if (type == 14) {
        node->base.animId = 0x11;
    } else if (type == 15) {
        node->base.animId = 7;
    } else if (type == 16) {
        node->base.animId = 0x0E;
    } else if (type == 17) {
        node->base.animId = 0x0F;
    } else if (type == 18) {
        node->base.animId = 0x10;
    } else if (type == 22) {
        node->base.animId = 0x26;
    } else if (type == 23) {
        node->base.animId = 0x27;
    } else if (type == 24) {
        node->base.animId = 0x28;
    } else if (type == 25) {
        node->base.animId = 0x2A;
    }

    Sprite_ResetStepTimer(&node->base);
    Sprite_ResetFrame(&node->base);
    Sprite_SetAnimDone(&node->base, 0);

    /* Enmascaramiento de banderas del sprite (eliminando bits 0x10 y 0x20) */
    node->base.flags &= ~0x30;
    node->base.x = (s32)((x & 0xFFFF) << 8);
    node->base.y = (s32)((y & 0xFFFF) << 8);

    if ((DynEntity_TestBitFlag(progress, uId) != 0) && (type == 0x0B || type == 0x0F)) {
        type = 1;
    }

    if ((type == 1) && (uId != 0xFFFF) && (DynEntity_TestBitFlag(progress, uId) != 0)) {
        node->base.animId = 0x1B;
        Sprite_ResetStepTimer(&node->base);
        Sprite_ResetFrame(&node->base);
        Sprite_SetAnimDone(&node->base, 0);
        node->base.frame = node->base.bank->anims[0x1B].frameCount - 1;
        node->stateFlag = (node->stateFlag & 0x80) | 1;
    }

    node->nodeType = (u8)type;
    AnimQueue_RefreshBounds(PTR_ANIM_QUEUE_EB4, &node->base);

    return node;
}

/*
 * 0x080125a4: WorldMap_GetPrevNode
 * Obtiene el nodo previo en la ruta enlazada del mapa.
 */
struct MapNode *WorldMap_GetPrevNode(const struct MapNode *node)
{
    return node->prevNode;
}

/*
 * 0x080125ac: WorldMap_GetNextNode
 * Obtiene el siguiente nodo en la ruta enlazada del mapa.
 */
struct MapNode *WorldMap_GetNextNode(const struct MapNode *node)
{
    return node->nextNode;
}

/*
 * 0x080125c0: WorldMap_DestroyNode
 * Destructor de MapNode que libera recursos dinámicos si el nodo era de tipo 3.
 */
void WorldMap_DestroyNode(struct MapNode *node, u32 flags)
{
    node->base.vtable = sMapNodeVtable;

    if (node->nodeType == MAP_NODE_TYPE_BOSS) {
        if (node->state != 0) {
            OperatorDeleteArray((void *)(uintptr_t)node->state);
        }
        node->hasSubData = 0;
    }

    SpriteObj_Destroy_60(&node->base, flags);
}

/*
 * 0x080128c0: WorldMap_GetNodeRelicState
 * Obtiene los bits 7-6 que codifican el estado de reliquia del nodo.
 */
u32 WorldMap_GetNodeRelicState(const struct MapNode *node)
{
    return ((u32)node->state & 0xC0) >> 6;
}

/*
 * 0x080128cc: WorldMap_DecrementNodeRelicState
 * Decrementa el estado de reliquia en el nodo del mapa.
 */
void WorldMap_DecrementNodeRelicState(struct MapNode *node)
{
    u32 relicState = WorldMap_GetNodeRelicState(node);
    if (relicState != 0) {
        node->state = (node->state & 0x3F) | ((relicState - 1) << 6);
    }
}

/*
 * 0x08012910: WorldMap_GetNodeGemState
 * Obtiene los bits 5-3 que codifican el estado de gema del nodo.
 */
u32 WorldMap_GetNodeGemState(const struct MapNode *node)
{
    return ((u32)node->state & 0x38) >> 3;
}

/*
 * 0x0801291c: WorldMap_DecrementNodeGemState
 * Decrementa el estado de gema en el nodo del mapa.
 */
void WorldMap_DecrementNodeGemState(struct MapNode *node)
{
    u32 gemState = WorldMap_GetNodeGemState(node);
    if (gemState != 0) {
        node->state = (node->state & ~0x38) | ((gemState - 1) << 3);
    }
}

/*
 * 0x08012a30: WorldMap_RenderNodes
 * Recorre y proyecta los nodos del mapa con transformaciones afines Mode 7,
 * seleccionando el nodo más próximo a la posición del jugador.
 */
void WorldMap_RenderNodes(struct WorldMapRenderList *list)
{
    if (list->count > 0) {
        void *player = PTR_PLAYER_E88;
        s32 playerX = *((s32 *)((uintptr_t)player + 0x00));
        s32 playerY = *((s32 *)((uintptr_t)player + 0x04));
        s32 bestIndex = 0;
        s32 bestDistX;
        s32 bestDistY;
        u8 flagFound = 0;
        s32 i;

        bestDistX = list->entries[0].obj->x - playerX;
        if (bestDistX < 0) bestDistX = -bestDistX;

        bestDistY = list->entries[0].obj->y - playerY;
        if (bestDistY < 0) bestDistY = -bestDistY;

        for (i = 1; i < list->count; i++) {
            struct WorldMapRenderEntry *entry = &list->entries[i];
            s32 dx = entry->obj->x - playerX;
            if (dx < 0) dx = -dx;

            s32 dy = entry->obj->y - playerY;
            if (dy < 0) dy = -dy;

            s32 diffY = dy - bestDistY;
            if (diffY < 0) diffY = -diffY;

            if ((diffY < 9) && (entry->param4 != 4)) {
                if ((dy < bestDistY) || ((dy == bestDistY) && (dx < bestDistX))) {
                    bestIndex = i;
                    bestDistY = dy;
                    bestDistX = dx;
                }
            } else {
                BgAffine_DispatchMode7(entry->obj, entry->param4, entry->param1, entry->param2,
                                       entry->param3, entry->param5, entry->param6, entry->param7,
                                       entry->flag1, entry->flag2, 0);
                flagFound = 1;
            }
        }

        /* Renderizado final del nodo óptimo/destacado */
        {
            struct WorldMapRenderEntry *best = &list->entries[bestIndex];
            BgAffine_DispatchMode7(best->obj, best->param1, best->param2, best->param3,
                                   best->param4, best->param5, best->param6, best->param7,
                                   best->flag1, best->flag2, flagFound);
        }

        list->count = 0;
        list->active = 0;
    }
}
