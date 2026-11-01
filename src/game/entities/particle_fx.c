#include "core.h"
#include "game/entities/projectile.h"

/* Subsistema de Efectos y Partículas (ParticleFx)
 * Implementación 1:1 verificada contra baserom.gba en el rango 0x08048628 - 0x08048DC4.
 * Gestiona el grupo de nodos libres, listas doblemente enlazadas de partículas activas
 * y asignación/liberación de sprites y tiles OAM en VRAM OBJ.
 */

#define OAM_BUFFER_ADDR       0x02001BE4
#define SPRITE_LINKS_ADDR     0x020021E4
#define SPRITE_MANAGER_ADDR   0x02002504
#define OBJ_VRAM_BASE         0x06010000

extern void *FUN_0802ae10(s32 size);
extern void FUN_0802ad84(void *vram);
extern s32 FUN_0804bc5c(s32 w, s32 h, u32 mode, void *vram, void *src);

/* 0x08048628: Devuelve un nodo a la pila de nodos libres del pool */
void ParticleFx_FreeNode(struct ParticlePool *pool, struct ParticleNode *node)
{
    pool->freeNodes[pool->freeCount] = node;
    pool->freeCount++;
}

/* 0x08048644: Extrae un nodo de la pila de nodos libres */
struct ParticleNode *ParticleFx_AllocNode(struct ParticlePool *pool)
{
    pool->freeCount--;
    return pool->freeNodes[pool->freeCount];
}

/* 0x0804865c: Busca un nodo en la lista especificada por su identificador */
struct ParticleNode *ParticleFx_FindNode(struct ParticlePool *pool, s32 listIdx, s32 id)
{
    struct ParticleNode *curr = pool->heads[listIdx]->next;
    struct ParticleNode *tail = pool->tails[listIdx];

    while (curr != tail) {
        if (curr->id == id)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

/* 0x0804868c: Comprueba si un nodo pertenece a una lista circular */
struct ParticleNode *ParticleFx_RemoveNodeFromList(struct ParticlePool *pool, s32 listIdx, struct ParticleNode *node)
{
    struct ParticleNode *head = pool->heads[listIdx];
    struct ParticleNode *curr = head->next;

    while (curr != head) {
        if (curr == node)
            return node;
        curr = curr->next;
    }
    return NULL;
}

/* 0x080486ac: Desvincula un nodo de su lista doblemente enlazada */
void ParticleFx_UnlinkNode(struct ParticlePool *pool, s32 listIdx, struct ParticleNode *node)
{
    if (ParticleFx_RemoveNodeFromList(pool, listIdx, node) != NULL) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
}

/* 0x080486d0: Inserta un nodo al final de la lista circular especificada */
void ParticleFx_InsertNode(struct ParticlePool *pool, s32 listIdx, struct ParticleNode *node)
{
    struct ParticleNode *head = pool->heads[listIdx];
    struct ParticleNode *last = head->prev;

    last->next = node;
    node->prev = last;
    node->next = head;
    head->prev = node;
}

/* 0x080486e4: Inicializa el pool de partículas añadiendo todos los nodos a la lista libre */
void ParticleFx_InitPool(struct ParticlePool *pool, s32 capacity)
{
    s32 i;
    pool->freeCount = 0;
    for (i = 0; i < capacity; i++) {
        ParticleFx_FreeNode(pool, &pool->nodes[i]);
    }
}

/* 0x0804873c: Desactiva una partícula activa, extrayendo su valor y liberando su nodo */
s32 ParticleFx_Deactivate(struct ParticlePool *pool, s32 listIdx, s32 id, s32 *outValue)
{
    struct ParticleNode *node = ParticleFx_FindNode(pool, listIdx, id);
    if (node != NULL) {
        if (outValue != NULL)
            *outValue = node->value;
        ParticleFx_UnlinkNode(pool, listIdx, node);
        ParticleFx_FreeNode(pool, node);
        return 1;
    }
    return 0;
}

/* 0x08048774: Crea y vincula una nueva partícula a la lista activa (llamada por Entity_SpawnSparkles y Entity_SpawnDust) */
void ParticleFx_Spawn(struct ParticlePool *pool, s32 f0, s32 f4, s32 id, s32 value)
{
    struct ParticleNode *node = ParticleFx_AllocNode(pool);
    node->field0 = f0;
    node->field4 = f4;
    node->id = id;
    node->value = value;
    ParticleFx_InsertNode(pool, 0, node);
}

/* 0x08048834: Libera un sprite de OAM, recupera flags de paleta/afín y lo inserta en la lista libre */
void ParticleFx_FreeSprite(s32 spriteIdx)
{
    u8 *links = (u8 *)SPRITE_LINKS_ADDR;
    u8 *oam = (u8 *)OAM_BUFFER_ADDR;
    u8 *mgr = (u8 *)SPRITE_MANAGER_ADDR;
    u8 *link = &links[spriteIdx * 4];

    if ((link[1] >> 7) != 0) {
        u8 attr1_high = oam[spriteIdx * 8 + 3];
        u8 flags = ((attr1_high & 0x0F) >> 1) |
                   (((attr1_high & 0x1F) >> 4) << 3) |
                   (((attr1_high & 0x3F) >> 5) << 4);
        s32 count = *(s32 *)(mgr + 0x20) - 1;
        *(s32 *)(mgr + 0x20) = count;
        mgr[count] = flags;
    }

    oam[spriteIdx * 8 + 1] = (oam[spriteIdx * 8 + 1] & 0xFC) | 2;

    {
        u8 prev = link[2];
        u8 next = link[3];
        links[next * 4 + 2] = prev;
        links[prev * 4 + 3] = next;
    }

    {
        u8 *head = &mgr[0x2C];
        link[2] = *head;
        *head = (u8)spriteIdx;
    }
}

/* 0x08048cb0: Configura los bits de espejo (flip horizontal/vertical) de un sprite en OAM */
void ParticleFx_SetSpriteFlip(s32 spriteIdx, u32 flipFlags)
{
    u8 *oam = (u8 *)(OAM_BUFFER_ADDR + spriteIdx * 8);
    u8 val = oam[3] & 0xCF;
    val |= (flipFlags & 1) << 4;
    val |= ((flipFlags >> 1) & 1) << 5;
    oam[3] = val;
}

/* 0x08048ce4: Configura la paleta asignada a un sprite en OAM */
void ParticleFx_SetSpritePalette(s32 spriteIdx, u32 palette)
{
    u8 *oam = (u8 *)(OAM_BUFFER_ADDR + spriteIdx * 8);
    oam[5] = (oam[5] & 0x0F) | ((palette >> 8) & 0xF0);
}

/* 0x08048d04: Obtiene el puntero a la memoria VRAM OBJ del tile asignado al sprite */
void *ParticleFx_GetSpriteTileVram(s32 spriteIdx)
{
    u16 *oam = (u16 *)(OAM_BUFFER_ADDR + spriteIdx * 8);
    u32 tileOffset = (oam[2] & 0x3FF) * 32;
    return (void *)(OBJ_VRAM_BASE + tileOffset);
}

/* 0x08048d78: Asigna tiles en VRAM OBJ y los marca en la tabla de enlaces de sprites */
void ParticleFx_AllocSpriteTiles(s32 width, s32 height, u32 colorMode, void *srcTiles)
{
    s32 total = width * height;
    void *vram;
    s32 slot;
    u8 *link;

    if ((colorMode & 1) == 0)
        total /= 2;

    vram = FUN_0802ae10(total);
    slot = FUN_0804bc5c(width, height, colorMode, vram, srcTiles);
    link = (u8 *)(slot * 4 + SPRITE_LINKS_ADDR);
    link[1] |= 0x80;
}

/* 0x08048dc4: Destruye un sprite liberando su tile de VRAM OBJ y su entrada en OAM */
void ParticleFx_DestroySprite(s32 spriteIdx)
{
    u16 *oam = (u16 *)(OAM_BUFFER_ADDR + spriteIdx * 8);
    u32 tileOffset = (oam[2] & 0x3FF) * 32;
    FUN_0802ad84((void *)(OBJ_VRAM_BASE + tileOffset));
    ParticleFx_FreeSprite(spriteIdx);
}
