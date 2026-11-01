/*
 * src/game/ui/records_table.c
 *
 * Tabla de Récords y Mejores Tiempos de Time Trial (High Scores & Relics)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Reconstrucción estricta 1-a-1 de baserom.gba (0x0803e068 - 0x0803fd6c).
 */

#include "game/ui/records_table.h"
#include "gba/io_reg.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/gfx/anim_queue.h"
#include "engine/sys/system.h"
#include "engine/sys/memory.h"
#include "engine/text/font.h"
#include "engine/text/text.h"
#include "game/level/bg_matrix.h"
#include "game/vehicles/wakeboard.h"
#include "game/vehicles/magma_sphere.h"
#include "globals.h"

extern void *OperatorNew(u32 size);
extern void OperatorDelete(void *ptr);

extern void BrightnessFade_IsActive(u32 fadeId, s32 step, s32 target);
extern s32 DynEntity_Create(void *pool, u32 kind, s32 subtype, s32 x, s32 y, s32 frame, s32 active);
extern void *SpriteEntity_Construct_80(void);
extern s32 SpriteObj_Construct_60(void);
extern void *SpriteObj_GetFrame(void *bank, u32 animIdx);
extern void Sprite_ResetStepTimer(void *sprite);
extern void Sprite_ResetFrame(void *sprite);
extern void Sprite_SetAnimDone(void *sprite, u32 done);
extern void AnimQueue_PushEntity(void *queue, void *entity);
extern void *RocketTug_Create(s32 unk, s32 x, s32 y, s32 z);
extern s32 SubmarinePlayer_Destroy(void);
extern void SubmarinePlayer_SetTargetAngle(s32 obj, s32 angle);
extern void Psg_SetVoicePitch(void *voice, s32 pitch, s32 sweep);

extern void *gRecordsTablePool;
extern void *gRecordsTableAnimQueue;
extern void *gRecordsTableSpriteBank;
extern void *gRecordsTableVoiceContext;
extern void *gRecordsTableStateRef;

/*
 * 0x0803e068: RecordsTable_DispatchLevelMode
 * Despachador de modos de nivel (plataformas, atlasphere, wakeboard, alfombra mágica, etc.)
 * para el cálculo de tiempos objetivo y reliquias de Time Trial.
 */
u32 RecordsTable_DispatchLevelMode(void *self, s32 mode)
{
    u32 uMode = (u32)(mode - 2);

    if (uMode > 10) {
        BgMatrix_SetState(self, mode);
        return 0;
    }

    switch (uMode) {
    case 0: // Modo 2: Plataformas clásico (Crash / Coco)
        BgMatrix_SetState(self, 2);
        break;
    case 1: // Modo 3: Atlasphere / Esfera de magma
        BgMatrix_SetState(self, 3);
        break;
    case 2: // Modo 4: Wakeboard sobre agua
        BgMatrix_SetState(self, 4);
        break;
    case 3: // Modo 5: Alfombra voladora
        BgMatrix_SetState(self, 5);
        break;
    case 4: // Modo 6: Submarino de aguas profundas
        BgMatrix_SetState(self, 6);
        break;
    case 5: // Modo 7: Jefe Evil Crunch
        BgMatrix_SetState(self, 7);
        break;
    case 6: // Modo 8: Jefe Evil Coco
        BgMatrix_SetState(self, 8);
        break;
    case 7: // Modo 9: Jefe Fake Crash
        BgMatrix_SetState(self, 9);
        break;
    case 8: // Modo 10: Jefe N. Trance
        BgMatrix_SetState(self, 10);
        break;
    case 9: // Modo 11: Jefe N. Tropy
        BgMatrix_SetState(self, 11);
        break;
    case 10: // Modo 12: Time Trial especial
        BgMatrix_SetState(self, 12);
        break;
    default:
        break;
    }

    return 1;
}

/*
 * 0x0803e344: RecordsTable_SpawnRelicReward
 * Crea y posiciona visualmente la reliquia obtenida (Zafiro, Oro o Platino)
 * con efecto de desvanecimiento de brillo.
 */
void RecordsTable_SpawnRelicReward(struct records_table *self)
{
    s32 entityId;
    s32 *posPtr;
    u8 *entity;

    BrightnessFade_IsActive(0, 0x18, 0x100);

    posPtr = *(s32 **)self;
    if (posPtr == NULL) {
        return;
    }

    entityId = DynEntity_Create(
        gRecordsTablePool,
        0x2a,
        9,
        posPtr[0] >> 8,
        (posPtr[1] >> 8) - 0x10,
        (*(const u8 *)(posPtr + 13) & 0x1f) >> 4,
        1
    );

    entity = (u8 *)entityId;
    if (entity != NULL) {
        *(s32 *)(entity + 0x80) = -0x100;
        *(s32 *)(entity + 0x68) = -0x100;
        *(s32 *)(entity + 0x6c) = 0x20;
        *(s32 *)(entity + 0x70) = -0x100;
        *(s32 *)(entity + 0x84) = 0;
        *(s32 *)(entity + 0x74) = 0;
        *(s32 *)(entity + 0x78) = 0;
        *(s32 *)(entity + 0x7c) = 0;
        entity[10] = 1;
        entity[0x18] |= 0x84;
    }
}

/*
 * 0x0803e520: RecordsTable_LoadBestTime
 * Carga el mejor tiempo del nivel y calcula la diferencia respecto al objetivo.
 */
void RecordsTable_LoadBestTime(struct records_table *self)
{
    s32 *base = (s32 *)self;
    s32 *src = *(s32 **)self;
    s32 deltaX;
    s32 deltaY;

    if (src != NULL) {
        base[11] = src[0];
        base[12] = src[1];
        base[8] = src[1];

        deltaX = base[9] - src[0];
        deltaY = base[10] - src[1];

        if (deltaX != 0) {
            base[7] = deltaY / (deltaX >> 8);
        }
    }
}

/*
 * 0x0803e560: RecordsTable_Init
 * Inicializa la tabla de récords, limpia banderas y tiempos previos.
 */
void RecordsTable_Init(struct records_table *self)
{
    u8 *base = (u8 *)self;
    s32 targetTime;

    *(u32 *)(base + 0x0c) = 0;
    *(u32 *)(base + 0x50) = 0;
    *(u32 *)(base + 0x54) = 0;
    *(u32 *)(base + 0x58) = 0;
    *(u32 *)(base + 0x5c) = 0;
    *(u32 *)(base + 0x6c) = 0;
    base[0x71] = 0;
    *(u32 *)(base + 0x60) = 0;
    *(u32 *)(base + 0x64) = 0;
    *(u32 *)(base + 0x68) = 0;
    base[0x70] = 1;

    RecordsTable_DispatchLevelMode(self, 0);

    targetTime = MagmaSphere_GetTargetTime(0);
    *(s32 *)(base + 0x4c) = targetTime;
}

/*
 * 0x0803e5cc: RecordsTable_ConstructEntry
 * Construye una entrada en la tabla: inicializa los 3 sprites de iniciales
 * (por defecto "VVI"), sprite de ranking, sprite de tiempo y sprite de reliquia.
 */
struct record_entry *RecordsTable_ConstructEntry(struct record_entry *self)
{
    u8 *base = (u8 *)self;
    void *frame;
    u8 *sp;

    SpriteEntity_Construct_80();

    *(void **)(base + 0x24) = NULL;

    // Sprite 1: Primera inicial ('V' = 11)
    OperatorNew(0x60);
    sp = (u8 *)SpriteObj_Construct_60();
    *(void **)(base + 0xa0) = sp;
    frame = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2b);
    *(void **)(sp + 0x2c) = frame;
    sp[0x40] = 0x0b;
    Sprite_ResetStepTimer(sp);
    Sprite_ResetFrame(sp);
    Sprite_SetAnimDone(sp, 0);
    sp[0x19] |= 4;

    // Sprite 2: Segunda inicial ('V' = 8)
    OperatorNew(0x60);
    sp = (u8 *)SpriteObj_Construct_60();
    *(void **)(base + 0xa4) = sp;
    frame = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2b);
    *(void **)(sp + 0x2c) = frame;
    sp[0x40] = 0x08;
    Sprite_ResetStepTimer(sp);
    Sprite_ResetFrame(sp);
    Sprite_SetAnimDone(sp, 0);
    sp[0x19] |= 4;

    // Sprite 3: Tercera inicial ('I' = 14)
    OperatorNew(0x60);
    sp = (u8 *)SpriteObj_Construct_60();
    *(void **)(base + 0xa8) = sp;
    frame = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2b);
    *(void **)(sp + 0x2c) = frame;
    sp[0x40] = 0x0e;
    Sprite_ResetStepTimer(sp);
    Sprite_ResetFrame(sp);
    Sprite_SetAnimDone(sp, 0);
    sp[0x19] |= 4;

    // Sprite 4: Puesto / Ranking
    OperatorNew(0x60);
    sp = (u8 *)SpriteObj_Construct_60();
    *(void **)(base + 0xac) = sp;
    frame = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2b);
    *(void **)(sp + 0x2c) = frame;
    sp[0x40] = 0x10;
    Sprite_ResetStepTimer(sp);
    Sprite_ResetFrame(sp);
    Sprite_SetAnimDone(sp, 0);
    sp[0x19] |= 4;

    // Sprite 5: Reliquia (icono de zafiro/oro/platino)
    OperatorNew(0x60);
    sp = (u8 *)SpriteObj_Construct_60();
    *(void **)(base + 0xb0) = sp;
    frame = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2b);
    *(void **)(sp + 0x2c) = frame;
    sp[0x40] = 0x01;
    Sprite_ResetStepTimer(sp);
    Sprite_ResetFrame(sp);
    Sprite_SetAnimDone(sp, 0);
    sp[0x34] = (sp[0x34] & 0xfc) | 1;
    sp[0x19] |= 4;

    // Sprite 6: Dígitos de tiempo
    OperatorNew(0x60);
    sp = (u8 *)RecordsTable_ConstructSpriteObj(NULL);
    *(void **)(base + 0xb4) = sp;
    frame = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2b);
    *(void **)(sp + 0x2c) = frame;
    sp[0x40] = 0x20;
    Sprite_ResetStepTimer(sp);
    Sprite_ResetFrame(sp);
    Sprite_SetAnimDone(sp, 0);
    sp[0x34] = (sp[0x34] & 0xfc) | 1;
    sp[0x19] |= 4;

    base[0x98] = 0;
    base[0x99] = 0;
    base[0x9a] = 0;
    base[0x9b] = 0;
    base[0x9c] = 1;
    base[0x9d] = 0;
    base[0x18] |= 0x10;

    return self;
}

/*
 * 0x0803e808: RecordsTable_QueueDisplay
 * Activa las banderas de visibilidad de los sprites de la fila y los añade a AnimQueue.
 */
void RecordsTable_QueueDisplay(struct record_entry *self)
{
    u8 *base = (u8 *)self;
    u8 *spRank = *(u8 **)(base + 0xac);
    u8 *spInit3 = *(u8 **)(base + 0xa8);
    u8 *spInit2 = *(u8 **)(base + 0xa4);
    u8 *spInit1 = *(u8 **)(base + 0xa0);
    u8 *spTime = *(u8 **)(base + 0xb4);

    if (spRank != NULL) {
        spRank[0x18] = (spRank[0x18] & ~0x44) | 0x10;
        AnimQueue_PushEntity(gRecordsTableAnimQueue, spRank);
    }
    if (spInit3 != NULL) {
        spInit3[0x18] = (spInit3[0x18] & ~0x44) | 0x10;
        AnimQueue_PushEntity(gRecordsTableAnimQueue, spInit3);
    }
    if (spInit2 != NULL) {
        spInit2[0x18] = (spInit2[0x18] & ~0x44) | 0x10;
        AnimQueue_PushEntity(gRecordsTableAnimQueue, spInit2);
    }
    if (spInit1 != NULL) {
        spInit1[0x18] = (spInit1[0x18] & ~0x44) | 0x10;
        AnimQueue_PushEntity(gRecordsTableAnimQueue, spInit1);
    }
    if (spTime != NULL) {
        spTime[0x18] = (spTime[0x18] & ~0xc0) | 0x14;
        AnimQueue_PushEntity(gRecordsTableAnimQueue, spTime);
    }
}

/*
 * 0x0803e9dc: RecordsTable_SetEntryState
 * Máquina de estados para la introducción y edición de iniciales (A-Z) del jugador.
 */
void RecordsTable_SetEntryState(struct record_entry *self, s32 state)
{
    u8 *base = (u8 *)self;
    u8 *sp1;
    u8 *sp2;
    u8 *sp3;
    u8 *spRank;

    base[0x40] = (u8)state;
    Sprite_ResetStepTimer(base);
    Sprite_ResetFrame(base);
    Sprite_SetAnimDone(base, 0);
    *(u32 *)(base + 0x48) = 0;
    *(u32 *)(base + 0x44) = 0;
    base[0x4c] = 0;

    sp1 = *(u8 **)(base + 0xa0);
    sp2 = *(u8 **)(base + 0xa4);
    sp3 = *(u8 **)(base + 0xa8);
    spRank = *(u8 **)(base + 0xac);

    if (state == 2) {
        if (sp1 != NULL) {
            sp1[0x40] = 4;
            Sprite_ResetStepTimer(sp1);
            Sprite_ResetFrame(sp1);
            Sprite_SetAnimDone(sp1, 0);
        }
        if (sp2 != NULL) {
            sp2[0x40] = 3;
            Sprite_ResetStepTimer(sp2);
            Sprite_ResetFrame(sp2);
            Sprite_SetAnimDone(sp2, 0);
        }
    } else if (state == 7) {
        if (sp1 != NULL) {
            sp1[0x40] = 0x0b;
            Sprite_ResetStepTimer(sp1);
            Sprite_ResetFrame(sp1);
            Sprite_SetAnimDone(sp1, 0);
        }
        if (sp2 != NULL) {
            sp2[0x40] = 0x08;
            Sprite_ResetStepTimer(sp2);
            Sprite_ResetFrame(sp2);
            Sprite_SetAnimDone(sp2, 0);
        }
        if (sp3 != NULL) {
            sp3[0x40] = 0x0e;
            Sprite_ResetStepTimer(sp3);
            Sprite_ResetFrame(sp3);
            Sprite_SetAnimDone(sp3, 0);
        }
        if (spRank != NULL) {
            spRank[0x40] = 0x10;
            Sprite_ResetStepTimer(spRank);
            Sprite_ResetFrame(spRank);
            Sprite_SetAnimDone(spRank, 0);
        }
    } else if (state == 0x13) {
        if (sp1 != NULL) {
            sp1[0x40] = 0x15;
            Sprite_ResetStepTimer(sp1);
            Sprite_ResetFrame(sp1);
            Sprite_SetAnimDone(sp1, 0);
        }
        if (sp2 != NULL) {
            sp2[0x40] = 0x14;
            Sprite_ResetStepTimer(sp2);
            Sprite_ResetFrame(sp2);
            Sprite_SetAnimDone(sp2, 0);
        }
        if (sp3 != NULL) {
            sp3[0x40] = 0x17;
            Sprite_ResetStepTimer(sp3);
            Sprite_ResetFrame(sp3);
            Sprite_SetAnimDone(sp3, 0);
        }
        if (spRank != NULL) {
            spRank[0x40] = 0x10;
            Sprite_ResetStepTimer(spRank);
            Sprite_ResetFrame(spRank);
            Sprite_SetAnimDone(spRank, 0);
        }
    }
}

/*
 * 0x0803edcc: RecordsTable_Update
 * Actualiza la lógica de la tabla: crea los 3 puestos del podio (1st, 2nd, 3rd)
 * a intervalos regulares (57, 107, 157 px) y coordina transiciones de audio.
 */
void RecordsTable_Update(struct records_table *self)
{
    s32 *base = (s32 *)self;
    s32 *root = (s32 *)*base;
    s32 posY;
    s32 i;
    const s32 xCoords[3] = { 0x39, 0x6b, 0x9d };

    if (root != NULL) {
        root[32] = 0;
        root[26] = 0;
        root[27] = 0x10;
        root[28] = 0x80;
    }

    posY = 0x78;

    for (i = 0; i < 3; i++) {
        s32 entityId = (s32)RocketTug_Create(0, xCoords[i], posY, 0);
        s32 subId;

        OperatorNew(0x18);
        subId = SubmarinePlayer_Destroy();
        *(s32 *)(entityId + 100) = subId;

        if (subId != 0) {
            SubmarinePlayer_SetTargetAngle(subId, 1);
        }

        *(void **)(entityId + 0x2c) = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x1f);
        *(u8 *)(entityId + 0x40) = 0x0c;
        Sprite_ResetStepTimer((void *)entityId);
        Sprite_ResetFrame((void *)entityId);
        Sprite_SetAnimDone((void *)entityId, 0);
        *(u8 *)(entityId + 0x38) = 0;
        *(s32 *)(entityId + 0xa0) = 0xff;

        AnimQueue_PushEntity(gRecordsTableAnimQueue, (void *)entityId);

        base[base[12] + 7] = entityId;
        base[12] += 1;
    }

    if (gRecordsTableVoiceContext != NULL) {
        *(s32 *)((u8 *)gRecordsTableVoiceContext + 0x14) = 1;
        Psg_SetVoicePitch(gRecordsTableVoiceContext, 0, 0);
    }
}

/*
 * 0x0803f948: RecordsTable_ConstructSpriteObj
 * Constructor auxiliar de objeto sprite para celdas numéricas de la tabla.
 */
struct sprite_obj *RecordsTable_ConstructSpriteObj(struct sprite_obj *self)
{
    u8 *base = (u8 *)self;

    SpriteObj_Construct_60();
    *(void **)(base + 0x24) = NULL;
    base[10] = 2;

    return self;
}

/*
 * 0x0803f9b0: RecordsTable_GetEntryContext
 * Devuelve el puntero al contexto de la entrada.
 */
void *RecordsTable_GetEntryContext(void **self)
{
    return *self;
}

/*
 * 0x0803f9b4: RecordsTable_IsRecordBeaten
 * Comprueba si el jugador ha superado el récord previo registrado.
 */
bool8 RecordsTable_IsRecordBeaten(void *self)
{
    u8 *ctx = (u8 *)RecordsTable_GetEntryContext((void **)self);

    if (ctx != NULL) {
        u8 *sub = *(u8 **)(ctx + 0xb4);
        if (sub != NULL && sub[0x4c] != 0) {
            if (ctx[0x9d] == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/*
 * 0x0803fbc8: RecordsTable_InitBackground
 * Inicializa el fondo decorativo y la matriz de transformación para la tabla.
 */
void RecordsTable_InitBackground(struct records_table *self)
{
    u8 *base = (u8 *)self;

    *(u32 *)(base + 0x0c) = 0;
    *(u32 *)(base + 0x4c) = 0;
    *(u32 *)(base + 0x44) = 0;
    *(u32 *)(base + 0x40) = 0;
    *(u32 *)(base + 0x58) = 0;
    *(u32 *)(base + 0x64) = 0;
    base[0x4a] = 1;
    base[0x49] = 0;
    base[0x4b] = 0;
    *(u32 *)(base + 0x30) = 0;

    BgMatrix_SetState(self, 1);

    *(u32 *)(base + 0x60) = 1;
    *(u32 *)(base + 0x3c) = 1;
}

/*
 * 0x0803fc0c: RecordsTable_CreateEntry
 * Reserva e inicializa una fila de registro en coordenadas espaciales dadas.
 */
void RecordsTable_CreateEntry(u16 id, u32 posX, u32 posY)
{
    s32 *entry;

    OperatorNew(0xb8);
    entry = (s32 *)RecordsTable_ConstructEntry(NULL);

    if (entry != NULL) {
        *(u16 *)((u8 *)entry + 8) = id;
        entry[0] = (posX & 0xffff) << 8;
        entry[1] = (posY & 0xffff) << 8;
    }
}

/*
 * 0x0803fd24: RecordsTable_PushRowToQueue
 * Configura atributos de renderizado de la fila y la envía a AnimQueue.
 */
void RecordsTable_PushRowToQueue(struct record_entry *self)
{
    u8 *base = (u8 *)self;
    u8 *relic = *(u8 **)(base + 0xb0);

    if (relic != NULL) {
        relic[0x18] = (relic[0x18] & ~0x44) | 0x10;
        AnimQueue_PushEntity(gRecordsTableAnimQueue, relic);
    }
}

/*
 * 0x0803fd6c: RecordsTable_InitVehicleRecords
 * Inicializa los registros y animaciones de niveles en vehículos (Wakeboard, etc.).
 */
void RecordsTable_InitVehicleRecords(struct records_table *self)
{
    u8 *base = (u8 *)self;
    void *wakeObj;
    u8 *entity;

    *(u32 *)(base + 0x0c) = 0;
    *(u32 *)(base + 0x1c) = 0;
    *(u32 *)(base + 0x08) = 0;
    *(u32 *)(base + 0x20) = 0;

    wakeObj = Wakeboard_Init(NULL, 0, 0, 0);
    *(void **)(base + 0x34) = wakeObj;

    entity = (u8 *)wakeObj;
    if (entity != NULL) {
        *(void **)(entity + 0x2c) = SpriteObj_GetFrame(gRecordsTableSpriteBank, 0x2c);
        entity[0x40] = 0x12;
        Sprite_ResetStepTimer(entity);
        Sprite_ResetFrame(entity);
        Sprite_SetAnimDone(entity, 0);
        entity[10] = 1;
        entity[0x18] |= 0x14;
        entity[0x19] |= 4;

        AnimQueue_PushEntity(gRecordsTableAnimQueue, entity);
    }
}
