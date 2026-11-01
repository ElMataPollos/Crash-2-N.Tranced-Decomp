/*
 * src/game/vehicles/atlasphere/atlasphere_multiplayer.c
 *
 * Lógica de Arenas, Entidades, Objetivos y Menús Multijugador de Atlasphere
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x08057c5c: AtlasphereEntity_Register
 *   - 0x08057bf0: AtlasphereEntity_Unregister
 *   - 0x08051cd4: AtlasphereMover_Init
 *   - 0x08052538: AtlasphereMover_SetSpriteActive
 *   - 0x08052768: AtlasphereMover_SyncTerrainHeight
 *   - 0x080538c0: AtlasphereArena_FreeLut
 *   - 0x080538dc: AtlasphereArena_InitReciprocalLut
 *   - 0x080560dc: AtlasphereMenu_AddOption
 *   - 0x08056224: AtlasphereMenu_InitBase
 *   - 0x0805679c: AtlasphereMenu_UpdateRepeatTimer
 *   - 0x080567e8: AtlasphereMenu_InitMultiplayerOptions
 *   - 0x08057110: AtlasphereTarget_CheckProximity
 *   - 0x080571a8: AtlasphereTarget_Destroy
 *   - 0x080571f4: AtlasphereTarget_Init
 */

#include "game/vehicles/atlasphere.h"
#include "engine/util/util.h"
#include "engine/util/fixed_math.h"

/* =========================================================================
 * Declaraciones Externas del Motor / BIOS / Sistema
 * ========================================================================= */

extern s32 __divsi3(s32 a, s32 b);
extern s32 Terrain_GetHeight(s32 x, s32 y);
extern void Terrain_GetNormal(struct Vector3 *outNormal, s32 x, s32 y);

extern void *Heap_Alloc(u32 size);
extern void *Vram_Alloc(u32 size);
extern void *Arena_MemAlloc(u32 size, u32 flags);
extern void Arena_MemFree(void *ptr);

extern void Object_BaseInit(void *obj);
extern void Object_BaseDestroy(void *obj, u32 flags);
extern void Menu_BaseInit(void *menu);
extern void Menu_ConfigureWindow(const void *cfg, u32 width, u32 height);
extern const void *Text_GetLocalizedString(u32 stringId);

extern void *AtlasphereSprite_Create(void *mem, u32 gfxA, u32 unk0, u32 gfxB, u32 vramSize, void *vramPtr);
extern void AtlasphereSprite_SetupAnim(void *sprite, u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 AtlasphereOam_AllocHandle(u32 width, u32 height, u32 tileData, u32 palIdx, u32 flags);
extern void AtlasphereOam_FreeHandle(s32 handle);
extern void AtlasphereOam_SetPriority(s32 handle, u32 priority);
extern void *AtlasphereMenuOption_Create(void *mem, const void *label, u8 *valuePtr, s32 x, s32 y);
extern void AtlaspherePath_GetPoint(struct Vector3 *outPos, void *pathTable, u32 pointIndex);

/* =========================================================================
 * Estructuras Reales de Entidades, Plataformas, Objetivos y Menús en ROM/RAM
 * ========================================================================= */

/* Entidad base registrada en la arena de Atlasphere (0x08057c5c / 0x08057bf0) */
struct AtlasphereEntity {
    u32 unk_00;                 /* 0x00 */
    const void *vtable;         /* 0x04: Puntero a tabla virtual de entidad */
    struct Vector3 position;    /* 0x08: Posición 3D (x: 0x08, y: 0x0c, z: 0x10) */
};

/* Obstáculo / Bumper / Plataforma móvil en niveles y arenas (0x08051cd4..0x08052768) */
struct AtlasphereMover {
    struct AtlasphereEntity base; /* 0x00..0x13: Encabezado y posición renderizada */
    s32 spriteHandle;             /* 0x14: Handle de OAM / sprite (-1 si inactivo) */
    struct Vector3 startPos;      /* 0x18: Punto extremo inicial A */
    struct Vector3 endPos;        /* 0x24: Punto extremo final B */
    struct Vector3 groundPos;     /* 0x30: Posición proyectada sobre el terreno */
    s32 direction;                /* 0x3c: Sentido de desplazamiento (-1 o +1) */
    u32 activeAxis;               /* 0x40: Eje principal (0 = X, 1 = Y) */
    struct Vector3 surfaceNormal; /* 0x44: Normal del terreno en el punto actual */
    u32 unk_50;                   /* 0x50 */
    u32 moveParam;                /* 0x54: Parámetro de velocidad / recorrido */
    u32 stepTimer;                /* 0x58: Contador de paso de interpolación */
};

/* Objetivo / Anillo / Meta de proximidad en Atlasphere (0x08057110..0x080571f4) */
struct AtlasphereTarget {
    struct AtlasphereEntity base; /* 0x00..0x13: Encabezado y posición (0x08, 0x0c, 0x10) */
    s32 spriteHandle;             /* 0x14: Handle de sprite (-1 si inactivo) */
    void *targetRef;              /* 0x18: Referencia de entidad asociada */
    u8 pad_1c[0x18];              /* 0x1c..0x33 */
    u8 stateFlagA;                /* 0x34 */
    u8 pad_35;                    /* 0x35 */
    u8 stateFlagB;                /* 0x36 */
    u8 pad_37;                    /* 0x37 */
    u32 pathPointIndex;           /* 0x38: Índice de nodo en la ruta del nivel */
};

/* Temporizador de repetición de entrada en menús (0x0805679c) */
struct AtlasphereRepeatTimer {
    s32 outputDir;                /* 0x00: Valor de entrada filtrado */
    s32 timer;                    /* 0x04: Contador de retardo (-1 inactivo, 30 inicial, 5 repetición) */
};

/* Menú de configuración y opciones multijugador de Atlasphere (0x080560dc..0x080567e8) */
struct AtlasphereMenu {
    u32 unk_00;                   /* 0x00 */
    const void *vtable;           /* 0x04 */
    u32 unk_08;                   /* 0x08 */
    void *options[8];             /* 0x0c..0x2b: Arreglo de punteros a widgets de opción */
    s32 optionCount;              /* 0x2c: Cantidad de opciones añadidas */
    s32 selectedIndex;            /* 0x30: Índice de opción seleccionada */
    u32 unk_34;                   /* 0x34 */
    s32 unk_38;                   /* 0x38 */
    u8 modeType;                  /* 0x3c: Modo de menú (0 = multijugador) */
    u8 subMode;                   /* 0x3d: Submodo de opciones */
    u8 optVal0;                   /* 0x3e */
    u8 optVal1;                   /* 0x3f */
    u8 optVal2;                   /* 0x40 */
};

/* =========================================================================
 * Punteros y Tablas Globales de Estado en EWRAM / ROM
 * ========================================================================= */

static s32 sEntityCount = 0;
static struct AtlasphereEntity *sEntityList[64];

static s32 sMoverRefCount = 0;
static void *sMoverVramBlock = NULL;
static void *sMoverSharedSprite = NULL;

static void *sArenaLutBuffer = NULL;
static s32 sArenaReciprocalLut[132];

/* Símbolos constantes que mapean los literales DAT_0805xxxx de la ROM */
s32 * const gAtlasphereEntityCount = &sEntityCount;
struct AtlasphereEntity ** const gAtlasphereEntityList = sEntityList;

s32 * const gAtlasphereMoverRefCount = &sMoverRefCount;
void ** const gAtlasphereMoverVram = &sMoverVramBlock;
void ** const gAtlasphereMoverSprite = &sMoverSharedSprite;

void ** const gAtlasphereArenaLutPtr = &sArenaLutBuffer;
s32 * const gAtlasphereArenaReciprocalLut = sArenaReciprocalLut;

extern const void * const gAtlasphereEntityBaseVtable;
extern const void * const gAtlasphereMoverVtable;
extern const void * const gAtlasphereTargetVtable;
extern const void * const gAtlasphereMenuBaseVtable;
extern const void * const gAtlasphereMenuMpVtable;
extern const void * const gAtlasphereMenuWindowCfg;
extern const u8 gAtlasphereLutRomStart[];
extern const u8 gAtlasphereLutRomEnd[];
extern u32 * const gAtlasphereMoverPalIdx;
extern u8 ** const gAtlasphereLevelContext;

/* Declaraciones adelantadas internas */
void AtlasphereEntity_Register(struct AtlasphereEntity *entity, u8 addToActiveList);
void AtlasphereEntity_Unregister(struct AtlasphereEntity *entity, u32 flags);
void AtlasphereMover_SyncTerrainHeight(struct AtlasphereMover *mover);
void AtlasphereMenu_AddOption(struct AtlasphereMenu *menu, void *option);
struct AtlasphereMenu *AtlasphereMenu_InitBase(struct AtlasphereMenu *menu);

/* =========================================================================
 * 1. Registro y Ciclo de Vida de Entidades en la Arena (0x08057c5c, 0x08057bf0)
 * ========================================================================= */

/* 0x08057c5c: AtlasphereEntity_Register
 * Inicializa la entidad base, limpia su posición 3D y la añade a la lista activa */
void AtlasphereEntity_Register(struct AtlasphereEntity *entity, u8 addToActiveList)
{
    s32 *countPtr;
    s32 idx;

    Object_BaseInit(entity);
    entity->vtable = gAtlasphereEntityBaseVtable;
    entity->position.z = 0;
    entity->position.y = 0;
    entity->position.x = 0;

    countPtr = gAtlasphereEntityCount;
    if (addToActiveList != 0) {
        idx = *gAtlasphereEntityCount;
        gAtlasphereEntityList[idx] = entity;
        *countPtr = idx + 1;
    }
}

/* 0x08057bf0: AtlasphereEntity_Unregister
 * Remueve la entidad de la lista activa compactando el arreglo y destruye la base */
void AtlasphereEntity_Unregister(struct AtlasphereEntity *entity, u32 flags)
{
    s32 *countPtr;
    s32 count;
    struct AtlasphereEntity **listPtr;
    s32 i;

    entity->vtable = gAtlasphereEntityBaseVtable;
    countPtr = gAtlasphereEntityCount;
    i = 0;

    if (*gAtlasphereEntityCount > 0) {
        struct AtlasphereEntity *curr = gAtlasphereEntityList[0];
        listPtr = gAtlasphereEntityList;

        while (curr != entity) {
            listPtr++;
            i++;
            if (i >= *gAtlasphereEntityCount) {
                goto cleanup;
            }
            curr = *listPtr;
        }

        if (i < *gAtlasphereEntityCount) {
            count = *gAtlasphereEntityCount - 1;
            *gAtlasphereEntityCount = count;
            if (i < count) {
                listPtr = &gAtlasphereEntityList[i];
                do {
                    listPtr[0] = listPtr[1];
                    listPtr++;
                    i++;
                } while (i < *countPtr);
            }
        }
    }

cleanup:
    Object_BaseDestroy(entity, flags);
}

/* =========================================================================
 * 2. Obstáculos Móviles / Bumpers de Arena (0x08051cd4, 0x08052538, 0x08052768)
 * ========================================================================= */

/* 0x08051cd4: AtlasphereMover_Init
 * Inicializa un obstáculo/bumper móvil entre dos puntos 3D (pointA y pointB),
 * determina el eje activo y el sentido de avance, y reserva gráficos compartidos */
struct AtlasphereMover *AtlasphereMover_Init(
    struct AtlasphereMover *mover,
    u32 moveParam,
    const struct Vector3 *pointA,
    const struct Vector3 *pointB
)
{
    s32 delta[4];
    s32 dy;
    s32 bx, by, bz;
    s32 ax, ay, az;
    s32 dir;
    s32 *coordPtr;
    s32 *refCountPtr;

    AtlasphereEntity_Register(&mover->base, 1);
    mover->base.vtable = gAtlasphereMoverVtable;

    mover->startPos.z = 0;
    mover->startPos.y = 0;
    mover->startPos.x = 0;
    mover->endPos.z = 0;
    mover->endPos.y = 0;
    mover->endPos.x = 0;
    mover->groundPos.z = 0;
    mover->groundPos.y = 0;
    mover->groundPos.x = 0;

    mover->moveParam = moveParam;

    bx = pointB->x;
    ax = pointA->x;
    delta[3] = bx - ax;

    by = pointB->y;
    ay = pointA->y;
    dy = by - ay;

    bz = pointB->z;
    az = pointA->z;
    delta[2] = bz - az;

    delta[0] = delta[3];
    delta[1] = dy;

    mover->activeAxis = (u32)(delta[3] == 0);
    dir = (delta[delta[3] == 0] >> 31) * 2 + 1;
    mover->direction = dir;

    if (dir < 1) {
        mover->startPos.x = bx;
        mover->startPos.y = by;
        mover->startPos.z = bz;
        mover->endPos.x = ax;
        mover->endPos.y = ay;
        mover->endPos.z = az;
    } else {
        mover->startPos.x = ax;
        mover->startPos.y = ay;
        mover->startPos.z = az;
        mover->endPos.x = bx;
        mover->endPos.y = by;
        mover->endPos.z = bz;
    }

    coordPtr = (s32 *)((u8 *)&mover->startPos + mover->activeAxis * 4);
    *coordPtr += 0x100;

    coordPtr = (s32 *)((u8 *)&mover->endPos + mover->activeAxis * 4);
    *coordPtr += -0x100;

    AtlasphereMover_SyncTerrainHeight(mover);

    refCountPtr = gAtlasphereMoverRefCount;
    if (*gAtlasphereMoverRefCount == 0) {
        void *vram = Vram_Alloc(0x200);
        void **vramGlobal = gAtlasphereMoverVram;
        *vramGlobal = vram;

        void **spriteGlobal = gAtlasphereMoverSprite;
        void *spriteMem = Heap_Alloc(0x44);
        u8 *sprObj = (u8 *)AtlasphereSprite_Create(spriteMem, 0, 0, 0, 0x200, *vramGlobal);
        *spriteGlobal = sprObj;

        *(u32 *)(sprObj + 0x14) = 0x40;
        AtlasphereSprite_SetupAnim(sprObj, 0, 2, 0, 0xFFFFFFFF, 0xFFFFFFFF);
    }

    *refCountPtr = *refCountPtr + 1;
    mover->unk_50 = 0;
    mover->spriteHandle = -1;

    return mover;
}

/* 0x08052538: AtlasphereMover_SetSpriteActive
 * Activa o libera el handle OAM del sprite asociado al obstáculo móvil */
void AtlasphereMover_SetSpriteActive(struct AtlasphereMover *mover, u32 active)
{
    u32 invHandle = ~(u32)mover->spriteHandle;
    u32 isCurrentlyActive = (u32)(-((s32)(-invHandle | invHandle) >> 31));

    if ((active & 0xFF) != isCurrentlyActive) {
        if ((active & 0xFF) == 0) {
            AtlasphereOam_FreeHandle(mover->spriteHandle);
            mover->spriteHandle = -1;
        } else {
            s32 handle = AtlasphereOam_AllocHandle(0x20, 0x20, 0, *gAtlasphereMoverPalIdx, 0xFFFFFFFF);
            mover->spriteHandle = handle;
            if (mover->surfaceNormal.x == 0) {
                AtlasphereOam_SetPriority(handle, 1);
            }
        }
    }
}

/* 0x08052768: AtlasphereMover_SyncTerrainHeight
 * Sincroniza la posición del obstáculo móvil con la altura y normal del terreno */
void AtlasphereMover_SyncTerrainHeight(struct AtlasphereMover *mover)
{
    struct Vector3 *srcPos;

    if (mover->direction < 1) {
        srcPos = &mover->endPos;
    } else {
        srcPos = &mover->startPos;
    }

    mover->groundPos.x = srcPos->x;
    mover->groundPos.y = srcPos->y;
    mover->groundPos.z = srcPos->z;

    mover->groundPos.z = Terrain_GetHeight(mover->groundPos.x, mover->groundPos.y);
    Terrain_GetNormal(&mover->surfaceNormal, mover->groundPos.x, mover->groundPos.y);

    mover->base.position.x = mover->groundPos.x + (mover->surfaceNormal.x >> 22) * 8;
    mover->base.position.y = mover->groundPos.y + (mover->surfaceNormal.y >> 22) * 8;
    mover->base.position.z = mover->groundPos.z + (mover->surfaceNormal.z >> 22) * 8;
    mover->stepTimer = 0;
}

/* =========================================================================
 * 3. Gestión de Tablas LUT de Arena / Renderizado (0x080538c0, 0x080538dc)
 * ========================================================================= */

/* 0x080538c0: AtlasphereArena_FreeLut
 * Libera el bloque de memoria dinámica asignado a la tabla de búsqueda de la arena */
void AtlasphereArena_FreeLut(void)
{
    void **lutPtr = gAtlasphereArenaLutPtr;
    if (*lutPtr != NULL) {
        Arena_MemFree(*lutPtr);
    }
    *lutPtr = NULL;
}

/* 0x080538dc: AtlasphereArena_InitReciprocalLut
 * Reserva y copia mediante CpuSet la tabla de datos de la arena, y precalcula
 * la tabla de inversos (0x80000 / i + 1) para i en [-64..64] desenrollada de 3 en 3 */
void AtlasphereArena_InitReciprocalLut(void)
{
    void **lutPtr = gAtlasphereArenaLutPtr;
    const u8 *src = gAtlasphereLutRomStart;
    u32 size = (u32)(gAtlasphereLutRomEnd - gAtlasphereLutRomStart);
    void *dst = Arena_MemAlloc(size, 0x80000000);
    s32 i;
    s32 *recipPtr;

    *lutPtr = dst;
    if ((s32)size < 0) {
        size += 3;
    }
    CpuSet(src, dst, ((size & 0x7FFFFF) >> 2) | 0x4000000);

    i = -0x40;
    recipPtr = gAtlasphereArenaReciprocalLut;
    do {
        if (i == 0) {
            recipPtr[0] = 0;
        } else {
            recipPtr[0] = __divsi3(0x80000, i) + 1;
        }

        if (i == -1) {
            recipPtr[1] = 0;
        } else {
            recipPtr[1] = __divsi3(0x80000, i + 1) + 1;
        }

        if (i == -2) {
            recipPtr[2] = 0;
        } else {
            recipPtr[2] = __divsi3(0x80000, i + 2) + 1;
        }

        recipPtr += 3;
        i += 3;
    } while (i < 0x41);
}

/* =========================================================================
 * 4. Menús y Configuración Multijugador de Atlasphere (0x080560dc..0x080567e8)
 * ========================================================================= */

/* 0x080560dc: AtlasphereMenu_AddOption
 * Registra un elemento de opción en el arreglo del menú e incrementa el contador */
void AtlasphereMenu_AddOption(struct AtlasphereMenu *menu, void *option)
{
    s32 idx = menu->optionCount;
    menu->options[idx] = option;
    menu->optionCount = idx + 1;
}

/* 0x08056224: AtlasphereMenu_InitBase
 * Inicializa la estructura base del menú de Atlasphere y configura su ventana */
struct AtlasphereMenu *AtlasphereMenu_InitBase(struct AtlasphereMenu *menu)
{
    Menu_BaseInit(menu);
    menu->vtable = gAtlasphereMenuBaseVtable;
    menu->unk_34 = 0;
    menu->unk_38 = -1;
    menu->optionCount = 0;
    menu->selectedIndex = -1;
    Menu_ConfigureWindow(gAtlasphereMenuWindowCfg, 0x30, 0x10);
    return menu;
}

/* 0x0805679c: AtlasphereMenu_UpdateRepeatTimer
 * Gestiona la autorrepetición direccional en menús (retardo inicial 30 frames, luego 5) */
void AtlasphereMenu_UpdateRepeatTimer(struct AtlasphereRepeatTimer *repeat, s32 inputDir)
{
    s32 nextTimer;

    if (inputDir == 0) {
        nextTimer = -1;
    } else {
        nextTimer = repeat->timer;
        if (nextTimer == -1) {
            nextTimer = 0x1E;
        } else {
            if (nextTimer != 0) {
                repeat->timer = nextTimer - 1;
                repeat->outputDir = 0;
                return;
            }
            nextTimer = 5;
        }
    }

    repeat->timer = nextTimer;
    repeat->outputDir = inputDir;
}

/* 0x080567e8: AtlasphereMenu_InitMultiplayerOptions
 * Construye el menú de opciones de partida multijugador (textos 0xBF, 0xC0, 0xC1) */
struct AtlasphereMenu *AtlasphereMenu_InitMultiplayerOptions(
    struct AtlasphereMenu *menu,
    u8 modeType,
    u8 subMode
)
{
    void *optMem;
    const void *label;
    void *option;
    u8 *optVal2Ptr;
    s32 i;

    AtlasphereMenu_InitBase(menu);
    menu->vtable = gAtlasphereMenuMpVtable;
    menu->modeType = modeType;
    menu->subMode = subMode;

    optVal2Ptr = &menu->optVal2;
    *optVal2Ptr = 0;
    menu->optVal1 = 0;
    menu->optVal0 = 0;

    if (menu->modeType == 0) {
        if (menu->subMode == 0) {
            optMem = Heap_Alloc(0x50);
            label = Text_GetLocalizedString(0xC1);
            option = AtlasphereMenuOption_Create(
                optMem, label, optVal2Ptr, 0x78, menu->optionCount * 0x10 + 0x30
            );
            AtlasphereMenu_AddOption(menu, option);
        } else {
            optMem = Heap_Alloc(0x50);
            label = Text_GetLocalizedString(0xBF);
            option = AtlasphereMenuOption_Create(
                optMem, label, &menu->optVal1, 0x78, menu->optionCount * 0x10 + 0x30
            );
            AtlasphereMenu_AddOption(menu, option);

            optMem = Heap_Alloc(0x50);
            label = Text_GetLocalizedString(0xC0);
            option = AtlasphereMenuOption_Create(
                optMem, label, optVal2Ptr, 0x78, menu->optionCount * 0x10 + 0x30
            );
            AtlasphereMenu_AddOption(menu, option);

            for (i = 0; i < menu->optionCount; i++) {
                u8 *optObj = (u8 *)menu->options[i];
                u8 *vtable = *(u8 **)(optObj + 4);
                s16 thisOffset = *(s16 *)(vtable + 0x28);
                void (*activateFn)(void *, u32) = *(void (**)(void *, u32))(vtable + 0x2C);
                activateFn(optObj + thisOffset, 1);
            }
            menu->selectedIndex = 0;
        }
    }

    return menu;
}

/* =========================================================================
 * 5. Objetivos, Anillos y Sensores de Proximidad (0x08057110..0x080571f4)
 * ========================================================================= */

/* 0x08057110: AtlasphereTarget_CheckProximity
 * Consulta mediante llamada virtual la posición 3D de otra entidad y verifica
 * si la distancia cuadrada en el plano XY es menor a 0x90 (radio 12 píxeles) */
bool32 AtlasphereTarget_CheckProximity(struct AtlasphereTarget *target, void *otherEntity)
{
    struct Vector3 otherPos;
    u8 *otherBytes;
    u8 *vtable;
    s16 thisOffset;
    void (*getPosFn)(void *, struct Vector3 *);
    s32 dx, dy;

    otherPos.z = 0;
    otherPos.y = 0;
    otherPos.x = 0;

    otherBytes = (u8 *)otherEntity;
    vtable = *(u8 **)(otherBytes + 4);
    thisOffset = *(s16 *)(vtable + 0x20);
    getPosFn = *(void (**)(void *, struct Vector3 *))(vtable + 0x24);
    getPosFn(otherBytes + thisOffset, &otherPos);

    dx = (otherPos.x - target->base.position.x) >> 8;
    dy = (otherPos.y - target->base.position.y) >> 8;

    return (u32)(dx * dx + dy * dy < 0x90);
}

/* 0x080571a8: AtlasphereTarget_Destroy
 * Destructor de entidad objetivo: libera su sprite OAM si está activo y la desregistra */
void AtlasphereTarget_Destroy(struct AtlasphereTarget *target, u32 flags)
{
    target->base.vtable = gAtlasphereTargetVtable;
    if (target->spriteHandle != -1) {
        AtlasphereOam_FreeHandle(target->spriteHandle);
    }
    AtlasphereEntity_Unregister(&target->base, flags);
}

/* 0x080571f4: AtlasphereTarget_Init
 * Inicializa un objetivo/punto de control en la arena y carga sus coordenadas desde la ruta */
struct AtlasphereTarget *AtlasphereTarget_Init(
    struct AtlasphereTarget *target,
    void *targetRef,
    u32 pathPointIndex
)
{
    void *pathTable;

    AtlasphereEntity_Register(&target->base, 0);
    target->base.vtable = gAtlasphereTargetVtable;
    target->spriteHandle = -1;
    target->targetRef = targetRef;
    target->stateFlagA = 0;
    target->stateFlagB = 0;
    target->pathPointIndex = pathPointIndex;

    pathTable = *(void **)(*gAtlasphereLevelContext + 0x240);
    AtlaspherePath_GetPoint(&target->base.position, pathTable, pathPointIndex);

    return target;
}

/* =========================================================================
 * 6. Funciones de Compatibilidad de Arena Multijugador (AtlasphereMp_*)
 * ========================================================================= */

/* Límites de la arena rectangular multijugador (en píxeles enteros convertidos a Q8) */
#define ARENA_MIN_X INT_TO_Q8(16)
#define ARENA_MAX_X INT_TO_Q8(224)
#define ARENA_MIN_Y INT_TO_Q8(16)
#define ARENA_MAX_Y INT_TO_Q8(144)

/* Inicializa la arena de juego, jugadores y elementos según el modo */
void AtlasphereMp_Init(struct atlasphere_mp_arena *arena, u8 gameMode, u8 playerCount)
{
    s32 i;
    /* Puntos de spawn iniciales para hasta 4 jugadores */
    static const s16 sSpawnCoords[4][2] = {
        { 60,  50 },
        { 180, 50 },
        { 60,  110 },
        { 180, 110 }
    };
    /* Coordenadas para los anillos en modo Ring Master */
    static const s16 sRingCoords[ATLASPHERE_MAX_RINGS][2] = {
        { 120, 30 }, { 120, 130 }, { 40, 80 }, { 200, 80 },
        { 80, 45 },  { 160, 45 },  { 80, 115 }, { 160, 115 },
        { 120, 80 }, { 70, 80 },   { 170, 80 }, { 120, 55 },
        { 120, 105 }, { 95, 65 },  { 145, 65 }, { 120, 80 }
    };

    if (arena == NULL)
        return;

    if (playerCount < 2)
        playerCount = 2;
    if (playerCount > ATLASPHERE_MAX_PLAYERS)
        playerCount = ATLASPHERE_MAX_PLAYERS;

    arena->gameMode = gameMode;
    arena->playerCount = playerCount;
    arena->timeRemaining = 60 * 60; // 60 segundos (a 60 fps)

    /* Inicialización de cada jugador */
    for (i = 0; i < ATLASPHERE_MAX_PLAYERS; i++) {
        arena->scores[i] = 0;
        arena->hillTimers[i] = 0;

        if (i < playerCount) {
            Atlasphere_Init(&arena->players[i],
                            INT_TO_Q8(sSpawnCoords[i][0]),
                            INT_TO_Q8(sSpawnCoords[i][1]),
                            (u8)i);
            /* Los jugadores adicionales en partidas individuales son simulados por IA */
            if (i > 0)
                arena->players[i].isAi = 1;
        } else {
            arena->players[i].active = 0;
        }
    }

    /* Inicialización de anillos */
    for (i = 0; i < ATLASPHERE_MAX_RINGS; i++) {
        arena->rings[i].posX = INT_TO_Q8(sRingCoords[i][0]);
        arena->rings[i].posY = INT_TO_Q8(sRingCoords[i][1]);
        arena->rings[i].radius = INT_TO_Q8(8);
        arena->rings[i].points = 10;
        arena->rings[i].active = 1;
        arena->rings[i].owner = 0xFF;
        arena->rings[i].respawnTimer = 0;
    }

    /* Inicialización de la zona de colina (King of the Hill) */
    arena->hill.posX = INT_TO_Q8(120);
    arena->hill.posY = INT_TO_Q8(80);
    arena->hill.radius = INT_TO_Q8(28);
    arena->hill.controllingPlayer = -1;
    arena->hill.contestTimer = 0;
}

/* Actualización general de la arena multijugador */
void AtlasphereMp_Update(struct atlasphere_mp_arena *arena)
{
    s32 i, j;

    if (arena == NULL)
        return;

    if (arena->timeRemaining > 0)
        arena->timeRemaining--;

    /* 1. Actualización de controladores y física de cada jugador */
    for (i = 0; i < arena->playerCount; i++) {
        struct atlasphere_player *p = &arena->players[i];

        if (!p->active)
            continue;

        /* Comportamiento simple de IA para competidores simulados */
        if (p->isAi) {
            u16 aiKeys = 0;
            s32 targetX = INT_TO_Q8(120);
            s32 targetY = INT_TO_Q8(80);

            if (arena->gameMode == ATLASPHERE_MODE_RING_MASTER) {
                /* Buscar el anillo activo más cercano */
                for (j = 0; j < ATLASPHERE_MAX_RINGS; j++) {
                    if (arena->rings[j].active) {
                        targetX = arena->rings[j].posX;
                        targetY = arena->rings[j].posY;
                        break;
                    }
                }
            } else if (arena->gameMode == ATLASPHERE_MODE_KING_OF_THE_HILL) {
                targetX = arena->hill.posX;
                targetY = arena->hill.posY;
            } else if (arena->gameMode == ATLASPHERE_MODE_BUMPERS) {
                /* Perseguir al jugador 0 */
                targetX = arena->players[0].phys.posX;
                targetY = arena->players[0].phys.posY;
            }

            if (p->phys.posX < targetX - Q8(4.0))
                aiKeys |= DPAD_RIGHT;
            else if (p->phys.posX > targetX + Q8(4.0))
                aiKeys |= DPAD_LEFT;

            if (p->phys.posY < targetY - Q8(4.0))
                aiKeys |= DPAD_DOWN;
            else if (p->phys.posY > targetY + Q8(4.0))
                aiKeys |= DPAD_UP;

            /* Uso ocasional de turbo por la IA */
            if ((p->turboMeter > INT_TO_Q8(60)) && ((arena->timeRemaining & 0x3F) == 0))
                aiKeys |= ATLASPHERE_BTN_TURBO;

            Atlasphere_HandleInput(p, aiKeys, aiKeys);
        }

        Atlasphere_Update(p);

        /* Rebote contra los límites de la arena */
        AtlaspherePhysics_ResolveCollision(&p->phys, ARENA_MIN_X, ARENA_MAX_X, ARENA_MIN_Y, ARENA_MAX_Y);
    }

    /* 2. Detección y resolución de choques entre jugadores (Bumpers) */
    for (i = 0; i < arena->playerCount; i++) {
        for (j = i + 1; j < arena->playerCount; j++) {
            if (arena->players[i].active && arena->players[j].active) {
                AtlasphereMp_CheckBumpCollision(&arena->players[i], &arena->players[j]);
            }
        }
    }

    /* 3. Lógica específica por modo de juego */
    switch (arena->gameMode) {
    case ATLASPHERE_MODE_KING_OF_THE_HILL:
    case ATLASPHERE_MODE_DOMINATION:
        AtlasphereMp_UpdateHillTimer(arena);
        break;

    case ATLASPHERE_MODE_RING_MASTER:
        /* Comprobar recolección de anillos por cada jugador */
        for (i = 0; i < arena->playerCount; i++) {
            if (!arena->players[i].active)
                continue;

            for (j = 0; j < ATLASPHERE_MAX_RINGS; j++) {
                if (arena->rings[j].active) {
                    AtlasphereMp_ScoreRing(arena, &arena->players[i], j);
                }
            }
        }

        /* Reaparición periódica de anillos reclamados */
        for (j = 0; j < ATLASPHERE_MAX_RINGS; j++) {
            if (!arena->rings[j].active) {
                if (arena->rings[j].respawnTimer > 0) {
                    arena->rings[j].respawnTimer--;
                } else {
                    arena->rings[j].active = 1;
                }
            }
        }
        break;

    case ATLASPHERE_MODE_BUMPERS:
    default:
        break;
    }
}

/* Detecta colisión esférica entre dos jugadores y resuelve el choque con intercambio de momento */
s32 AtlasphereMp_CheckBumpCollision(struct atlasphere_player *p1, struct atlasphere_player *p2)
{
    s32 dx, dy;
    s32 distSq, minDist, minDistSq;

    if (p1 == NULL || p2 == NULL)
        return 0;

    dx = p2->phys.posX - p1->phys.posX;
    dy = p2->phys.posY - p1->phys.posY;

    distSq = Q8_MUL(dx, dx) + Q8_MUL(dy, dy);
    minDist = p1->phys.radius + p2->phys.radius;
    minDistSq = Q8_MUL(minDist, minDist);

    if (distSq < minDistSq && distSq > 0) {
        struct Vector3 imp1, sep1, imp2, sep2, deltaPos, vel1, vel2;

        deltaPos.x = dx;
        deltaPos.y = dy;
        deltaPos.z = p2->phys.posZ - p1->phys.posZ;

        vel1.x = p1->phys.velX;
        vel1.y = p1->phys.velY;
        vel1.z = p1->phys.velZ;

        vel2.x = p2->phys.velX;
        vel2.y = p2->phys.velY;
        vel2.z = p2->phys.velZ;

        /* Invoca la rutina exacta de resolución elástica 3D de la ROM (0x08053df4) */
        Atlasphere_ResolveSphereCollision(
            &imp1, &sep1,
            &imp2, &sep2,
            &deltaPos,
            &vel1, &vel2,
            p1->phys.mass, p2->phys.mass,
            p1->phys.radius, p2->phys.radius
        );

        p1->phys.velX += imp1.x;
        p1->phys.velY += imp1.y;
        p1->phys.posX += sep1.x;
        p1->phys.posY += sep1.y;

        p2->phys.velX += imp2.x;
        p2->phys.velY += imp2.y;
        p2->phys.posX += sep2.x;
        p2->phys.posY += sep2.y;

        if (p1->state == ATLASPHERE_STATE_TURBO) {
            p1->score += 5;
            p2->phys.flags |= ATLASPHERE_FLAG_SKIDDING;
        }
        if (p2->state == ATLASPHERE_STATE_TURBO) {
            p2->score += 5;
            p1->phys.flags |= ATLASPHERE_FLAG_SKIDDING;
        }

        p1->phys.flags |= ATLASPHERE_FLAG_BOUNCING;
        p2->phys.flags |= ATLASPHERE_FLAG_BOUNCING;

        return 1;
    }

    return 0;
}

/* Registra la recolección de un anillo puntuable por parte de un jugador */
s32 AtlasphereMp_ScoreRing(struct atlasphere_mp_arena *arena, struct atlasphere_player *player, s32 ringIndex)
{
    struct atlasphere_ring *ring;
    s32 dx, dy, distSq, touchDist, touchDistSq;

    if (arena == NULL || player == NULL || ringIndex < 0 || ringIndex >= ATLASPHERE_MAX_RINGS)
        return 0;

    ring = &arena->rings[ringIndex];
    if (!ring->active)
        return 0;

    dx = player->phys.posX - ring->posX;
    dy = player->phys.posY - ring->posY;
    distSq = Q8_MUL(dx, dx) + Q8_MUL(dy, dy);

    touchDist = player->phys.radius + ring->radius;
    touchDistSq = Q8_MUL(touchDist, touchDist);

    if (distSq <= touchDistSq) {
        ring->active = 0;
        ring->owner = player->playerIndex;
        ring->respawnTimer = 180; // 3 segundos para reaparecer

        player->ringsCollected++;
        player->score += ring->points;
        arena->scores[player->playerIndex] += ring->points;

        return ring->points;
    }

    return 0;
}

/* Actualiza el temporizador de permanencia y control en la colina */
void AtlasphereMp_UpdateHillTimer(struct atlasphere_mp_arena *arena)
{
    s32 i;
    s32 playersInHill = 0;
    s32 lastPlayerInside = -1;
    s32 hillRadiusSq;

    if (arena == NULL)
        return;

    hillRadiusSq = Q8_MUL(arena->hill.radius, arena->hill.radius);

    for (i = 0; i < arena->playerCount; i++) {
        struct atlasphere_player *p = &arena->players[i];

        if (p->active) {
            s32 dx = p->phys.posX - arena->hill.posX;
            s32 dy = p->phys.posY - arena->hill.posY;
            s32 distSq = Q8_MUL(dx, dx) + Q8_MUL(dy, dy);

            if (distSq <= hillRadiusSq) {
                playersInHill++;
                lastPlayerInside = i;
            }
        }
    }

    /* Si un solo jugador está en la zona, suma tiempo y puntos */
    if (playersInHill == 1) {
        arena->hill.controllingPlayer = lastPlayerInside;
        arena->hillTimers[lastPlayerInside]++;

        /* Cada 30 fotogramas otorga 5 puntos al controlador */
        if ((arena->hillTimers[lastPlayerInside] % 30) == 0) {
            arena->scores[lastPlayerInside] += 5;
            arena->players[lastPlayerInside].score += 5;
        }
    } else if (playersInHill > 1) {
        /* Zona disputada: nadie suma puntos */
        arena->hill.controllingPlayer = -1;
        arena->hill.contestTimer++;
    } else {
        arena->hill.controllingPlayer = -1;
    }
}
