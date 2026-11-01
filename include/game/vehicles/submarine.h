#ifndef GUARD_GAME_VEHICLES_SUBMARINE_H
#define GUARD_GAME_VEHICLES_SUBMARINE_H

/*
 * include/game/vehicles/submarine.h
 *
 * Subsistema de Vehículo Submarino y Físicas Hidrodinámicas Acuáticas
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Motor Vicarious Visions (GBA)
 *
 * Rango ROM asignado: 0x08028000 - 0x0802c000 (43 funciones verificadas 1:1)
 *
 * Componentes principales:
 *   - HUD submarino (vidas, wumpas, cronómetro de inmersión y barra de oxígeno/energía)
 *   - Renderizador tipográfico y fuentes OAM para interfaz sumergida
 *   - Físicas hidrodinámicas de flotabilidad, resistencia y corrientes submarinas
 *   - Simulación de campo de burbujas en tiempo real con renderizado VRAM por píxel
 *   - Lanzamiento balístico de torpedos y seguimiento de trayectoria (Bresenham)
 *   - Detección de peligros y minas acuáticas
 */

#include "core.h"
#include "globals.h"
#include "engine/util/math_util.h"

/* --- Estados del Submarino --- */
#define SUBMARINE_STATE_IDLE         0   /* Suspensión neutral en agua */
#define SUBMARINE_STATE_CRUISE       1   /* Navegación subacuática activa */
#define SUBMARINE_STATE_DIVE         2   /* Inmersión descendente */
#define SUBMARINE_STATE_SURFACE      3   /* Ascenso hacia la superficie */
#define SUBMARINE_STATE_BOOST        4   /* Propulsión turbo por hélice */
#define SUBMARINE_STATE_HURT         5   /* Impacto contra roca o mina submarina */
#define SUBMARINE_STATE_DEAD         6   /* Destrucción de la escafandra / implosión */
#define SUBMARINE_STATE_EXIT         7   /* Salida de la zona acuática */

/* --- Ángulos direccionales para torpedos y navegación (8 direcciones) --- */
#define SUBMARINE_DIR_RIGHT          0       /* 0 grados */
#define SUBMARINE_DIR_DOWN_RIGHT     0x2D    /* 45 grados */
#define SUBMARINE_DIR_DOWN           0x5A    /* 90 grados */
#define SUBMARINE_DIR_DOWN_LEFT      0x87    /* 135 grados */
#define SUBMARINE_DIR_LEFT           0xB4    /* 180 grados */
#define SUBMARINE_DIR_UP_LEFT        0xE1    /* 225 grados */
#define SUBMARINE_DIR_UP             0x10E   /* 270 grados */
#define SUBMARINE_DIR_UP_RIGHT       0x13B   /* 315 grados */

/* --- Constantes del HUD y partículas submarinas --- */
#define SUBMARINE_MAX_BUBBLES        0x30    /* 48 partículas activas de burbujas */
#define SUBMARINE_POOL_BUFFER_SIZE   0x800   /* 2048 bytes para memoria de partículas */
#define SUBMARINE_INDEX_BUFFER_SIZE  0x400   /* 1024 bytes para índices de nodos */

#define SUBMARINE_WORLD_MAX_X        0xF000  /* Límite horizontal máximo de nivel submarino */
#define SUBMARINE_WORLD_MAX_Y        0xA000  /* Límite de profundidad máxima de nivel */

/* --- Estructura del HUD del Submarino --- */
typedef struct SubmarineHUD {
    s32 state;                  /* 0x00: Modo de estado general del HUD */
    s32 timerOffset;            /* 0x04: Offset de animación del temporizador */
    s32 wumpaState;             /* 0x08: Estado del contador de frutas Wumpa */
    s32 wumpaOffset;            /* 0x0C: Offset de animación Wumpa */
    s32 timerState;             /* 0x10: Estado activo del cronómetro de nivel */
    s32 timerParam;             /* 0x14: Parámetro / contador del temporizador */
    s32 unused18;               /* 0x18 */
    s32 unused1c;               /* 0x1C */
    s32 currentLives;           /* 0x20: Vidas actuales calculadas */
    s32 currentWumpa;           /* 0x24: Cantidad de Wumpas actuales */
    s32 currentFrames;          /* 0x28: Fotogramas de tiempo transcurrido */
    s32 currentCentis;          /* 0x2C: Centésimas de segundo */
    s32 unused30;               /* 0x30 */
    s32 unused34;               /* 0x34 */
    s32 unused38;               /* 0x38 */
    s32 meterVal;               /* 0x3C: Medidor de oxígeno / energía del submarino */
    s32 unused40;               /* 0x40 */
    s32 prevLives;              /* 0x44: Vidas previas en fotograma anterior */
    s32 prevWumpa;              /* 0x48: Wumpas previos en fotograma anterior */
    s32 prevFrames;             /* 0x4C: Fotogramas previos */
    s32 prevCentis;             /* 0x50: Centésimas previas */
    s32 unused54;               /* 0x54 */
    s32 unused58;               /* 0x58 */
    s32 unused5c;               /* 0x5C */
    s32 prevMeterVal;           /* 0x60: Valor previo del medidor */
    s32 unused64;               /* 0x64 */
    void *spritesArray;         /* 0x68: Puntero al array de sprites dinámicos */
    s32 livesHudGfx;            /* 0x6C: Estructura interna de sprites de vidas */
} SubmarineHUD;

/* --- Estructura de Contexto de Fuente Tipográfica --- */
typedef struct SubmarineFont {
    s8  oamX;                   /* 0x00: Posición X en OAM */
    u8  oamFlags1;              /* 0x01: Banderas de renderizado OAM */
    u16 oamAttr0;               /* 0x02: Atributo 0 de OAM */
    u8  oamFlags2;              /* 0x03: Banderas de simetría */
    u16 oamAttr1;               /* 0x04: Atributo 1 de OAM */
    u8  paletteBank;            /* 0x05: Banco de paleta OAM */
    u8  pad06[6];               /* 0x06 */
    u8  charMap[256];           /* 0x0C: Tabla de remapeo de caracteres ASCII a glifos */
    s32 *glyphMetrics;          /* 0x10C / 0x110: Tabla de anchos y métricas de glifos */
    s32 cursorX;                /* 0x114: Cursor horizontal de dibujo */
    s32 baseY;                  /* 0x118: Coordenada vertical base */
    s32 unused11c;              /* 0x11C */
    s32 unused120;              /* 0x120 */
    s32 spaceWidth;             /* 0x124: Ancho en píxeles del espacio en blanco */
    s32 tileSize;               /* 0x128: Tamaño en bytes por tile */
    s32 tileBaseAddr;           /* 0x130: Dirección base de VRAM de tiles */
    void *paletteBuffer;        /* 0x134: Búfer de paleta para glifos */
    void *vtable;               /* 0x138: Tabla de funciones virtuales */
} SubmarineFont;

/* --- Estructura de Torpedo Subacuático / Proyectil --- */
typedef struct SubmarineTorpedo {
    void *entityPtr;            /* 0x00: Entidad dinámica enlazada */
    s32 posY;                   /* 0x04: Posición Y */
    s32 unused08;               /* 0x08 */
    void *vtable;               /* 0x0C: Vtable del proyectil */
    s32 width;                  /* 0x10: Ancho / offset X */
    s32 height;                 /* 0x14: Alto / offset Y */
    s32 centerX;                /* 0x18: Coordenada central X */
    s32 centerY;                /* 0x1C: Coordenada central Y */
    s32 angleQ8;                /* 0x20: Ángulo en punto fijo Q8 */
    s32 speed;                  /* 0x24: Velocidad de desplazamiento */
    /* Estado del algoritmo de línea Bresenham */
    s32 bresStartX;             /* 0x28: Coordenada inicial X (píxeles) */
    s32 bresStartY;             /* 0x2C: Coordenada inicial Y */
    s32 bresEndX;               /* 0x30: Coordenada destino X */
    s32 bresEndY;               /* 0x34: Coordenada destino Y */
    s32 bresDx;                 /* 0x38 */
    s32 bresDy;                 /* 0x3C */
    s32 bresErr;                /* 0x40 */
    s32 bresStep;               /* 0x44 */
} SubmarineTorpedo;

/* --- Estructura de Peligro / Mina Acuática --- */
typedef struct SubmarineHazard {
    void *spriteObj;            /* 0x00: Objeto de sprite del peligro */
    s32 unused04;               /* 0x04 */
    s32 unused08;               /* 0x08 */
    void *vtable;               /* 0x0C */
    s32 targetAngle;            /* 0x10: Ángulo objetivo */
    s32 timer;                  /* 0x14: Temporizador de pulsación */
    s32 unused18;               /* 0x18 */
    s32 activeFlag;             /* 0x1C: Flag de activación */
    u8  blinkState;             /* 0x20: Estado de parpadeo */
    u8  visible;                /* 0x21: Visibilidad actual */
} SubmarineHazard;

/* --- Estructura de Partícula de Burbuja Subacuática --- */
typedef struct SubmarineParticle {
    s32 posX;                   /* 0x00: Posición X en Q8 */
    s32 posY;                   /* 0x04: Posición Y en Q8 */
    s32 radius;                 /* 0x08: Radio de dispersión */
    s32 angle;                  /* 0x0C: Ángulo / fase oscilatoria */
    s32 speed;                  /* 0x10: Velocidad de ascenso */
    s32 intensity;              /* 0x14: Nivel de brillo / transparencia */
    s32 sizeType;               /* 0x18: 0=pequeña, 1=mediana, 2=grande */
} SubmarineParticle;

/* --- Estructura de Control y Estado del Jugador en Submarino --- */
typedef struct SubmarinePlayer {
    void *vramTileBuffer;       /* 0x00: Búfer de tiles en VRAM (0x6000000) */
    void *vramMapBuffer;        /* 0x04: Búfer de mapa de fondo en VRAM */
    SubmarineParticle *bubbles; /* 0x08: Array de partículas de burbujas */
    s32 activeBubbleCount;      /* 0x0C: Cantidad de burbujas activas */
    s32 lineOffsetTable[20];    /* 0x10 - 0x5C: Desplazamientos de línea de render */
    s32 targetAngle;            /* 0x60: Ángulo objetivo hacia el que gira el submarino */
    s32 posX;                   /* 0x64 (100 = 0x64): Coordenada X actual */
    s32 posY;                   /* 0x68: Coordenada Y actual */
    s32 targetX;                /* 0x6C: Coordenada objetivo X */
    s32 targetY;                /* 0x70: Coordenada objetivo Y */
    u8  movedX;                 /* 0x74: Bandera de movimiento horizontal */
    u8  movedY;                 /* 0x75: Bandera de movimiento vertical */
    u8  boosting;               /* 0x76: Bandera de propulsión turbo */
    u8  pad77;                  /* 0x77 */
    s32 steerAngle;             /* 0x78: Ángulo de dirección de la hélice */
    s32 speedStep;              /* 0x7C: Paso de aceleración / velocidad */
} SubmarinePlayer;

/* ========================================================================
 * PROTOTIPOS DE LAS 43 FUNCIONES VERIFICADAS 1:1 CON GHIDRA
 * ======================================================================== */

/* --- submarine_player.c (27 funciones) --- */
u32  SubmarineHUD_DrawDigits(u32 *hud);                                      /* 0x080282a0 */
u32  SubmarineHUD_DrawTimer(u32 *hud);                                       /* 0x080283a0 */
u32  SubmarineHUD_DrawWumpa(u32 *hud);                                       /* 0x08028788 */
u32  SubmarineHUD_DrawStatusMeter(u32 *hud);                                 /* 0x080288a8 */
u32  SubmarineHUD_SetTimerActive(u32 *hud);                                  /* 0x08028cc0 */
u32  SubmarineHUD_SetCounterActive(u32 *hud);                                /* 0x08028cf0 */
u32  SubmarineHUD_SetWumpaActive(u32 *hud);                                  /* 0x08028d20 */
u32  SubmarineHUD_Destroy(u32 *hud, u32 flags);                              /* 0x08028dc4 */
u32  SubmarineFont_DispatchChar(u32 font, s32 ch);                           /* 0x08029034 */
u32  SubmarineFont_RenderGlyph(u8 *font, s32 ch);                            /* 0x08029158 */
u32  SubmarineFont_DrawString(u32 font, const u8 *str, s32 len);             /* 0x08029274 */
u64  SubmarineFont_GetStringWidth(u32 font, const u8 *str, s32 len);         /* 0x08029298 */
u32  SubmarineFont_SetPalette(u32 font, u8 palIndex);                        /* 0x08029390 */
u32  SubmarineFont_Destroy(u32 font, u32 flags);                             /* 0x08029484 */
u64  SubmarineTorpedo_Init(u32 *obj);                                        /* 0x0802a1b4 */
u32  SubmarineTorpedo_Update(u32 *obj, s32 param_2, s32 param_3);            /* 0x0802a234 */
u64  SubmarineTorpedo_Create(u32 *obj, u32 p2, u32 p3, u32 p4, u32 p5);      /* 0x0802a3bc */
u32  SubmarineTorpedo_CalculateVelocity(u32 *obj, s32 angleDeg, s32 speed);  /* 0x0802a3f4 */
u64  SubmarineEmitter_Create(u32 *obj, u32 p2, u32 p3, u32 p4, u32 p5);      /* 0x0802a614 */
u64  SubmarineAux_Create(u32 *obj);                                          /* 0x0802a678 */
u64  SubmarineAux_Init(u32 *obj);                                            /* 0x0802a760 */
u32  SubmarineTorpedo_Launch(u32 *obj);                                      /* 0x0802a8e0 */
u32  SubmarineTrajectory_InitBresenham(u32 *obj);                            /* 0x0802ab50 */
u64  SubmarineHazard_Init(u32 *obj);                                         /* 0x0802aba0 */
u32  SubmarineHazard_Update(u32 *obj);                                       /* 0x0802abdc */
void SubmarinePlayer_SetTargetAngle(u32 *obj, u32 angle);                    /* 0x0802acbc */
u64  SubmarinePlayer_Destroy(u32 *obj);                                      /* 0x0802acc0 */

/* --- submarine_physics.c (16 funciones) --- */
u32  SubmarinePhysics_InitPool(u32 param_1);                                 /* 0x0802acdc */
u32  SubmarinePhysics_FreeNode(u32 nodePtr);                                 /* 0x0802ad84 */
u64  SubmarinePhysics_AllocNode(s32 size);                                   /* 0x0802ae10 */
u32  SubmarinePhysics_RenderParticles(u32 p1, u16 p2, u32 p3, u32 p4);       /* 0x0802af44 */
u32  SubmarinePhysics_ResetPool(void);                                       /* 0x0802b064 */
u64  SubmarinePhysics_FreeParticleList(u8 *p1);                              /* 0x0802b0cc */
u32  SubmarinePhysics_SpawnParticle(u8 *p1, u32 p2, u32 p3, u32 p4);         /* 0x0802b1b0 */
u32  SubmarinePhysics_ResetForces(void);                                     /* 0x0802b284 */
u32  SubmarinePhysics_ClearGlobalForces(void);                               /* 0x0802b2c4 */
u32  SubmarinePhysics_ResolveCollision(u32 *player, s32 offset, u32 p3);      /* 0x0802b36c */
u32  SubmarinePhysics_UpdateCollision(u32 *player);                          /* 0x0802b478 */
u64  SubmarinePhysics_ApplyHydrodynamics(u32 *player, u32 p2, u32 p3, s32 p4);/* 0x0802b4ec */
u32  SubmarinePlayer_UpdatePhysics(u32 *player);                             /* 0x0802b628 */
u32  SubmarinePhysics_SimulateWater(u32 *player);                            /* 0x0802b764 */
u32  SubmarinePhysics_UpdateBubbles(u32 *player);                            /* 0x0802b7ec */
u32  SubmarinePhysics_ResetBubble(u32 *player, s32 index);                   /* 0x0802bb40 */

#endif /* GUARD_GAME_VEHICLES_SUBMARINE_H */
