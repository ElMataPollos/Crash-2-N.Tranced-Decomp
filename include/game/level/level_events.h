#ifndef GAME_LEVEL_LEVEL_EVENTS_H
#define GAME_LEVEL_LEVEL_EVENTS_H

#include "core.h"
#include "engine/util/fixed_math.h"

/*
 * level_events.h - Eventos ambientales, desencadenadores 3D y evaluadores
 * de terreno de Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Rango ROM: 0x0804b800 - 0x0804e000
 */

/* Descriptores de recursos de eventos de nivel */
struct LevelEventResources {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    void *buffer1;      /* +0x1c: Búfer de memoria dinámico 1 */
    void *buffer2;      /* +0x20: Búfer de memoria dinámico 2 */
    void *buffer3;      /* +0x24: Búfer de memoria dinámico 3 (paleta/slice) */
};

/* Descriptores de desencadenadores interactivos */
struct RadialTrigger {
    u32 triggerId;      /* +0x10 */
    s32 radius;         /* +0x14 */
    s32 centerY;        /* +0x18 */
    s32 centerX;        /* +0x1c */
};

struct PolynomialTrigger {
    u32 triggerId;      /* +0x10 */
    s32 a;              /* +0x14: Coeficiente cúbico */
    s32 b;              /* +0x18: Coeficiente cuadrático */
    s32 c;              /* +0x1c: Coeficiente lineal */
    s32 d;              /* +0x20: Término independiente */
};

struct AABBTrigger {
    u32 triggerId;      /* +0x10 */
    s32 minX;           /* +0x14 */
    s32 maxX;           /* +0x18 */
    s32 minY;           /* +0x1c */
    s32 maxY;           /* +0x20 */
};

struct LinearProfileTrigger {
    s32 h0;             /* +0x10: Altura final en 0x3000 */
    s32 x1;             /* +0x14: Límite del segundo tramo */
    s32 h1;             /* +0x18: Altura intermedia */
    s32 x0;             /* +0x1c: Límite del primer tramo */
    s32 h2;             /* +0x20: Altura inicial */
};

struct DomeTrigger {
    u32 triggerId;      /* +0x10 */
    s32 maxHeight;      /* +0x14 */
    s32 radius;         /* +0x18 */
};

struct CubicSplineTrigger {
    u32 triggerId;      /* +0x10 */
    s32 p0;             /* +0x14 */
    s32 p1;             /* +0x18 */
    s32 p2;             /* +0x1c */
};

struct TunnelTrigger {
    u32 triggerId;      /* +0x10 */
    s32 length;         /* +0x14: Longitud total del túnel */
    s32 startOffset;    /* +0x18: Desplazamiento inicial */
};

struct BossGroundTrigger {
    u32 type;           /* +0x10: 0 = radial/cilíndrico, 1 = bilineal */
    u32 targetId;       /* +0x14 */
    s32 baseX;          /* +0x18 */
    s32 baseY;          /* +0x1c */
    s32 scaleX;         /* +0x20 */
    s32 scaleY;         /* +0x24 */
};

/* Descriptores de terreno 3D (Atlasphere / Isométrico) */
struct Tile3DVertex {
    s32 height0;        /* +0x00 */
    s32 normalY;        /* +0x04 */
};

struct Tile3DDef {
    s32 baseHeight;     /* +0x00: Altura base de la baldosa */
    u16 vertexIndex;    /* +0x04: Índice de vértices asociados */
    u8 unk06[4];
    u8 kind;            /* +0x0a: Tipo de pendiente/orientación (0..12) */
    u8 padding;
};

struct Level3DTerrain {
    u8 unk00[0x28];
    u16 width;          /* +0x28: Ancho en baldosas */
    u16 height;         /* +0x2a: Alto en baldosas */
    const u16 *tileIndices; /* +0x2c: Matriz 2D de índices de baldosa */
    const struct Tile3DDef *tileDefs; /* +0x30: Definiciones de baldosa (12 bytes c/u) */
    const struct Tile3DVertex *vertices; /* +0x34: Datos de elevación/vértices (40 bytes c/u) */
};

/* Puntero global al terreno 3D del nivel */
extern struct Level3DTerrain * const * const gLevel3DTerrain;

/* Declaraciones de Eventos de Nivel (level_events.c) */
void LevelEvent_Destroy(struct LevelEventResources *self, u32 flags);
void thunk_EXT_FUN_03000e40(void);
void thunk_EXT_FUN_03000ed8(void);
void LevelEvent_ExecuteCallback(void *param);
void thunk_EXT_FUN_030017bc(void);
void thunk_EXT_FUN_03001858(void);
void thunk_EXT_FUN_030018fc(void);
void thunk_EXT_FUN_03001998(void);
void LevelEvent_SetState(u32 state);
void thunk_EXT_FUN_03001d80(void);
void LevelEvent_SetGlobalContext(void *context);
void thunk_EXT_FUN_030020ac(void);
void thunk_EXT_FUN_03002144(void);

void Level_EvaluateTileHeight(u32 kind, s32 *localX, s32 *localY);
s32 Level_SampleTerrainHeight(s32 x, s32 y);
void Level_EvaluateTileNormal(struct Vector3 *outNormal, s32 localX, s32 localY, const struct Tile3DDef *tileDef);
void Level_SampleTerrainNormal(struct Vector3 *outNormal, s32 x, s32 y);

/* Declaraciones de Desencadenadores Interactivos (interactive_triggers.c) */
void Trigger_CheckTunnelConstraint(s32 *pos, s32 progress, s32 unused1, s32 unused2, const struct TunnelTrigger *tunnel);
void Trigger_CheckBossGroundContact(s32 x, s32 y, const struct BossGroundTrigger *trig);
u32 Trigger_CheckRadialZone(s32 x, s32 y, const struct RadialTrigger *trig);
u32 Trigger_CheckPolynomialBoundary(s32 x, s32 y, const struct PolynomialTrigger *trig);
u32 Trigger_CheckAABBZone(s32 x, s32 y, const struct AABBTrigger *trig);
s32 Trigger_EvaluateLinearProfile(s32 x, s32 unused, const struct LinearProfileTrigger *trig);
void Trigger_EvaluateDomeHeight(struct Vector3 *outNormal, s32 dx, s32 dy, const struct DomeTrigger *trig);
void Trigger_EvaluateCubicSplineNormal(struct Vector3 *outNormal, s32 t, s32 unused, const struct CubicSplineTrigger *trig);

#endif /* GAME_LEVEL_LEVEL_EVENTS_H */
