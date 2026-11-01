#ifndef GUARD_GAME_LEVEL_WARP_ROOM_H
#define GUARD_GAME_LEVEL_WARP_ROOM_H

/*
 * include/game/level/warp_room.h
 *
 * Sala Central de Portales / Hub de Teletransporte (Nivel 0: "Island Intro" y Vórtices Temporales)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 *
 * Arquitectura del motor Vicarious Visions para el Hub interdimensional:
 * - Selección y navegación de mundos (Persia, Maya, Egipto, Volcánico, Espacio/Bonus).
 * - Portales de vórtice de flujo temporal (animación afín, rotación y pulsación senoidal).
 * - Pedestales de reliquias de tiempo (Zafiro, Oro, Platino) y cristales de poder.
 * - Pedestales de gemas claras y gemas de color (Roja, Verde, Azul, Amarilla).
 * - FSM del Hub, secuencia de teletransporte, comprobación de desbloqueo y registros de contrarreloj.
 */

#include "core.h"
#include "constants/levels.h"
#include "constants/level_flags.h"
#include "constants/progress_flags.h"
#include "game/level/game_progress.h"
#include "game/level/level_state.h"

/* Mundos / Cámaras del Hub de Portales */
#define WARP_WORLD_PERSIA     0  // Mundo 1: Persia / Arabia (Prints of Persia, Runaway Rug, Now It's Istanbul, Rock the Casaba, 101 Arabian Kites, Boss: Evil Crunch)
#define WARP_WORLD_MAYA       1  // Mundo 2: Maya / Isla / Río Nilo (Lagoony Tunes, Tiki Torture, Water Logged, Wild Nile Ride, Boss: Evil Coco)
#define WARP_WORLD_EGYPT      2  // Mundo 3: Egipto / Esfinge / Pirámides (Pharaoh's Funhouse, Hoppin' Coffins, Slip-N-Slidin' Sphinx, King Too Uncommon, Boss: Fake Crash)
#define WARP_WORLD_VOLCANO    3  // Mundo 4: Volcánico / Prehistórico (Magma Mania, Run From the Sun, Mister Lava Lava, Eruption Disruption, Fire Walker, Boss: N. Trance)
#define WARP_WORLD_SPACE      4  // Mundo 5: Espacio / Atlasphere / Reino Secreto (Globe Trottin', Barrel Roll, Flockful of Seagulls, Rocks Can Roll, Spaced Out, Boss: N. Tropy)
#define WARP_WORLD_COUNT      5

/* Capacidad máxima de portales por cámara del Hub (4-5 fases estándar + 1 portal de jefe) */
#define WARP_ROOM_MAX_PORTALS 6

/* Estados de la Sala de Portales (Hub FSM) */
#define WARP_ROOM_STATE_INIT            0  // Inicialización de cámara, decorados y portales
#define WARP_ROOM_STATE_WALK            1  // Desplazamiento libre de Crash por el Hub
#define WARP_ROOM_STATE_INSPECT         2  // Crash sobre el pedestal inspeccionando registros/holograma
#define WARP_ROOM_STATE_TELEPORT_START  3  // Activación del vórtice y carga del haz temporal
#define WARP_ROOM_STATE_TELEPORTING     4  // Crash absorbido girando hacia el vórtice
#define WARP_ROOM_STATE_FADE_OUT        5  // Fundido a blanco/negro y cambio de sala
#define WARP_ROOM_STATE_RETURN          6  // Materialización al reaparecer tras completar una fase

/* Estados individuales de cada portal de vórtice */
#define PORTAL_STATE_LOCKED     0  // Cerrado / barrera de cristales activa
#define PORTAL_STATE_UNLOCKING  1  // Secuencia de apertura de barrera
#define PORTAL_STATE_IDLE       2  // Vórtice activo y rotando pacíficamente
#define PORTAL_STATE_APPROACH   3  // Jugador sobre el pedestal, mostrando tarjeta de tiempos
#define PORTAL_STATE_ACTIVATED  4  // Succión gravitatoria / haz de teletransporte activo

/* Tipos de reliquia de tiempo */
#define RELIC_TYPE_NONE      0
#define RELIC_TYPE_SAPPHIRE  1
#define RELIC_TYPE_GOLD      2
#define RELIC_TYPE_PLATINUM  3

/* Constantes de interacción y animación */
#define VORTEX_APPROACH_DIST    (28 << 8)  // Distancia Q8 para activar la tarjeta de registros (28 px)
#define VORTEX_ENTER_DIST       (14 << 8)  // Distancia Q8 para succionar a Crash al centro (14 px)
#define VORTEX_ROTATION_SPEED   6          // Incremento de ángulo angular por frame
#define VORTEX_PULSE_SPEED      4          // Velocidad de pulsación de escala senoidal
#define VORTEX_BASE_SCALE       0x0100     // Escala base afín 1.0 (Q8)

/* Efectos de sonido del Hub */
#ifndef SFX_MENU_MOVE
#define SFX_MENU_MOVE        0x14
#endif
#ifndef SFX_PORTAL_OPEN
#define SFX_PORTAL_OPEN      0x28
#endif
#ifndef SFX_TELEPORT
#define SFX_TELEPORT         0x29
#endif
#ifndef SFX_PORTAL_LOCKED
#define SFX_PORTAL_LOCKED    0x2A
#endif

/* Estructura de Portal de Vórtice Temporal y Pedestal */
struct warp_portal {
    u8 portalId;             // Índice en la sala (0..5)
    u8 levelId;              // ID de nivel de destino (LEVEL_*)
    u8 worldId;              // ID del mundo (WARP_WORLD_*)
    u8 state;                // Estado actual del portal (PORTAL_STATE_*)
    u8 isUnlocked;           // ¿Barrera abierta?
    u8 requiredCrystals;     // Cristales requeridos para abrir
    u8 requiredBossId;       // Jefe previo necesario (o 0xFF si ninguno)
    u8 isBossPortal;         // 1 si es el portal del jefe del mundo
    u8 hasCrystal;           // Guardado: cristal obtenido
    u8 hasCrateGem;          // Guardado: gema de todas las cajas
    u8 hasSecretGem;         // Guardado: gema de ruta secreta
    u8 relicType;            // RELIC_TYPE_* obtenido
    u16 bestTime;            // Mejor tiempo en décimas de segundo (o 0)
    u16 targetTimes[3];      // Tiempos objetivo: [0]=Zafiro, [1]=Oro, [2]=Platino
    s32 posX;                // Coordenada X del centro del vórtice (Q8)
    s32 posY;                // Coordenada Y del centro del vórtice (Q8)
    s32 pedestalX;           // Coordenada X del pedestal (Q8)
    s32 pedestalY;           // Coordenada Y del pedestal (Q8)
    s16 vortexAngle;         // Ángulo de rotación del vórtice (0..255)
    s16 vortexScale;         // Escala afín del vórtice (Q8)
    u8 vortexAlpha;          // Nivel de mezcla de transparencia (0..16)
    u8 vortexFrame;          // Frame de animación
    u16 animTimer;           // Temporizador general de oscilación
    u16 pedestalGlow;        // Brillo pulsante del pedestal
    u8 showRecords;          // Bandera para dibujar la tarjeta HUD de contrarreloj
    u8 pad[3];
};

/* Estructura de la Sala Central de Portales (Warp Room Hub) */
struct warp_room {
    u8 state;                                          // Estado del Hub (WARP_ROOM_STATE_*)
    u8 prevState;                                      // Estado anterior
    u8 currentWorld;                                   // Mundo/cámara activa (0..4)
    u8 selectedPortalIndex;                            // Portal enfocado actualmente
    u8 portalCount;                                    // Cantidad de portales activos en la cámara
    u8 teleportTimer;                                  // Cuenta atrás de absorción temporal
    u8 fadeTimer;                                      // Temporizador de fundido de pantalla
    u8 targetLevelId;                                  // Nivel al que se teletransporta
    u8 allowInput;                                     // Si el jugador tiene control
    u8 totalCrystals;                                  // Total cristales guardados
    u8 totalRelics;                                    // Total reliquias guardadas
    u8 totalGems;                                      // Total gemas guardadas
    u8 completionPercent;                              // Porcentaje de juego completado
    u16 roomTimer;                                     // Frames totales en el Hub
    s32 cameraX;                                       // Desplazamiento X de cámara (Q8)
    s32 cameraY;                                       // Desplazamiento Y de cámara (Q8)
    struct warp_portal portals[WARP_ROOM_MAX_PORTALS]; // Portales de la cámara
    struct game_progress *progress;                    // Puntero a bloque de guardado
    struct level_state *levelState;                    // Puntero a estado global
};

/* Prototipos de la Sala de Portales (warp_room.c) */
void WarpRoom_Init(struct warp_room *self, u8 worldId);
void WarpRoom_Update(struct warp_room *self);
void WarpRoom_Draw(struct warp_room *self);
void WarpRoom_SelectLevel(struct warp_room *self, u8 portalIdx);
u8 WarpRoom_CheckPortalUnlock(const struct warp_room *self, u8 portalIdx);
void WarpRoom_Destroy(struct warp_room *self);

/* Métodos auxiliares de navegación y datos del Hub */
void WarpRoom_SwitchWorld(struct warp_room *self, u8 newWorld);
void WarpRoom_HandleInput(struct warp_room *self, u32 keys);
void WarpRoom_RefreshProgress(struct warp_room *self);
u8 WarpRoom_IsWorldUnlocked(const struct warp_room *self, u8 worldId);
void WarpRoom_PrevPortal(struct warp_room *self);
void WarpRoom_NextPortal(struct warp_room *self);
s32 WarpRoom_GetCameraCenterX(const struct warp_room *self);
s32 WarpRoom_GetCameraCenterY(const struct warp_room *self);
void WarpRoom_ClampCamera(struct warp_room *self, s32 minX, s32 maxX, s32 minY, s32 maxY);

/* Prototipos de Portales Individuales y Pedestales (warp_portal.c) */
void WarpPortal_Init(struct warp_portal *portal, u8 portalId, u8 levelId, u8 worldId, s32 x, s32 y);
void WarpPortal_Update(struct warp_portal *portal, s32 playerDist);
void WarpPortal_AnimateVortex(struct warp_portal *portal);
void WarpPortal_ShowRecords(const struct warp_portal *portal);
u8 WarpPortal_GetDestLevel(const struct warp_portal *portal);
void WarpPortal_SetPosition(struct warp_portal *portal, s32 x, s32 y);

/* Métodos auxiliares de renderizado y colisión de portales */
void WarpPortal_DrawPedestal(const struct warp_portal *portal);
void WarpPortal_DrawVortex(const struct warp_portal *portal);
u8 WarpPortal_IsPlayerInside(const struct warp_portal *portal, s32 playerX, s32 playerY);
u8 CheckLevelGem_Red(u8 levelId);
void CheckLevelGemsAndRelics(u8 levelId, u8 *outGems, u8 *outRelic);
void WarpProgress_DecompressMap(const u8 *src, u16 *dst, u32 size);

#endif /* GUARD_GAME_LEVEL_WARP_ROOM_H */
