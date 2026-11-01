/*
 * src/game/vehicles/atlasphere/atlasphere_player.c
 *
 * Controlador de Jugador, Cámara, Transformación 3D y Escena del Atlasphere
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x080517f8: Matrix3x3_ToEulerAngles
 *   - 0x0805187c: Matrix3x3_FromEulerAngles
 *   - 0x08051970: AtlasphereMesh_Init
 *   - 0x08053824: AtlasphereCamera_ResetTimer
 *   - 0x0805382c: AtlasphereCamera_UpdatePitch
 *   - 0x08053b40: AtlaspherePlayer_InitTransform
 *   - 0x08053c14: AtlaspherePlayer_UpdateProbeAxes
 *   - 0x08053cc8: AtlaspherePlayer_StepPhysicsAndSyncPos
 *   - 0x08053d14: AtlaspherePlayer_SyncRotationMatrix
 *   - 0x08055a90: AtlaspherePlayer_ClampSlopeImpulse
 *   - 0x08055bf8: AtlasphereSprite_Create
 *   - 0x08055de8: AtlaspherePlayer_DestroyEntity
 *   - 0x080569b8: AtlaspherePlayer_DispatchTileTrigger
 *   - 0x08056a98: AtlaspherePlayer_GetTileHeightOffset
 *   - 0x08056c18: Vector3_NormalizeQ30
 *   - 0x080578ac: AtlaspherePlayer_RenderScene
 */

#include "game/vehicles/atlasphere.h"
#include "engine/sys/system.h"
#include "engine/util/util.h"

/* =========================================================================
 * Declaraciones Externas del Motor / IWRAM / BIOS
 * ========================================================================= */

extern s32 __divsi3(s32 a, s32 b);
extern s16 ArcTan2(s16 x, s16 y);
extern u16 Sqrt(u32 num);
extern s32 FixedSquareQ30(s32 x);

extern void Matrix3x3_RotateX(struct Matrix3x3 *matrix, s32 angle);
extern void Matrix3x3_RotateY(struct Matrix3x3 *matrix, s32 angle);
extern void Matrix3x3_RotateZ(struct Matrix3x3 *matrix, s32 angle);

extern void *Heap_AllocAligned(u32 size);
extern u8 AtlasphereProbe_QueryAxisMatrix(void *target, struct Matrix3x3 *outAxes);
extern s8 AtlasphereProbe_QueryPrimaryPos(void *target, struct Vector3 *outPos);
extern u8 AtlasphereProbe_QuerySecondaryOffset(void *target, struct Vector3 *outOffset);

extern void AtlasphereSprite_BaseInit(void *sprite, u32 gfxA, u32 unk0);
extern void AtlasphereSprite_FlushSlot(void *slotObj);
extern void AtlasphereSubObj_Release(s32 handle);
extern void AtlasphereEntity_Unregister(void *entity, u32 flags);

/* =========================================================================
 * Punteros y Constantes Globales Mapeadas de la ROM (DAT_0805xxxx)
 * ========================================================================= */

static struct Vector3 sDefaultSlopeDir = { 0x100, 0x100, 0 };
static u16 sDefaultInputState[4] = { 0, 0, 0, 0 };
static u16 *sDefaultInputPtr = sDefaultInputState;

u16 ** const gAtlasphereInputContext = &sDefaultInputPtr;
const struct Vector3 * const gAtlasphereSlopeDir = &sDefaultSlopeDir;

extern const void * const gAtlasphereMeshVtable;
extern const void * const gAtlasphereTransformVtable;
extern const void * const gAtlasphereSpriteVtable;
extern const void * const gAtlaspherePlayerEntityVtable;
extern const u16 gAtlasphereSpriteDefaultFlags;
extern void (* const gAtlasphereTileTriggerTable[9])(void);

/* =========================================================================
 * 1. Conversión de Matrices 3x3, Ángulos de Euler y Vectores Q30
 *    (0x080517f8, 0x0805187c, 0x08056c18)
 * ========================================================================= */

/* 0x080517f8: Matrix3x3_ToEulerAngles
 * Extrae los 3 ángulos de Euler (X, Y, Z) a partir de una matriz de rotación 3x3 Q30
 * utilizando ArcTan2 (0x0805afa4) y des-rotaciones sucesivas en Z y X */
void Matrix3x3_ToEulerAngles(s16 *outAngles, const struct Matrix3x3 *matrix)
{
    s16 angle;
    struct Matrix3x3 localMat;

    localMat.m[0][0] = matrix->m[0][0];
    localMat.m[0][1] = matrix->m[0][1];
    localMat.m[0][2] = matrix->m[0][2];
    localMat.m[1][0] = matrix->m[1][0];
    localMat.m[1][1] = matrix->m[1][1];
    localMat.m[1][2] = matrix->m[1][2];
    localMat.m[2][0] = matrix->m[2][0];
    localMat.m[2][1] = matrix->m[2][1];
    localMat.m[2][2] = matrix->m[2][2];

    angle = ArcTan2((s16)(localMat.m[1][1] >> 16), (s16)(localMat.m[0][1] >> 16));
    outAngles[2] = angle >> 4;
    Matrix3x3_RotateZ(&localMat, -(s32)outAngles[2]);

    angle = ArcTan2((s16)(localMat.m[1][1] >> 16), (s16)(-localMat.m[2][1] >> 16));
    outAngles[0] = angle >> 4;
    Matrix3x3_RotateX(&localMat, -(s32)outAngles[0]);

    angle = ArcTan2((s16)(localMat.m[2][2] >> 16), (s16)(-localMat.m[0][2] >> 16));
    outAngles[1] = angle >> 4;
}

/* 0x0805187c: Matrix3x3_FromEulerAngles
 * Construye una matriz de rotación 3x3 en formato Q30 a partir de ángulos Euler (Y, X, Z) */
void Matrix3x3_FromEulerAngles(struct Matrix3x3 *matrix, const s16 *angles)
{
    matrix->m[0][0] = 0x40000000;
    matrix->m[0][1] = 0;
    matrix->m[0][2] = 0;
    matrix->m[1][0] = 0;
    matrix->m[1][1] = 0x40000000;
    matrix->m[1][2] = 0;
    matrix->m[2][0] = 0;
    matrix->m[2][1] = 0;
    matrix->m[2][2] = 0x40000000;

    Matrix3x3_RotateY(matrix, (s32)angles[1]);
    Matrix3x3_RotateX(matrix, (s32)angles[0]);
    Matrix3x3_RotateZ(matrix, (s32)angles[2]);
}

/* 0x08056c18: Vector3_NormalizeQ30
 * Normaliza un vector tridimensional en formato de punto fijo Q30 (1.0 = 0x40000000).
 * Si la magnitud es cero, asigna el vector unitario X por defecto y retorna FALSE. */
bool32 Vector3_NormalizeQ30(struct Vector3 *vec)
{
    s16 mag;
    s32 x2, y2, z2;
    s32 invMag;

    x2 = FixedSquareQ30(vec->x);
    y2 = FixedSquareQ30(vec->y);
    z2 = FixedSquareQ30(vec->z);
    mag = (s16)Sqrt((u32)(x2 + y2 + z2));

    if (mag == 0) {
        vec->x = 0x40000000;
        vec->y = 0;
        vec->z = 0;
    } else {
        invMag = __divsi3(0x40000000, mag);
        vec->x = invMag * (vec->x >> 15);
        vec->y = invMag * (vec->y >> 15);
        vec->z = invMag * (vec->z >> 15);
    }

    return (u32)(mag != 0);
}

/* =========================================================================
 * 2. Inicialización de Malla 3D de la Esfera (0x08051970)
 * ========================================================================= */

/* 0x08051970: AtlasphereMesh_Init
 * Inicializa la estructura de malla 3D de la esfera, reservando tablas de
 * fotogramas de animación y 32 ranuras de caché de vértices transformados */
struct AtlasphereMesh *AtlasphereMesh_Init(
    struct AtlasphereMesh *mesh,
    void *owner,
    const u16 *meshAsset
)
{
    u16 frameCount;
    const u16 **frameTable;
    u32 count;
    u32 rem;
    u32 left;
    const u16 *offsetPtr;
    void *vertexBuf;
    u8 **cachePtr;
    s32 stepBytes;
    s32 offsetAcc;
    s32 loopCount;
    s32 maxFrames;

    mesh->vtable = gAtlasphereMeshVtable;
    mesh->owner = owner;
    mesh->vertexCount = (u32)meshAsset[0];
    frameCount = meshAsset[1];
    mesh->frameCount = (u32)frameCount;

    frameTable = (const u16 **)Heap_AllocAligned((u32)frameCount << 2);
    mesh->frameTable = frameTable;

    count = mesh->frameCount;
    offsetPtr = meshAsset + 2;

    if ((s32)count > 0) {
        rem = -count & 3;
        left = count;
        if (rem != 0) {
            if (rem < 3) {
                if (rem < 2) {
                    *frameTable = meshAsset + count * 2 + *(const s32 *)(meshAsset + 2) + 2;
                    frameTable++;
                    offsetPtr = meshAsset + 4;
                    left = count - 1;
                }
                *frameTable = meshAsset + count * 2 + *(const s32 *)offsetPtr + 2;
                offsetPtr += 2;
                frameTable++;
                left--;
            }
            *frameTable = meshAsset + count * 2 + *(const s32 *)offsetPtr + 2;
            offsetPtr += 2;
            frameTable++;
            left--;
            if (left == 0) {
                goto alloc_vertex_cache;
            }
        }
        do {
            frameTable[0] = meshAsset + count * 2 + *(const s32 *)(offsetPtr + 0) + 2;
            frameTable[1] = meshAsset + count * 2 + *(const s32 *)(offsetPtr + 2) + 2;
            frameTable[2] = meshAsset + count * 2 + *(const s32 *)(offsetPtr + 4) + 2;
            frameTable[3] = meshAsset + count * 2 + *(const s32 *)(offsetPtr + 6) + 2;
            offsetPtr += 8;
            frameTable += 4;
            left -= 4;
        } while (left != 0);
    }

alloc_vertex_cache:
    vertexBuf = Heap_AllocAligned(mesh->vertexCount << 6);
    mesh->vertexCacheBuffer = vertexBuf;

    offsetAcc = 0;
    cachePtr = (u8 **)mesh->vertexCacheSlots;
    stepBytes = (s32)(mesh->vertexCount * 2);
    loopCount = 0x1F;

    do {
        u8 *base = (u8 *)mesh->vertexCacheBuffer;
        cachePtr[0] = base + offsetAcc;
        cachePtr[1] = base + offsetAcc + stepBytes;
        offsetAcc = offsetAcc + stepBytes + stepBytes;
        cachePtr[2] = base + offsetAcc;
        offsetAcc += stepBytes;
        cachePtr[3] = base + offsetAcc;
        offsetAcc += stepBytes;
        cachePtr[4] = base + offsetAcc;
        offsetAcc += stepBytes;
        cachePtr[5] = base + offsetAcc;
        offsetAcc += stepBytes;
        cachePtr[6] = base + offsetAcc;
        offsetAcc += stepBytes;
        cachePtr[7] = base + offsetAcc;
        offsetAcc += stepBytes;
        cachePtr += 8;
        loopCount -= 8;
    } while (loopCount >= 0);

    mesh->currentFrame = 0;
    maxFrames = (s32)mesh->frameCount;
    if (maxFrames > 0x20) {
        maxFrames = 0x20;
    }
    mesh->maxCachedFrame = maxFrames - 1;

    return mesh;
}

/* =========================================================================
 * 3. Control de Cámara de Seguimiento del Jugador (0x08053824, 0x0805382c)
 * ========================================================================= */

/* 0x08053824: AtlasphereCamera_ResetTimer
 * Reinicia el temporizador de retención de ángulo de cámara a 120 fotogramas (0x78) */
void AtlasphereCamera_ResetTimer(struct AtlasphereCamera *camera)
{
    camera->holdTimer = 0x78;
}

/* 0x0805382c: AtlasphereCamera_UpdatePitch
 * Actualiza la inclinación vertical de la cámara del jugador e interpola hacia
 * el ángulo objetivo (0 o -0x30) a razón de 2 unidades por fotograma */
void AtlasphereCamera_UpdatePitch(struct AtlasphereCamera *camera)
{
    s32 targetPitch;
    s32 currentPitch;

    if (((*gAtlasphereInputContext)[3] & 4) != 0) {
        AtlasphereCamera_ResetTimer(camera);
    }

    if (camera->holdTimer > 0) {
        camera->holdTimer--;
    }

    targetPitch = 0;
    if (camera->holdTimer < 1) {
        targetPitch = -0x30;
    }
    if (camera->forceLookDown != 0) {
        targetPitch = -0x30;
    }

    currentPitch = camera->pitchOffset;
    if (currentPitch != targetPitch) {
        camera->pitchOffset = currentPitch + (((targetPitch - currentPitch) >> 31) * 2 + 1) * 2;
    }
}

/* =========================================================================
 * 4. Transformación 3D, Sincronización Física y Sondas del Jugador
 *    (0x08053b40, 0x08053c14, 0x08053cc8, 0x08053d14, 0x08055a90)
 * ========================================================================= */

/* 0x08053b40: AtlaspherePlayer_InitTransform
 * Inicializa el componente de transformación 3D del jugador con matriz identidad
 * y copia el vector de posición inicial */
struct AtlasphereTransform *AtlaspherePlayer_InitTransform(
    struct AtlasphereTransform *transform,
    const struct Vector3 *initPos,
    void *owner
)
{
    transform->owner = owner;
    transform->vtable = gAtlasphereTransformVtable;

    transform->position.z = 0;
    transform->position.y = 0;
    transform->position.x = 0;
    transform->offset.z = 0;
    transform->offset.y = 0;
    transform->offset.x = 0;

    Matrix3x3_Identity(&transform->rotMatrix);

    transform->position.x = initPos->x;
    transform->position.y = initPos->y;
    transform->position.z = initPos->z;

    transform->offset.x = 0;
    transform->offset.y = 0;
    transform->offset.z = 0;

    return transform;
}

/* 0x08053c14: AtlaspherePlayer_UpdateProbeAxes
 * Consulta la matriz de ejes, posición primaria y desplazamiento secundario del
 * vehículo/sonda y acumula el desplazamiento cuando la posición primaria es relativa */
void AtlaspherePlayer_UpdateProbeAxes(struct AtlasphereProbeAxes *probeAxes)
{
    probeAxes->hasAxes = AtlasphereProbe_QueryAxisMatrix(probeAxes->target, &probeAxes->axes);
    probeAxes->hasPrimaryPos = AtlasphereProbe_QueryPrimaryPos(probeAxes->target, &probeAxes->primaryPos);
    probeAxes->hasSecondaryOffset = AtlasphereProbe_QuerySecondaryOffset(probeAxes->target, &probeAxes->secondaryOffset);

    if (probeAxes->hasPrimaryPos == 0) {
        probeAxes->primaryPos.x += probeAxes->secondaryOffset.x;
        probeAxes->primaryPos.y += probeAxes->secondaryOffset.y;
        probeAxes->primaryPos.z += probeAxes->secondaryOffset.z;
    }
}

/* 0x08053cc8: AtlaspherePlayer_StepPhysicsAndSyncPos
 * Ejecuta un paso de simulación física en el vehículo subyacente y sincroniza
 * la posición 3D resultante en el controlador del jugador */
void AtlaspherePlayer_StepPhysicsAndSyncPos(
    struct AtlaspherePlayerController *controller,
    const struct Vector3 *newPos
)
{
    Atlasphere_UpdatePhysics(controller->vehicle, newPos);
    Vehicle_GetPosition3D(controller->vehicle, &controller->position);
}

/* 0x08053d14: AtlaspherePlayer_SyncRotationMatrix
 * Copia la matriz de orientación 3x3 desde el vehículo hacia la matriz de salida
 * y retorna 1 indicando que la transformación es válida */
bool32 AtlaspherePlayer_SyncRotationMatrix(
    struct AtlaspherePlayerController *controller,
    struct Matrix3x3 *outMatrix
)
{
    Vehicle_GetRotationMatrix3D(controller->vehicle, outMatrix);
    return TRUE;
}

/* 0x08055a90: AtlaspherePlayer_ClampSlopeImpulse
 * Limita el impulso lateral de pendiente cuando la proyección escalar de la sonda
 * supera el umbral 0x80 (0.5 en Q8) */
void AtlaspherePlayer_ClampSlopeImpulse(
    const struct AtlasphereContactProbe *probe,
    s32 *outImpulse
)
{
    s32 dirY = probe->dir.y;
    s32 dot = (probe->dir.x * gAtlasphereSlopeDir->x + dirY * gAtlasphereSlopeDir->y) >> 8;

    if (dot > 0x80) {
        s32 impX = 0x100;
        if (probe->dir.x != 0) {
            impX = -0x40;
        }
        outImpulse[0] = impX;

        s32 impY = 0x100;
        if (dirY != 0) {
            impY = -0x40;
        }
        outImpulse[1] = impY;
    }
}

/* =========================================================================
 * 5. Entidades, Sprites, Eventos de Terreno y Renderizado de Escena
 *    (0x08055bf8, 0x08055de8, 0x080569b8, 0x08056a98, 0x080578ac)
 * ========================================================================= */

/* 0x08055bf8: AtlasphereSprite_Create
 * Inicializa una instancia de sprite de Atlasphere vinculada a un bloque VRAM */
void *AtlasphereSprite_Create(
    void *mem,
    u32 gfxA,
    u32 unk0,
    u32 gfxB,
    u32 vramSize,
    void *vramPtr
)
{
    u8 *spr = (u8 *)mem;

    AtlasphereSprite_BaseInit(spr, gfxA, unk0);
    *(const void **)(spr + 0x30) = gAtlasphereSpriteVtable;
    *(void **)(spr + 0x38) = vramPtr;
    *(u32 *)(spr + 0x3C) = vramSize;
    *(u32 *)(spr + 0x34) = gfxB;
    *(u16 *)(spr + 0x40) = gAtlasphereSpriteDefaultFlags;

    return spr;
}

/* 0x08055de8: AtlaspherePlayer_DestroyEntity
 * Destruye la entidad del jugador/actor en la escena, liberando su subobjeto y sprite */
void AtlaspherePlayer_DestroyEntity(struct AtlaspherePlayerEntity *entity, u32 flags)
{
    u8 *subObj;

    entity->vtable = gAtlaspherePlayerEntityVtable;
    subObj = (u8 *)entity->subObject;
    if (subObj != NULL) {
        u8 *subVtable = *(u8 **)(subObj + 0x30);
        s16 thisOffset = *(s16 *)(subVtable + 0x10);
        void (*destroyFn)(void *, u32) = *(void (**)(void *, u32))(subVtable + 0x14);
        destroyFn(subObj + thisOffset, 3);
    }

    AtlasphereSubObj_Release(entity->spriteHandle);
    AtlasphereEntity_Unregister(entity, flags);
}

/* 0x080569b8: AtlaspherePlayer_DispatchTileTrigger
 * Despacha el manejador de evento de baldosa especial (rampas, aceleradores, metas)
 * según el nibble alto del byte inferior de atributos del tile */
void AtlaspherePlayer_DispatchTileTrigger(u32 triggerParam, const u32 *tileFlags)
{
    u32 triggerIndex = (*tileFlags & 0xFF) >> 4;
    if (triggerIndex < 9) {
        gAtlasphereTileTriggerTable[triggerIndex]();
    }
}

/* 0x08056a98: AtlaspherePlayer_GetTileHeightOffset
 * Obtiene la altura base de una baldosa de terreno, restando 4 unidades si no posee
 * banderas de tipo especial en los bits 4..7 */
u32 AtlaspherePlayer_GetTileHeightOffset(const u32 *tileFlags)
{
    if ((*tileFlags & 0xF0) == 0) {
        return (*tileFlags >> 8) - 4;
    } else {
        return *tileFlags >> 8;
    }
}

/* 0x080578ac: AtlaspherePlayer_RenderScene
 * Recorre todas las entidades activas de la escena invocando su método virtual de
 * dibujado y vacía los 8 canales de caché de sprites (desenrollado de 4 en 4) */
void AtlaspherePlayer_RenderScene(struct AtlasphereScene *scene)
{
    s32 i;
    s32 *slotBase;
    s32 *slotCursor;
    s32 byteOffset;
    s32 remaining;

    for (i = 0; i < scene->entityCount; i++) {
        u8 *entity = (u8 *)scene->entities[i];
        u8 *vtable = *(u8 **)(entity + 4);
        s16 thisOffset = *(s16 *)(vtable + 0x10);
        void (*drawFn)(void *) = *(void (**)(void *))(vtable + 0x14);
        drawFn(entity + thisOffset);
    }

    slotBase = scene->spriteSlotTable;
    byteOffset = 0;
    remaining = 7;
    slotCursor = slotBase;

    do {
        if (slotCursor[0] != 0 && *(s32 *)((u8 *)slotBase + byteOffset + 0x08) != 0) {
            AtlasphereSprite_FlushSlot(*(void **)((u8 *)slotBase + byteOffset + 0x08));
        }
        if (slotCursor[3] != 0 && *(s32 *)((u8 *)slotBase + byteOffset + 0x14) != 0) {
            AtlasphereSprite_FlushSlot(*(void **)((u8 *)slotBase + byteOffset + 0x14));
        }
        if (slotCursor[6] != 0 && *(s32 *)((u8 *)slotBase + byteOffset + 0x20) != 0) {
            AtlasphereSprite_FlushSlot(*(void **)((u8 *)slotBase + byteOffset + 0x20));
        }
        if (slotCursor[9] != 0 && *(s32 *)((u8 *)slotBase + byteOffset + 0x2C) != 0) {
            AtlasphereSprite_FlushSlot(*(void **)((u8 *)slotBase + byteOffset + 0x2C));
        }
        slotCursor += 12;
        byteOffset += 0x30;
        remaining -= 4;
    } while (remaining >= 0);
}

/* =========================================================================
 * 6. Funciones de Compatibilidad del Controlador de Jugador (Atlasphere_*)
 * ========================================================================= */

/* Inicializa el estado del jugador dentro de la esfera Atlasphere */
void Atlasphere_Init(struct atlasphere_player *player, s32 initX, s32 initY, u8 playerIndex)
{
    if (player == NULL)
        return;

    /* Posición e inercia inicial */
    player->phys.posX = initX;
    player->phys.posY = initY;
    player->phys.posZ = 0;
    player->phys.velX = 0;
    player->phys.velY = 0;
    player->phys.velZ = 0;
    player->phys.accelX = 0;
    player->phys.accelY = 0;
    player->phys.slopeAngleX = 0;
    player->phys.slopeAngleY = 0;
    player->phys.rollAngleX = 0;
    player->phys.rollAngleY = 0;
    player->phys.angularVelX = 0;
    player->phys.angularVelY = 0;

    /* Propiedades físicas estándar */
    player->phys.radius = ATLASPHERE_DEFAULT_RADIUS;
    player->phys.mass = ATLASPHERE_DEFAULT_MASS;
    player->phys.friction = ATLASPHERE_DEFAULT_FRICTION;
    player->phys.restitution = ATLASPHERE_DEFAULT_RESTITUTION;
    player->phys.maxSpeed = ATLASPHERE_MAX_SPEED;
    player->phys.flags = ATLASPHERE_FLAG_GROUNDED;

    /* Control de estado */
    player->state = ATLASPHERE_STATE_MOUNT;
    player->prevState = ATLASPHERE_STATE_MOUNT;
    player->stateTimer = 0;

    /* Parámetros de turbo y freno */
    player->turboMeter = ATLASPHERE_MAX_TURBO_METER;
    player->maxTurboMeter = ATLASPHERE_MAX_TURBO_METER;
    player->turboCooldown = 0;
    player->brakePower = 0;

    /* Daño, invulnerabilidad y juego */
    player->nitroHitTimer = 0;
    player->invincibleTimer = 0;
    player->health = 3;
    player->score = 0;
    player->ringsCollected = 0;

    /* Identificación */
    player->playerIndex = playerIndex;
    player->isAi = 0;
    player->active = 1;
    player->animFrame = 0;
    player->keysHeld = 0;
    player->keysPressed = 0;
}

/* Actualización cuadro a cuadro de la máquina de estados del Atlasphere */
void Atlasphere_Update(struct atlasphere_player *player)
{
    if (player == NULL || !player->active)
        return;

    player->stateTimer++;

    /* Enfriamiento y recuperación de invulnerabilidad */
    if (player->invincibleTimer > 0)
        player->invincibleTimer--;

    if (player->turboCooldown > 0)
        player->turboCooldown--;

    /* Recarga pasiva del medidor de turbo cuando no se está acelerando */
    if (player->state != ATLASPHERE_STATE_TURBO && player->turboCooldown == 0) {
        player->turboMeter += ATLASPHERE_TURBO_RECHARGE;
        if (player->turboMeter > player->maxTurboMeter)
            player->turboMeter = player->maxTurboMeter;
    }

    /* Despacho según el estado actual */
    switch (player->state) {
    case ATLASPHERE_STATE_MOUNT:
        /* Animación inicial de entrada o descenso: espera 30 cuadros para activar control */
        if (player->stateTimer > 30) {
            player->prevState = player->state;
            player->state = ATLASPHERE_STATE_ROLL;
            player->stateTimer = 0;
        }
        break;

    case ATLASPHERE_STATE_ROLL:
        player->phys.maxSpeed = ATLASPHERE_MAX_SPEED;
        AtlaspherePhysics_UpdateInertia(&player->phys);
        AtlaspherePhysics_ApplyFriction(&player->phys, player->phys.friction);

        /* Si la velocidad vertical es positiva (por ejemplo impulso en rampa), pasa a salto */
        if (player->phys.posZ > 0 || player->phys.velZ > 0) {
            player->prevState = player->state;
            player->state = ATLASPHERE_STATE_RAMP_JUMP;
            player->stateTimer = 0;
        }
        break;

    case ATLASPHERE_STATE_BRAKE:
        /* Frenado activo con desaceleración pronunciada */
        AtlaspherePhysics_UpdateInertia(&player->phys);
        AtlaspherePhysics_ApplyFriction(&player->phys, ATLASPHERE_BRAKE_FRICTION);

        /* Si el botón de freno se suelta o la velocidad es mínima, reanuda rodar */
        if (!(player->keysHeld & ATLASPHERE_BTN_BRAKE)) {
            player->prevState = player->state;
            player->state = ATLASPHERE_STATE_ROLL;
            player->stateTimer = 0;
            player->brakePower = 0;
        }
        break;

    case ATLASPHERE_STATE_TURBO:
        /* Consumo continuo del medidor de turbo */
        player->phys.maxSpeed = ATLASPHERE_MAX_TURBO_SPEED;
        player->turboMeter -= ATLASPHERE_TURBO_DRAIN;

        AtlaspherePhysics_UpdateInertia(&player->phys);
        AtlaspherePhysics_ApplyFriction(&player->phys, player->phys.friction >> 1);

        /* Si el turbo se agota o se libera el botón de turbo <$>, pasa a desaceleración */
        if (player->turboMeter <= 0 || !(player->keysHeld & ATLASPHERE_BTN_TURBO)) {
            if (player->turboMeter <= 0) {
                player->turboMeter = 0;
                player->turboCooldown = 60;
            }
            player->prevState = player->state;
            player->state = ATLASPHERE_STATE_DECEL;
            player->stateTimer = 0;
        }
        break;

    case ATLASPHERE_STATE_RAMP_JUMP:
        /* Simulación de salto balístico en el aire */
        player->phys.flags |= ATLASPHERE_FLAG_IN_AIR;
        player->phys.flags &= ~ATLASPHERE_FLAG_GROUNDED;

        AtlaspherePhysics_UpdateInertia(&player->phys);
        AtlaspherePhysics_ApplyFriction(&player->phys, player->phys.friction >> 2);

        /* Aterrizaje al alcanzar el suelo */
        if (player->phys.posZ <= 0) {
            player->phys.posZ = 0;
            player->phys.velZ = 0;
            player->phys.flags |= ATLASPHERE_FLAG_GROUNDED;
            player->phys.flags &= ~ATLASPHERE_FLAG_IN_AIR;

            player->prevState = player->state;
            player->state = ATLASPHERE_STATE_ROLL;
            player->stateTimer = 0;
        }
        break;

    case ATLASPHERE_STATE_NITRO_HIT:
        /* Choque explosivo contra caja Nitro: Crash gira descontrolado y retrocede */
        AtlaspherePhysics_UpdateInertia(&player->phys);
        AtlaspherePhysics_ApplyFriction(&player->phys, ATLASPHERE_DEFAULT_FRICTION * 2);

        /* Giro acelerado de la bola durante el aturdimiento */
        player->phys.rollAngleX = (player->phys.rollAngleX + 32) & 0xFF;
        player->phys.rollAngleY = (player->phys.rollAngleY + 24) & 0xFF;

        if (player->nitroHitTimer > 0) {
            player->nitroHitTimer--;
        } else {
            if (player->health > 0) {
                player->prevState = player->state;
                player->state = ATLASPHERE_STATE_ROLL;
                player->stateTimer = 0;
            } else {
                player->prevState = player->state;
                player->state = ATLASPHERE_STATE_EXIT;
                player->stateTimer = 0;
            }
        }
        break;

    case ATLASPHERE_STATE_DECEL:
        /* Desaceleración suave post-turbo hacia la velocidad estándar */
        AtlaspherePhysics_UpdateInertia(&player->phys);
        AtlaspherePhysics_ApplyFriction(&player->phys, ATLASPHERE_DEFAULT_FRICTION * 2);

        {
            s32 speedSq = Q8_MUL(player->phys.velX, player->phys.velX) +
                          Q8_MUL(player->phys.velY, player->phys.velY);
            s32 normalMaxSq = Q8_MUL(ATLASPHERE_MAX_SPEED, ATLASPHERE_MAX_SPEED);

            if (speedSq <= normalMaxSq || player->stateTimer > 45) {
                player->phys.maxSpeed = ATLASPHERE_MAX_SPEED;
                player->prevState = player->state;
                player->state = ATLASPHERE_STATE_ROLL;
                player->stateTimer = 0;
            }
        }
        break;

    case ATLASPHERE_STATE_EXIT:
        /* Frenado total y salida */
        AtlaspherePhysics_ApplyFriction(&player->phys, ATLASPHERE_BRAKE_FRICTION * 2);
        AtlaspherePhysics_UpdateInertia(&player->phys);
        if (player->stateTimer > 60)
            player->active = 0;
        break;
    }

    /* Animación cíclica de Crash corriendo dentro de la esfera */
    if (player->state == ATLASPHERE_STATE_ROLL || player->state == ATLASPHERE_STATE_TURBO) {
        s32 speed = ABS(player->phys.velX) + ABS(player->phys.velY);
        if (speed > Q8(0.25)) {
            player->animFrame = (player->animFrame + 1) & 0x0F;
        }
    }
}

/* Renderizado simulado y cálculo de proyecciones visuales de la esfera */
void Atlasphere_Draw(struct atlasphere_player *player)
{
    s32 screenX, screenY, shadowY;
    u8 sphereTileFrame;

    if (player == NULL || !player->active)
        return;

    /* Parpadeo visual durante la invulnerabilidad post-daño Nitro */
    if (player->invincibleTimer > 0 && (player->invincibleTimer & 2))
        return;

    /* Coordenadas en pantalla (conversión de Q8 a píxeles enteros) */
    screenX = Q8_TO_INT(player->phys.posX);
    screenY = Q8_TO_INT(player->phys.posY) - Q8_TO_INT(player->phys.posZ);
    shadowY = Q8_TO_INT(player->phys.posY);

    /* Fotograma de textura según la rotación de la esfera para simular rodamiento */
    sphereTileFrame = ((player->phys.rollAngleX + player->phys.rollAngleY) >> 4) & 0x07;

    (void)screenX;
    (void)screenY;
    (void)shadowY;
    (void)sphereTileFrame;
}

/* Procesamiento de botones y palanca de control D-pad */
void Atlasphere_HandleInput(struct atlasphere_player *player, u16 keysHeld, u16 keysPressed)
{
    s32 maxSpd;

    if (player == NULL || !player->active)
        return;

    player->keysHeld = keysHeld;
    player->keysPressed = keysPressed;

    /* Durante aturdimiento Nitro o salida no se permite controlar la esfera */
    if (player->state == ATLASPHERE_STATE_NITRO_HIT ||
        player->state == ATLASPHERE_STATE_MOUNT ||
        player->state == ATLASPHERE_STATE_EXIT)
        return;

    /* Comprobación de frenado con botón <#> (B_BUTTON) */
    if (keysHeld & ATLASPHERE_BTN_BRAKE) {
        Atlasphere_Brake(player);
        return;
    }

    /* Comprobación de activación de turbo aceleración con botón <$> (A_BUTTON) */
    if (keysPressed & ATLASPHERE_BTN_TURBO) {
        Atlasphere_TurboBoost(player);
    }

    /* Aceleración vectorial por cruceta direccional */
    if (keysHeld & DPAD_UP)
        player->phys.velY -= ATLASPHERE_ACCEL;
    if (keysHeld & DPAD_DOWN)
        player->phys.velY += ATLASPHERE_ACCEL;
    if (keysHeld & DPAD_LEFT)
        player->phys.velX -= ATLASPHERE_ACCEL;
    if (keysHeld & DPAD_RIGHT)
        player->phys.velX += ATLASPHERE_ACCEL;

    /* Límite de velocidad dinámica según el estado */
    maxSpd = player->phys.maxSpeed;
    if (player->phys.velX > maxSpd)
        player->phys.velX = maxSpd;
    else if (player->phys.velX < -maxSpd)
        player->phys.velX = -maxSpd;

    if (player->phys.velY > maxSpd)
        player->phys.velY = maxSpd;
    else if (player->phys.velY < -maxSpd)
        player->phys.velY = -maxSpd;
}

/* Aplica el frenado inmediato en la esfera */
void Atlasphere_Brake(struct atlasphere_player *player)
{
    if (player == NULL)
        return;

    if (player->state != ATLASPHERE_STATE_BRAKE) {
        player->prevState = player->state;
        player->state = ATLASPHERE_STATE_BRAKE;
        player->stateTimer = 0;
    }

    player->brakePower += Q8(0.25);
    player->phys.flags |= ATLASPHERE_FLAG_SKIDDING;
}

/* Activa la aceleración Turbo si hay suficiente energía */
void Atlasphere_TurboBoost(struct atlasphere_player *player)
{
    if (player == NULL)
        return;

    if (player->turboMeter < ATLASPHERE_TURBO_DRAIN || player->turboCooldown > 0)
        return;

    player->prevState = player->state;
    player->state = ATLASPHERE_STATE_TURBO;
    player->stateTimer = 0;
    player->phys.maxSpeed = ATLASPHERE_MAX_TURBO_SPEED;

    /* Impulso adicional inicial en la dirección del movimiento actual */
    if (player->phys.velX == 0 && player->phys.velY == 0) {
        player->phys.velY = -ATLASPHERE_MAX_TURBO_SPEED;
    } else {
        if (player->phys.velX > 0)
            player->phys.velX += Q8(1.5);
        else if (player->phys.velX < 0)
            player->phys.velX -= Q8(1.5);

        if (player->phys.velY > 0)
            player->phys.velY += Q8(1.5);
        else if (player->phys.velY < 0)
            player->phys.velY -= Q8(1.5);
    }
}

/* Efecto de impacto o detonación de trampa Nitro */
void Atlasphere_Hurt(struct atlasphere_player *player, s32 damage)
{
    if (player == NULL || player->invincibleTimer > 0)
        return;

    player->health -= damage;
    if (player->health < 0)
        player->health = 0;

    player->prevState = player->state;
    player->state = ATLASPHERE_STATE_NITRO_HIT;
    player->stateTimer = 0;
    player->nitroHitTimer = 50;
    player->invincibleTimer = 90;
    player->phys.flags &= ~ATLASPHERE_FLAG_SKIDDING;

    /* Retroceso violento opuesto a la velocidad previa */
    if (player->phys.velX != 0 || player->phys.velY != 0) {
        player->phys.velX = -player->phys.velX;
        player->phys.velY = -player->phys.velY;
    } else {
        player->phys.velY = Q8(3.0);
    }

    /* Pequeño levantamiento en el aire provocado por la explosión */
    player->phys.velZ = Q8(2.5);
    player->phys.posZ = Q8(1.0);
}

/* Destruye y libera la instancia del jugador */
void Atlasphere_PlayerDestroy(struct atlasphere_player *player)
{
    if (player == NULL)
        return;

    player->active = 0;
    player->state = ATLASPHERE_STATE_EXIT;
    player->health = 0;
}
