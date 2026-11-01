#ifndef GUARD_GAME_VEHICLES_ATLASPHERE_H
#define GUARD_GAME_VEHICLES_ATLASPHERE_H

/*
 * Sistema y Física de Atlasphere (La Esfera Rodante)
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 *
 * Módulo de vehículo y física 3D para niveles de esfera rodante.
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 */

#include "core.h"
#include "engine/util/math_util.h"

/* =========================================================================
 * Estructuras Físicas 3D y de Colisión de la ROM
 * ========================================================================= */

/* Vector tridimensional en punto fijo (Q8 / Q12) */
struct Vector3 {
    s32 x;
    s32 y;
    s32 z;
};

/* Matriz de rotación 3x3 en punto fijo (Q30) */
struct Matrix3x3 {
    s32 m[3][3];
};

/* Sonda de contacto de terreno de la esfera (0..7, 8 sondas en total)
 * Tamaño exacto: 0x28 (40 bytes) */
struct AtlasphereContactProbe {
    struct Vector3 contactPoint; /* 0x00: Punto de contacto calculado */
    struct Vector3 dir;          /* 0x0c: Vector unitario de dirección de la sonda (Q8) */
    struct Vector3 offset;       /* 0x18: Desplazamiento escalado (dir * radio >> 8) */
    u32 probeIndex;              /* 0x24: Índice de la sonda (0..7) */
};

/* Estructura real de Vehículo Atlasphere en memoria ROM/RAM
 * Mapeo exacto de offsets verificado en Ghidra */
struct AtlasphereVehicle {
    u8 pad_00[0x3c];                         /* 0x000: Encabezado base de entidad/objeto */
    struct Vector3 contact;                  /* 0x03c: Vector de contacto / física de colisión */
    struct AtlasphereContactProbe probes[8]; /* 0x048: 8 sondas de contacto (8 * 0x28 = 0x140) */
    s32 radius;                              /* 0x188: Radio de la esfera */
    s32 unk_18c;                             /* 0x18c */
    s32 unk_190;                             /* 0x190 */
    s32 unk_194;                             /* 0x194 */
    s32 unk_198;                             /* 0x198 */
    s32 unk_19c;                             /* 0x19c */
    struct Vector3 angularVelocity;          /* 0x1a0: Momento angular / acumulación de torque */
    struct Matrix3x3 rotMatrix;              /* 0x1ac: Matriz de orientación 3x3 (0x24 bytes) */
    struct Vector3 linearVelocity;           /* 0x1d0: Velocidad lineal */
    struct Vector3 linearAccel;              /* 0x1dc: Aceleración lineal */
    struct Vector3 position;                 /* 0x1e8: Posición 3D del vehículo */
    struct Vector3 prevPosition;             /* 0x1f4: Posición 3D anterior (offset 500) */
    s32 unk_200;                             /* 0x200 */
    s32 unk_204;                             /* 0x204 */
    u8 state;                                /* 0x208: Estado/modo del vehículo */
    u8 pad_209[3];                           /* 0x209: Alineación */
    u32 stateTimer;                          /* 0x20c: Temporizador de fotogramas del estado */
};

/* Cámara de seguimiento vertical del jugador en Atlasphere (0x08053824, 0x0805382c) */
struct AtlasphereCamera {
    u8 pad_00[0x0c];                         /* 0x00..0x0b */
    s32 pitchOffset;                         /* 0x0c: Desplazamiento de inclinación actual */
    s32 unk_10;                              /* 0x10 */
    s32 holdTimer;                           /* 0x14: Temporizador de retención de ángulo (0x78) */
    s8 forceLookDown;                        /* 0x18: Bandera de forzado de vista inferior */
    u8 pad_19[3];                            /* 0x19..0x1b */
};

/* Componente de transformación 3D del jugador en Atlasphere (0x08053b40) */
struct AtlasphereTransform {
    void *owner;                             /* 0x00: Entidad propietaria */
    const void *vtable;                      /* 0x04: Puntero a tabla virtual */
    struct Matrix3x3 rotMatrix;              /* 0x08..0x2b: Matriz de rotación 3x3 (0x24 bytes) */
    struct Vector3 position;                 /* 0x2c..0x37: Posición 3D (x: 0x2c, y: 0x30, z: 0x34) */
    struct Vector3 offset;                   /* 0x38..0x43: Desplazamiento 3D (x: 0x38, y: 0x3c, z: 0x40) */
};

/* Estado de ejes y posiciones de sonda del jugador (0x08053c14) */
struct AtlasphereProbeAxes {
    u32 unk_00;                              /* 0x00 */
    const void *vtable;                      /* 0x04 */
    void *target;                            /* 0x08: Vehículo / entidad objetivo */
    struct Matrix3x3 axes;                   /* 0x0c..0x2f: Matriz 3x3 de ejes */
    u8 hasAxes;                              /* 0x30: Resultado de consulta de ejes */
    u8 pad_31[3];                            /* 0x31..0x33 */
    struct Vector3 primaryPos;               /* 0x34..0x3f: Posición primaria */
    s8 hasPrimaryPos;                        /* 0x40: Tipo de posición primaria */
    u8 pad_41[3];                            /* 0x41..0x43 */
    struct Vector3 secondaryOffset;          /* 0x44..0x4f: Desplazamiento secundario */
    u8 hasSecondaryOffset;                   /* 0x50: Resultado de consulta secundaria */
    u8 pad_51[3];                            /* 0x51..0x53 */
};

/* Controlador de sincronización física y rotación del jugador (0x08053cc8, 0x08053d14) */
struct AtlaspherePlayerController {
    void *owner;                             /* 0x00 */
    const void *vtable;                      /* 0x04 */
    struct AtlasphereVehicle *vehicle;       /* 0x08: Instancia física del vehículo */
    s32 unk_0c;                              /* 0x0c */
    struct Vector3 position;                 /* 0x10..0x1b: Posición sincronizada del jugador */
};

/* Malla 3D animada y caché de vértices de la esfera (0x08051970) */
struct AtlasphereMesh {
    void *owner;                             /* 0x00 */
    const u16 **frameTable;                  /* 0x04: Tabla de punteros a fotogramas */
    void *vertexCacheSlots[32];              /* 0x08..0x87: 32 ranuras de caché de vértices */
    u32 vertexCount;                         /* 0x88: Cantidad de vértices por fotograma */
    u32 frameCount;                          /* 0x8c: Cantidad total de fotogramas */
    s32 currentFrame;                        /* 0x90: Fotograma actual */
    s32 maxCachedFrame;                      /* 0x94: Límite de fotogramas en caché */
    void *vertexCacheBuffer;                 /* 0x98: Buffer alineado de caché de vértices */
    const void *vtable;                      /* 0x9c: Puntero a tabla virtual de malla */
};

/* Entidad de jugador/actor con subobjeto en escena (0x08055de8) */
struct AtlaspherePlayerEntity {
    u32 unk_00;                              /* 0x00 */
    const void *vtable;                      /* 0x04 */
    struct Vector3 position;                 /* 0x08..0x13 */
    s32 spriteHandle;                        /* 0x14 */
    u8 pad_18[0x0c];                         /* 0x18..0x23 */
    void *subObject;                         /* 0x24: Subobjeto asociado */
};

/* Escena de renderizado de entidades y canales de sprites de Atlasphere (0x080578ac) */
struct AtlasphereScene {
    u32 unk_00;                              /* 0x00 */
    const void *vtable;                      /* 0x04 */
    s32 *spriteSlotTable;                    /* 0x08: Tabla de 8 ranuras de sprites */
    u8 pad_0c[0xc0];                         /* 0x0c..0xcb */
    void *entities[32];                      /* 0xcc..0x14b: Lista de entidades a dibujar */
    s32 entityCount;                         /* 0x14c: Total de entidades en escena */
};

/* Entidad base registrada en la arena de Atlasphere (0x08057c5c / 0x08057bf0) */
struct AtlasphereEntity {
    u32 unk_00;                              /* 0x00 */
    const void *vtable;                      /* 0x04: Puntero a tabla virtual de entidad */
    struct Vector3 position;                 /* 0x08: Posición 3D (x: 0x08, y: 0x0c, z: 0x10) */
};

/* Obstáculo / Bumper / Plataforma móvil en niveles y arenas (0x08051cd4..0x08052768) */
struct AtlasphereMover {
    struct AtlasphereEntity base;            /* 0x00..0x13: Encabezado y posición renderizada */
    s32 spriteHandle;                        /* 0x14: Handle de OAM / sprite (-1 si inactivo) */
    struct Vector3 startPos;                 /* 0x18: Punto extremo inicial A */
    struct Vector3 endPos;                   /* 0x24: Punto extremo final B */
    struct Vector3 groundPos;                /* 0x30: Posición proyectada sobre el terreno */
    s32 direction;                           /* 0x3c: Sentido de desplazamiento (-1 o +1) */
    u32 activeAxis;                          /* 0x40: Eje principal (0 = X, 1 = Y) */
    struct Vector3 surfaceNormal;            /* 0x44: Normal del terreno en el punto actual */
    u32 unk_50;                              /* 0x50 */
    u32 moveParam;                           /* 0x54: Parámetro de velocidad / recorrido */
    u32 stepTimer;                           /* 0x58: Contador de paso de interpolación */
};

/* Objetivo / Anillo / Meta de proximidad en Atlasphere (0x08057110..0x080571f4) */
struct AtlasphereTarget {
    struct AtlasphereEntity base;            /* 0x00..0x13: Encabezado y posición (0x08, 0x0c, 0x10) */
    s32 spriteHandle;                        /* 0x14: Handle de sprite (-1 si inactivo) */
    void *targetRef;                         /* 0x18: Referencia de entidad asociada */
    u8 pad_1c[0x18];                         /* 0x1c..0x33 */
    u8 stateFlagA;                           /* 0x34 */
    u8 pad_35;                               /* 0x35 */
    u8 stateFlagB;                           /* 0x36 */
    u8 pad_37;                               /* 0x37 */
    u32 pathPointIndex;                      /* 0x38: Índice de nodo en la ruta del nivel */
};

/* Temporizador de repetición de entrada en menús (0x0805679c) */
struct AtlasphereRepeatTimer {
    s32 outputDir;                           /* 0x00: Valor de entrada filtrado */
    s32 timer;                               /* 0x04: Contador de retardo (-1 inactivo, 30 inicial, 5 repetición) */
};

/* Menú de configuración y opciones multijugador de Atlasphere (0x080560dc..0x080567e8) */
struct AtlasphereMenu {
    u32 unk_00;                              /* 0x00 */
    const void *vtable;                      /* 0x04 */
    u32 unk_08;                              /* 0x08 */
    void *options[8];                        /* 0x0c..0x2b: Arreglo de punteros a widgets de opción */
    s32 optionCount;                         /* 0x2c: Cantidad de opciones añadidas */
    s32 selectedIndex;                       /* 0x30: Índice de opción seleccionada */
    u32 unk_34;                              /* 0x34 */
    s32 unk_38;                              /* 0x38 */
    u8 modeType;                             /* 0x3c: Modo de menú (0 = multijugador) */
    u8 subMode;                              /* 0x3d: Submodo de opciones */
    u8 optVal0;                              /* 0x3e */
    u8 optVal1;                              /* 0x3f */
    u8 optVal2;                              /* 0x40 */
};

/* =========================================================================
 * Prototipos de Funciones Decompiladas Exactas (1-a-1 de baserom.gba)
 * ========================================================================= */

/* 0x08056e24: Calcula la magnitud euclidiana de un vector 3D */
s32 Vector3_Magnitude(const struct Vector3 *vec);

/* 0x08056e64: Producto cruz entre dos vectores 3D: out = a x b */
void Vector3_CrossProduct(struct Vector3 *out, const struct Vector3 *a, const struct Vector3 *b);

/* 0x08056ec4: Producto punto entre dos vectores 3D con desplazamiento de bits */
s32 Vector3_DotProduct(const struct Vector3 *a, const struct Vector3 *b, u32 shift);

/* 0x08055344: Obtiene la posición 3D actual del vehículo (offset 0x1e8) */
void Vehicle_GetPosition3D(const struct AtlasphereVehicle *vehicle, struct Vector3 *outPos);

/* 0x08055358: Obtiene la matriz de rotación 3x3 del vehículo (offset 0x1ac) */
void Vehicle_GetRotationMatrix3D(const struct AtlasphereVehicle *vehicle, struct Matrix3x3 *outMatrix);

/* 0x080553a8: Aplica torque angular por fuerza y brazo de palanca (r x F) */
void Vehicle_ApplyTorque(struct AtlasphereVehicle *vehicle, const struct Vector3 *force, const struct Vector3 *arm);

/* 0x08054bd4: Establece estado y reinicia orientación/velocidad si el estado es 0 */
void Vehicle_SetState(struct AtlasphereVehicle *vehicle, u8 state);

/* 0x08055460: Destructor de sondas y vehículo Atlasphere */
void Atlasphere_Destroy(struct AtlasphereVehicle *vehicle, u32 flags);

/* 0x080554dc: Física iterativa de paso de contacto con el terreno */
void Atlasphere_StepContactPhysics(struct Vector3 *contactPos, struct Vector3 *outDelta);

/* 0x08055610: Sondeo de colisión contra el mapa de elevación del terreno en 4 esquinas */
bool32 Atlasphere_ProbeTerrainCollision(struct Vector3 *center, struct Vector3 *outNormal, struct Vector3 *pos, s32 sampleDist);

/* 0x080557e0: Actualiza sonda de contacto individual 0..7 con ángulo e inclinación */
void Atlasphere_UpdateContactProbe(struct AtlasphereContactProbe *probe, u32 probeIndex);

/* 0x08055274: Actualización principal del paso físico de la esfera y sus 8 sondas */
void Atlasphere_UpdatePhysics(struct AtlasphereVehicle *vehicle, const struct Vector3 *newPos);

/* 0x08053df4: Resolución física elástica de choque entre dos esferas (bumpers / multiplayer) */
void Atlasphere_ResolveSphereCollision(
    struct Vector3 *outImpulse1, struct Vector3 *outSep1,
    struct Vector3 *outImpulse2, struct Vector3 *outSep2,
    struct Vector3 *deltaPos,
    const struct Vector3 *vel1, const struct Vector3 *vel2,
    s32 mass1, s32 mass2,
    s32 radius1, s32 radius2
);

/* 0x08051954: Carga la matriz identidad 3x3 en punto fijo Q30 */
void Matrix3x3_Identity(struct Matrix3x3 *matrix);

/* 0x08055b54: Actualiza elevación del terreno en la posición dada */
void Atlasphere_UpdateHeightMap(const struct Vector3 *pos);

/* 0x08055b0c: Copia la posición de contacto base */
void Atlasphere_InitContact(struct Vector3 *contact);

/* 0x08055b7c: Liberación de memoria condicional de sonda o contacto */
void Atlasphere_FreeProbeOrContact(void *ptr, u32 flags);

/* 0x080517f8: Extrae los 3 ángulos de Euler (X, Y, Z) desde una matriz 3x3 Q30 */
void Matrix3x3_ToEulerAngles(s16 *outAngles, const struct Matrix3x3 *matrix);

/* 0x0805187c: Construye una matriz 3x3 Q30 a partir de ángulos de Euler (Y, X, Z) */
void Matrix3x3_FromEulerAngles(struct Matrix3x3 *matrix, const s16 *angles);

/* 0x08051970: Inicializa la malla 3D de la esfera y sus 32 ranuras de caché de vértices */
struct AtlasphereMesh *AtlasphereMesh_Init(struct AtlasphereMesh *mesh, void *owner, const u16 *meshAsset);

/* 0x08053824: Reinicia el temporizador de retención de ángulo de cámara a 0x78 */
void AtlasphereCamera_ResetTimer(struct AtlasphereCamera *camera);

/* 0x0805382c: Actualiza e interpola la inclinación vertical de la cámara del jugador */
void AtlasphereCamera_UpdatePitch(struct AtlasphereCamera *camera);

/* 0x08053b40: Inicializa la transformación 3D del jugador con matriz identidad y posición */
struct AtlasphereTransform *AtlaspherePlayer_InitTransform(
    struct AtlasphereTransform *transform,
    const struct Vector3 *initPos,
    void *owner
);

/* 0x08053c14: Actualiza los ejes y posiciones primaria/secundaria de las sondas del jugador */
void AtlaspherePlayer_UpdateProbeAxes(struct AtlasphereProbeAxes *probeAxes);

/* 0x08053cc8: Ejecuta un paso físico del vehículo y sincroniza la posición 3D del controlador */
void AtlaspherePlayer_StepPhysicsAndSyncPos(
    struct AtlaspherePlayerController *controller,
    const struct Vector3 *newPos
);

/* 0x08053d14: Sincroniza la matriz de rotación 3x3 desde el vehículo hacia la salida */
bool32 AtlaspherePlayer_SyncRotationMatrix(
    struct AtlaspherePlayerController *controller,
    struct Matrix3x3 *outMatrix
);

/* 0x08055a90: Limita el impulso lateral de pendiente según la proyección de la sonda */
void AtlaspherePlayer_ClampSlopeImpulse(const struct AtlasphereContactProbe *probe, s32 *outImpulse);

/* 0x08055bf8: Inicializa una instancia de sprite de Atlasphere vinculada a VRAM */
void *AtlasphereSprite_Create(void *mem, u32 gfxA, u32 unk0, u32 gfxB, u32 vramSize, void *vramPtr);

/* 0x08055de8: Destruye la entidad del jugador/actor y libera su subobjeto y sprite */
void AtlaspherePlayer_DestroyEntity(struct AtlaspherePlayerEntity *entity, u32 flags);

/* 0x080569b8: Despacha el evento de baldosa especial según el índice en bits 4..7 */
void AtlaspherePlayer_DispatchTileTrigger(u32 triggerParam, const u32 *tileFlags);

/* 0x08056a98: Obtiene el desplazamiento de altura de una baldosa de terreno */
u32 AtlaspherePlayer_GetTileHeightOffset(const u32 *tileFlags);

/* 0x08056c18: Normaliza un vector 3D en punto fijo Q30 (0x40000000) */
bool32 Vector3_NormalizeQ30(struct Vector3 *vec);

/* 0x080578ac: Dibuja todas las entidades de la escena y vacía las 8 ranuras de sprites */
void AtlaspherePlayer_RenderScene(struct AtlasphereScene *scene);

/* 0x08057c5c: Inicializa la entidad base y la añade a la lista activa */
void AtlasphereEntity_Register(struct AtlasphereEntity *entity, u8 addToActiveList);

/* 0x08057bf0: Remueve la entidad de la lista activa y destruye su base */
void AtlasphereEntity_Unregister(struct AtlasphereEntity *entity, u32 flags);

/* 0x08051cd4: Inicializa un obstáculo/bumper móvil entre dos puntos 3D */
struct AtlasphereMover *AtlasphereMover_Init(struct AtlasphereMover *mover, u32 moveParam, const struct Vector3 *pointA, const struct Vector3 *pointB);

/* 0x08052538: Activa o libera el handle OAM del sprite asociado al obstáculo móvil */
void AtlasphereMover_SetSpriteActive(struct AtlasphereMover *mover, u32 active);

/* 0x08052768: Sincroniza la posición del obstáculo móvil con la altura y normal del terreno */
void AtlasphereMover_SyncTerrainHeight(struct AtlasphereMover *mover);

/* 0x080538c0: Libera el bloque de memoria dinámica asignado a la LUT de la arena */
void AtlasphereArena_FreeLut(void);

/* 0x080538dc: Reserva y copia la LUT de la arena y precalcula la tabla de inversos [-64..64] */
void AtlasphereArena_InitReciprocalLut(void);

/* 0x080560dc: Registra un elemento de opción en el menú */
void AtlasphereMenu_AddOption(struct AtlasphereMenu *menu, void *option);

/* 0x08056224: Inicializa la estructura base del menú de Atlasphere */
struct AtlasphereMenu *AtlasphereMenu_InitBase(struct AtlasphereMenu *menu);

/* 0x0805679c: Gestiona la autorrepetición direccional en menús */
void AtlasphereMenu_UpdateRepeatTimer(struct AtlasphereRepeatTimer *repeat, s32 inputDir);

/* 0x080567e8: Construye el menú de opciones de partida multijugador */
struct AtlasphereMenu *AtlasphereMenu_InitMultiplayerOptions(struct AtlasphereMenu *menu, u8 modeType, u8 subMode);

/* 0x08057110: Verifica si otra entidad está dentro del radio de proximidad del objetivo */
bool32 AtlasphereTarget_CheckProximity(struct AtlasphereTarget *target, void *otherEntity);

/* 0x080571a8: Destructor de entidad objetivo */
void AtlasphereTarget_Destroy(struct AtlasphereTarget *target, u32 flags);

/* 0x080571f4: Inicializa un objetivo/punto de control en la arena */
struct AtlasphereTarget *AtlasphereTarget_Init(struct AtlasphereTarget *target, void *targetRef, u32 pathPointIndex);


/* =========================================================================
 * Constantes y Definiciones de Compatibilidad para el Jugador y Modo Arena
 * ========================================================================= */

#define ATLASPHERE_STATE_MOUNT      0  // Montar en la esfera (inicio de nivel o respawn)
#define ATLASPHERE_STATE_ROLL       1  // Rodar libre (control estándar de movimiento e inercia)
#define ATLASPHERE_STATE_BRAKE      2  // Frenar con B (reducción rápida de velocidad)
#define ATLASPHERE_STATE_TURBO      3  // Turbo aceleración con A (impulso de alta velocidad)
#define ATLASPHERE_STATE_RAMP_JUMP  4  // Salto o lanzamiento balístico en rampa
#define ATLASPHERE_STATE_NITRO_HIT  5  // Choque contra trampas de Nitro (aturdido y retroceso)
#define ATLASPHERE_STATE_DECEL      6  // Desaceleración post-turbo hacia velocidad normal
#define ATLASPHERE_STATE_EXIT       7  // Salida de la esfera / meta de nivel

#define ATLASPHERE_BTN_BRAKE        B_BUTTON
#define ATLASPHERE_BTN_TURBO        A_BUTTON

#define ATLASPHERE_MODE_BUMPERS          0
#define ATLASPHERE_MODE_KING_OF_THE_HILL 1
#define ATLASPHERE_MODE_RING_MASTER      2
#define ATLASPHERE_MODE_DOMINATION       3

#define ATLASPHERE_FLAG_GROUNDED    (1 << 0)
#define ATLASPHERE_FLAG_IN_AIR      (1 << 1)
#define ATLASPHERE_FLAG_BOUNCING    (1 << 2)
#define ATLASPHERE_FLAG_RAMP_BOOST  (1 << 3)
#define ATLASPHERE_FLAG_SKIDDING    (1 << 4)

#define ATLASPHERE_DEFAULT_RADIUS       INT_TO_Q8(12)
#define ATLASPHERE_DEFAULT_MASS         INT_TO_Q8(1)
#define ATLASPHERE_DEFAULT_FRICTION     Q8(0.0625)
#define ATLASPHERE_BRAKE_FRICTION       Q8(0.35)
#define ATLASPHERE_DEFAULT_RESTITUTION  Q8(0.70)
#define ATLASPHERE_MAX_SPEED            Q8(4.5)
#define ATLASPHERE_MAX_TURBO_SPEED      Q8(8.0)
#define ATLASPHERE_ACCEL                Q8(0.35)
#define ATLASPHERE_GRAVITY              Q8(0.40)
#define ATLASPHERE_SLOPE_FACTOR         Q8(0.50)
#define ATLASPHERE_MAX_TURBO_METER      INT_TO_Q8(100)
#define ATLASPHERE_TURBO_DRAIN          INT_TO_Q8(2)
#define ATLASPHERE_TURBO_RECHARGE       Q8(0.50)

#define ATLASPHERE_MAX_PLAYERS          4
#define ATLASPHERE_MAX_RINGS            16

/* Estructura auxiliar de simulación clásica para componentes de jugador */
struct atlasphere_physics {
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 velX;
    s32 velY;
    s32 velZ;
    s32 accelX;
    s32 accelY;
    s32 slopeAngleX;
    s32 slopeAngleY;
    s32 rollAngleX;
    s32 rollAngleY;
    s32 angularVelX;
    s32 angularVelY;
    s32 radius;
    s32 mass;
    s32 friction;
    s32 restitution;
    s32 maxSpeed;
    u16 flags;
};

struct atlasphere_player {
    struct atlasphere_physics phys;
    struct AtlasphereVehicle vehicle;
    s32 state;
    s32 prevState;
    s32 stateTimer;
    s32 turboMeter;
    s32 maxTurboMeter;
    s32 turboCooldown;
    s32 brakePower;
    s32 nitroHitTimer;
    s32 invincibleTimer;
    s32 health;
    s32 score;
    s32 ringsCollected;
    u8 playerIndex;
    u8 isAi;
    u8 active;
    u8 animFrame;
    u16 keysHeld;
    u16 keysPressed;
};

struct atlasphere_ring {
    s32 posX;
    s32 posY;
    s32 radius;
    s32 points;
    u8 active;
    u8 owner;
    u16 respawnTimer;
};

struct atlasphere_hill_zone {
    s32 posX;
    s32 posY;
    s32 radius;
    s32 controllingPlayer;
    s32 contestTimer;
};

struct atlasphere_mp_arena {
    u8 gameMode;
    u8 playerCount;
    u16 timeRemaining;
    struct atlasphere_player players[ATLASPHERE_MAX_PLAYERS];
    struct atlasphere_ring rings[ATLASPHERE_MAX_RINGS];
    struct atlasphere_hill_zone hill;
    u32 scores[ATLASPHERE_MAX_PLAYERS];
    u32 hillTimers[ATLASPHERE_MAX_PLAYERS];
};

/* Prototipos de compatibilidad */
void Atlasphere_Init(struct atlasphere_player *player, s32 initX, s32 initY, u8 playerIndex);
void Atlasphere_Update(struct atlasphere_player *player);
void Atlasphere_Draw(struct atlasphere_player *player);
void Atlasphere_HandleInput(struct atlasphere_player *player, u16 keysHeld, u16 keysPressed);
void Atlasphere_Brake(struct atlasphere_player *player);
void Atlasphere_TurboBoost(struct atlasphere_player *player);
void Atlasphere_Hurt(struct atlasphere_player *player, s32 damage);
void Atlasphere_PlayerDestroy(struct atlasphere_player *player);

void AtlaspherePhysics_UpdateInertia(struct atlasphere_physics *phys);
void AtlaspherePhysics_ApplySlopeForce(struct atlasphere_physics *phys, s32 slopeGradX, s32 slopeGradY);
s32  AtlaspherePhysics_ResolveCollision(struct atlasphere_physics *phys, s32 wallMinX, s32 wallMaxX, s32 wallMinY, s32 wallMaxY);
void AtlaspherePhysics_CalculateBounce(struct atlasphere_physics *phys, s32 normalX, s32 normalY, s32 bounciness);
void AtlaspherePhysics_ApplyFriction(struct atlasphere_physics *phys, s32 surfaceFriction);

void AtlasphereMp_Init(struct atlasphere_mp_arena *arena, u8 gameMode, u8 playerCount);
void AtlasphereMp_Update(struct atlasphere_mp_arena *arena);
s32  AtlasphereMp_CheckBumpCollision(struct atlasphere_player *p1, struct atlasphere_player *p2);
s32  AtlasphereMp_ScoreRing(struct atlasphere_mp_arena *arena, struct atlasphere_player *player, s32 ringIndex);
void AtlasphereMp_UpdateHillTimer(struct atlasphere_mp_arena *arena);

#endif /* GUARD_GAME_VEHICLES_ATLASPHERE_H */
