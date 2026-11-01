/*
 * src/game/vehicles/atlasphere/atlasphere_physics.c
 *
 * Simulación de Física e Inercia de Atlasphere (Crash Bandicoot 2: N-Tranced GBA)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x08056e24: Vector3_Magnitude
 *   - 0x08056e64: Vector3_CrossProduct
 *   - 0x08056ec4: Vector3_DotProduct
 *   - 0x08055344: Vehicle_GetPosition3D
 *   - 0x08055358: Vehicle_GetRotationMatrix3D
 *   - 0x080553a8: Vehicle_ApplyTorque
 *   - 0x08054bd4: Vehicle_SetState
 *   - 0x08055460: Atlasphere_Destroy
 *   - 0x080554dc: Atlasphere_StepContactPhysics
 *   - 0x08055610: Atlasphere_ProbeTerrainCollision
 *   - 0x080557e0: Atlasphere_UpdateContactProbe
 *   - 0x08055274: Atlasphere_UpdatePhysics
 *   - 0x08053df4: Atlasphere_ResolveSphereCollision
 *   - 0x08051954: Matrix3x3_Identity
 *   - 0x08055b54: Atlasphere_UpdateHeightMap
 *   - 0x08055b0c: Atlasphere_InitContact
 *   - 0x08055b7c: Atlasphere_FreeProbeOrContact
 */

#include "game/vehicles/atlasphere.h"
#include "engine/util/util.h"
#include "engine/util/fixed_math.h"

/* Declaraciones externas de rutinas del motor / BIOS / sistema */
extern s32 __divsi3(s32 a, s32 b);
extern s32 Terrain_GetHeight(s32 x, s32 y);
extern void Sound_PlaySFX(void *soundCtx, u32 sfxId, u32 volume);

/* Punteros y buffers de estado global mapeados en EWRAM (0x020025xx / 0x02000exx) */
static struct Vector3 sAtlasphereGroundPos = {0, 0, 0};
static s32 sAtlasphereGroundHeight = 0;
static s32 sAtlasphereProbeScale = 0x100;
static s32 sAtlasphereRadiusSq = 0x900;

struct Vector3 * const gAtlasphereContactTarget = &sAtlasphereGroundPos;
const s32 * const gAtlasphereProbeScale = &sAtlasphereProbeScale;
const s32 * const gAtlasphereRadiusSq = &sAtlasphereRadiusSq;
void * const * const gSoundContext = (void * const *)0x02000e6c;

/* =========================================================================
 * 1. Operaciones Matemáticas de Vectores y Matrices 3D (0x08056e24..0x08051954)
 * ========================================================================= */

/* 0x08056e24: Vector3_Magnitude
 * Calcula la magnitud euclidiana 3D usando la llamada BIOS Sqrt (SWI 8) */
s32 Vector3_Magnitude(const struct Vector3 *vec)
{
    s32 x2 = FixedMul(vec->x, vec->x);
    s32 y2 = FixedMul(vec->y, vec->y);
    s32 z2 = FixedMul(vec->z, vec->z);
    u32 sum = (u32)(x2 + y2 + z2);
    u32 root = Sqrt(sum);
    return (s32)((root & 0xFFFF) << 4);
}

/* 0x08056e64: Vector3_CrossProduct
 * Producto vectorial en tres dimensiones: out = a x b */
void Vector3_CrossProduct(struct Vector3 *out, const struct Vector3 *a, const struct Vector3 *b)
{
    out->x = FixedMul(a->y, b->z) - FixedMul(a->z, b->y);
    out->y = FixedMul(-a->x, b->z) + FixedMul(a->z, b->x);
    out->z = FixedMul(a->x, b->y) - FixedMul(a->y, b->x);
}

/* 0x08056ec4: Vector3_DotProduct
 * Producto escalar tridimensional con desplazamiento de bits */
s32 Vector3_DotProduct(const struct Vector3 *a, const struct Vector3 *b, u32 shift)
{
    s32 termX = (a->x * b->x) >> (shift & 0xFF);
    s32 termY = (a->y * b->y) >> (shift & 0xFF);
    s32 termZ = (a->z * b->z) >> (shift & 0xFF);
    return termX + termY + termZ;
}

/* 0x08051954: Matrix3x3_Identity
 * Carga la matriz identidad 3x3 en formato punto fijo Q30 (1.0 = 0x40000000) */
void Matrix3x3_Identity(struct Matrix3x3 *matrix)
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
}

/* =========================================================================
 * 2. Getters, Setters y Manipuladores de Dinámica de Vehículo (0x08055344..)
 * ========================================================================= */

/* 0x08055344: Vehicle_GetPosition3D
 * Copia la posición 3D del vehículo desde el offset 0x1e8 */
void Vehicle_GetPosition3D(const struct AtlasphereVehicle *vehicle, struct Vector3 *outPos)
{
    outPos->x = vehicle->position.x;
    outPos->y = vehicle->position.y;
    outPos->z = vehicle->position.z;
}

/* 0x08055358: Vehicle_GetRotationMatrix3D
 * Copia los 9 coeficientes de orientación de la matriz 3x3 (offset 0x1ac) */
void Vehicle_GetRotationMatrix3D(const struct AtlasphereVehicle *vehicle, struct Matrix3x3 *outMatrix)
{
    outMatrix->m[0][0] = vehicle->rotMatrix.m[0][0];
    outMatrix->m[0][1] = vehicle->rotMatrix.m[0][1];
    outMatrix->m[0][2] = vehicle->rotMatrix.m[0][2];
    outMatrix->m[1][0] = vehicle->rotMatrix.m[1][0];
    outMatrix->m[1][1] = vehicle->rotMatrix.m[1][1];
    outMatrix->m[1][2] = vehicle->rotMatrix.m[1][2];
    outMatrix->m[2][0] = vehicle->rotMatrix.m[2][0];
    outMatrix->m[2][1] = vehicle->rotMatrix.m[2][1];
    outMatrix->m[2][2] = vehicle->rotMatrix.m[2][2];
}

/* 0x080553a8: Vehicle_ApplyTorque
 * Aplica momento de giro: torque = arm x force, acumulado en 0x1a0 */
void Vehicle_ApplyTorque(struct AtlasphereVehicle *vehicle, const struct Vector3 *force, const struct Vector3 *arm)
{
    struct Vector3 torque;
    torque.x = 0;
    torque.y = 0;
    torque.z = 0;
    Vector3_CrossProduct(&torque, arm, force);
    vehicle->angularVelocity.x += torque.x;
    vehicle->angularVelocity.y += torque.y;
    vehicle->angularVelocity.z += torque.z;
}

/* 0x08054bd4: Vehicle_SetState
 * Cambia el estado del vehículo (offset 0x208) y reinicia cinemática en estado 0 */
void Vehicle_SetState(struct AtlasphereVehicle *vehicle, u8 state)
{
    if (state != vehicle->state) {
        if (state == 0) {
            vehicle->angularVelocity.x = 0;
            vehicle->angularVelocity.y = 0;
            vehicle->angularVelocity.z = 0;
            Matrix3x3_Identity(&vehicle->rotMatrix);
            vehicle->linearVelocity.x = 0;
            vehicle->linearVelocity.y = 0;
            vehicle->linearVelocity.z = 0;
            vehicle->linearAccel.x = 0;
            vehicle->linearAccel.y = 0;
            vehicle->linearAccel.z = 0;
            vehicle->prevPosition.x = 0;
            vehicle->prevPosition.y = 0;
            vehicle->prevPosition.z = 0;
        }
        vehicle->state = state;
        vehicle->stateTimer = 0;
    }
}

/* 0x08055b7c: Atlasphere_FreeProbeOrContact
 * Rutina auxiliar de limpieza con bandera bit 0 */
void Atlasphere_FreeProbeOrContact(void *ptr, u32 flags)
{
    if (flags & 1) {
        Free(ptr);
    }
}

/* 0x08055460: Atlasphere_Destroy
 * Libera de atrás hacia adelante las 8 sondas de contacto y la estructura central */
void Atlasphere_Destroy(struct AtlasphereVehicle *vehicle, u32 flags)
{
    if (vehicle != NULL) {
        struct AtlasphereContactProbe *probe = &vehicle->probes[8];
        struct AtlasphereContactProbe *first = &vehicle->probes[0];
        if (first != probe) {
            do {
                probe--;
                Atlasphere_FreeProbeOrContact(probe, 0);
            } while (first != probe);
        }
    }
    Atlasphere_FreeProbeOrContact(&vehicle->contact, 2);
    if (flags & 1) {
        Free(vehicle);
    }
}

/* =========================================================================
 * 3. Sondas y Simulación de Contacto con Terreno (0x080557e0, 0x080554dc..)
 * ========================================================================= */

/* 0x080557e0: Atlasphere_UpdateContactProbe
 * Configura los vectores unitarios (Q8) para cada una de las 8 sondas cardinales
 * y diagonales, y calcula su desplazamiento de radio */
void Atlasphere_UpdateContactProbe(struct AtlasphereContactProbe *probe, u32 probeIndex)
{
    s32 scale;
    struct Vector3 scaled;
    struct Vector3 result;

    probe->probeIndex = probeIndex;
    probe->dir.x = 0;
    probe->dir.y = 0;
    probe->dir.z = 0;

    if (probeIndex < 8) {
        switch (probeIndex) {
        case 0:
            probe->dir.x -= 181;
            probe->dir.y -= 181;
            break;
        case 1:
            probe->dir.x += 181;
            probe->dir.y += 181;
            break;
        case 2:
            probe->dir.x += 181;
            probe->dir.y -= 181;
            break;
        case 3:
            probe->dir.x -= 181;
            probe->dir.y += 181;
            break;
        case 4:
            probe->dir.y += -256;
            break;
        case 5:
            probe->dir.x += -256;
            break;
        case 6:
            probe->dir.x += 256;
            break;
        case 7:
            probe->dir.y += 256;
            break;
        }
    }

    scale = *gAtlasphereProbeScale;
    scaled.x = scale * probe->dir.x;
    scaled.y = scale * probe->dir.y;
    scaled.z = scale * probe->dir.z;

    result.x = scaled.x >> 8;
    result.y = scaled.y >> 8;
    result.z = scaled.z >> 8;

    probe->offset.x = result.x;
    probe->offset.y = result.y;
    probe->offset.z = result.z;
}

/* 0x08055610: Atlasphere_ProbeTerrainCollision
 * Sondea la altura del terreno en 4 puntos perimetrales y calcula la normal media */
bool32 Atlasphere_ProbeTerrainCollision(struct Vector3 *center, struct Vector3 *outNormal, struct Vector3 *pos, s32 sampleDist)
{
    s32 minX, minY, maxX, maxY;
    struct Vector3 corners[4];
    struct Vector3 deltaTarget;
    s32 baseDistSq;
    s32 hitCount = 0;
    s32 i;
    static const s32 sReciprocalQ8[8] = { 0, 256, 128, 85, 64, 51, 42, 36 };

    minX = pos->x - sampleDist / 2;
    minY = pos->y - sampleDist / 2;
    maxX = minX + sampleDist;
    maxY = minY + sampleDist;

    corners[0].x = minX;
    corners[0].y = minY;
    corners[0].z = Terrain_GetHeight(minX, minY);

    corners[1].x = minX;
    corners[1].y = maxY;
    corners[1].z = Terrain_GetHeight(minX, maxY);

    corners[2].x = maxX;
    corners[2].y = maxY;
    corners[2].z = Terrain_GetHeight(maxX, maxY);

    corners[3].x = maxX;
    corners[3].y = minY;
    corners[3].z = Terrain_GetHeight(maxX, minY);

    deltaTarget.x = pos->x - gAtlasphereContactTarget->x;
    deltaTarget.y = pos->y - gAtlasphereContactTarget->y;
    deltaTarget.z = pos->z - gAtlasphereContactTarget->z;
    baseDistSq = ((deltaTarget.x * deltaTarget.x + deltaTarget.y * deltaTarget.y + deltaTarget.z * deltaTarget.z) >> 8) - *gAtlasphereRadiusSq;

    outNormal->x = 0;
    outNormal->y = 0;
    outNormal->z = 0;

    for (i = 0; i < 4; i++) {
        u32 dz = (u32)(corners[i].z - pos->z);
        if ((s32)((dz ^ ((s32)dz >> 31)) - ((s32)dz >> 31)) < 0x1001) {
            struct Vector3 diff;
            s32 cornerDistSq;
            diff.x = corners[i].x - gAtlasphereContactTarget->x;
            diff.y = corners[i].y - gAtlasphereContactTarget->y;
            diff.z = corners[i].z - gAtlasphereContactTarget->z;
            cornerDistSq = ((diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) >> 8) - *gAtlasphereRadiusSq;
            if (cornerDistSq < baseDistSq) {
                hitCount++;
                outNormal->x += (corners[i].x - pos->x);
                outNormal->y += (corners[i].y - pos->y);
            }
        }
    }

    if (hitCount != 0) {
        s32 inv = sReciprocalQ8[hitCount];
        outNormal->x = (inv * outNormal->x) >> 8;
        outNormal->y = (inv * outNormal->y) >> 8;
    }

    return hitCount != 0;
}

/* 0x080554dc: Atlasphere_StepContactPhysics
 * Simula el paso iterativo de estabilización y contacto de la esfera con la pendiente */
void Atlasphere_StepContactPhysics(struct Vector3 *contactPos, struct Vector3 *outDelta)
{
    bool keepGoing;
    s32 hit;
    struct Vector3 delta;
    struct Vector3 prevDelta;
    struct Vector3 negPrevDelta;
    struct Vector3 diff;
    u32 diffX, diffY;

    delta.x = 0;
    delta.y = 0;
    delta.z = 0;
    prevDelta.x = 0;
    prevDelta.y = 0;
    prevDelta.z = 0;

    if (gAtlasphereContactTarget->z < contactPos->z) {
        *contactPos = *gAtlasphereContactTarget;
    }

    do {
        contactPos->x += delta.x;
        contactPos->y += delta.y;
        contactPos->z = Terrain_GetHeight(contactPos->x, contactPos->y);

        prevDelta = delta;
        hit = Atlasphere_ProbeTerrainCollision(contactPos, &delta, contactPos, 0x200);
        if (!hit)
            break;

        negPrevDelta.x = -prevDelta.x;
        negPrevDelta.y = -prevDelta.y;
        negPrevDelta.z = -prevDelta.z;

        keepGoing = (delta.x != negPrevDelta.x || delta.y != negPrevDelta.y || delta.z != negPrevDelta.z);
    } while (keepGoing);

    diffX = (u32)(gAtlasphereContactTarget->x - contactPos->x);
    if ((s32)((diffX ^ ((s32)diffX >> 31)) - ((s32)diffX >> 31)) < 0x200) {
        contactPos->x = gAtlasphereContactTarget->x;
    }
    diffY = (u32)(gAtlasphereContactTarget->y - contactPos->y);
    if ((s32)((diffY ^ ((s32)diffY >> 31)) - ((s32)diffY >> 31)) < 0x200) {
        contactPos->y = gAtlasphereContactTarget->y;
    }

    *outDelta = *contactPos;

    diff.x = gAtlasphereContactTarget->x - contactPos->x;
    diff.y = gAtlasphereContactTarget->y - contactPos->y;
    diff.z = gAtlasphereContactTarget->z - contactPos->z;

    Vector3_Magnitude(&diff);
}

/* 0x08055b54: Atlasphere_UpdateHeightMap
 * Registra posición de apoyo en el mapa de elevación del terreno */
void Atlasphere_UpdateHeightMap(const struct Vector3 *pos)
{
    sAtlasphereGroundPos.x = pos->x;
    sAtlasphereGroundPos.y = pos->y;
    sAtlasphereGroundPos.z = pos->z;
    sAtlasphereGroundHeight = Terrain_GetHeight(pos->x, pos->y);
}

/* 0x08055b0c: Atlasphere_InitContact
 * Inicializa el vector de contacto con la última posición de terreno */
void Atlasphere_InitContact(struct Vector3 *contact)
{
    contact->x = sAtlasphereGroundPos.x;
    contact->y = sAtlasphereGroundPos.y;
    contact->z = sAtlasphereGroundPos.z;
}

/* 0x08055274: Atlasphere_UpdatePhysics
 * Ciclo principal de actualización física del Atlasphere:
 * Posicionamiento, paso de contacto, elevación por diámetro y actualización de las 8 sondas */
void Atlasphere_UpdatePhysics(struct AtlasphereVehicle *vehicle, const struct Vector3 *newPos)
{
    struct Vector3 contactDelta;

    vehicle->position.x = newPos->x;
    vehicle->position.y = newPos->y;
    vehicle->position.z = newPos->z;

    Atlasphere_UpdateHeightMap(&vehicle->position);
    Atlasphere_InitContact(&vehicle->contact);

    contactDelta.x = 0;
    contactDelta.y = 0;
    contactDelta.z = 0;

    Atlasphere_StepContactPhysics(&vehicle->contact, &contactDelta);

    vehicle->position.z = contactDelta.z + vehicle->radius * 2;

    Atlasphere_UpdateContactProbe(&vehicle->probes[0], 0);
    Atlasphere_UpdateContactProbe(&vehicle->probes[1], 1);
    Atlasphere_UpdateContactProbe(&vehicle->probes[2], 2);
    Atlasphere_UpdateContactProbe(&vehicle->probes[3], 3);
    Atlasphere_UpdateContactProbe(&vehicle->probes[4], 4);
    Atlasphere_UpdateContactProbe(&vehicle->probes[5], 5);
    Atlasphere_UpdateContactProbe(&vehicle->probes[6], 6);
    Atlasphere_UpdateContactProbe(&vehicle->probes[7], 7);

    Vehicle_SetState(vehicle, 0);
    Vehicle_SetState(vehicle, 2);
}

/* =========================================================================
 * 4. Resolución de Colisiones de Esfera a Esfera (0x08053df4)
 * ========================================================================= */

/* 0x08053df4: Atlasphere_ResolveSphereCollision
 * Colisión elástica precisa entre dos esferas con cálculo de impulso y separación */
void Atlasphere_ResolveSphereCollision(
    struct Vector3 *outImpulse1, struct Vector3 *outSep1,
    struct Vector3 *outImpulse2, struct Vector3 *outSep2,
    struct Vector3 *deltaPos,
    const struct Vector3 *vel1, const struct Vector3 *vel2,
    s32 mass1, s32 mass2,
    s32 radius1, s32 radius2
)
{
    s32 dist;
    struct Vector3 normal;
    s32 v1Dot, v2Dot;
    s32 impulseTotal;
    s32 impulse1, impulse2;
    s32 overlap;

    Sound_PlaySFX(*gSoundContext, 0x1F, 0x100);

    dist = Vector3_Magnitude(deltaPos);

    normal.x = __divsi3(deltaPos->x << 12, dist);
    normal.y = __divsi3(deltaPos->y << 12, dist);
    normal.z = __divsi3(deltaPos->z << 12, dist);

    v1Dot = Vector3_DotProduct(&normal, vel1, 12);
    v2Dot = Vector3_DotProduct(&normal, vel2, 12);

    impulseTotal = __divsi3(
        ((mass2 * mass1) >> 8) * (((v2Dot - v1Dot) * 256) >> 8),
        mass1 + mass2
    );

    impulse1 = __divsi3(impulseTotal * 256, mass1);
    outImpulse1->x = (impulse1 * normal.x) >> 12;
    outImpulse1->y = (impulse1 * normal.y) >> 12;
    outImpulse1->z = (impulse1 * normal.z) >> 12;

    impulse2 = __divsi3(impulseTotal * 256, mass2);
    outImpulse2->x = (impulse2 * -normal.x) >> 12;
    outImpulse2->y = (impulse2 * -normal.y) >> 12;
    outImpulse2->z = (impulse2 * -normal.z) >> 12;

    overlap = (radius1 + radius2) - dist;
    if (overlap < 1) {
        outSep1->x = 0;
        outSep1->y = 0;
        outSep1->z = 0;
        outSep2->x = 0;
        outSep2->y = 0;
        outSep2->z = 0;
    } else {
        overlap >>= 2;
        outSep1->x = (overlap * -normal.x) >> 12;
        outSep1->y = (overlap * -normal.y) >> 12;
        outSep1->z = (overlap * -normal.z) >> 12;

        outSep2->x = (overlap * normal.x) >> 12;
        outSep2->y = (overlap * normal.y) >> 12;
        outSep2->z = (overlap * normal.z) >> 12;
    }
}

/* =========================================================================
 * 5. Funciones de Simulación Auxiliares para Compatibilidad de Jugador / Arena
 * ========================================================================= */

void AtlaspherePhysics_UpdateInertia(struct atlasphere_physics *phys)
{
    if (phys == NULL)
        return;

    phys->posX += phys->velX;
    phys->posY += phys->velY;
    phys->posZ += phys->velZ;

    if (phys->posZ > 0 || phys->velZ > 0) {
        phys->velZ -= ATLASPHERE_GRAVITY;
        if (phys->posZ < 0) {
            phys->posZ = 0;
            phys->velZ = 0;
        }
    }

    phys->angularVelY = Q8_TO_INT(phys->velX);
    phys->angularVelX = Q8_TO_INT(phys->velY);

    phys->rollAngleX = (phys->rollAngleX + phys->angularVelX) & 0xFF;
    phys->rollAngleY = (phys->rollAngleY + phys->angularVelY) & 0xFF;
}

void AtlaspherePhysics_ApplySlopeForce(struct atlasphere_physics *phys, s32 slopeGradX, s32 slopeGradY)
{
    s32 forceX, forceY;

    if (phys == NULL)
        return;

    phys->slopeAngleX = slopeGradX;
    phys->slopeAngleY = slopeGradY;

    forceX = Q8_MUL(slopeGradX, ATLASPHERE_SLOPE_FACTOR);
    forceY = Q8_MUL(slopeGradY, ATLASPHERE_SLOPE_FACTOR);

    phys->velX += forceX;
    phys->velY += forceY;
}

s32 AtlaspherePhysics_ResolveCollision(struct atlasphere_physics *phys, s32 wallMinX, s32 wallMaxX, s32 wallMinY, s32 wallMaxY)
{
    s32 hitMask = 0;

    if (phys == NULL)
        return 0;

    if (phys->posX - phys->radius < wallMinX) {
        phys->posX = wallMinX + phys->radius;
        AtlaspherePhysics_CalculateBounce(phys, INT_TO_Q8(1), 0, phys->restitution);
        hitMask |= 1;
    } else if (phys->posX + phys->radius > wallMaxX) {
        phys->posX = wallMaxX - phys->radius;
        AtlaspherePhysics_CalculateBounce(phys, -INT_TO_Q8(1), 0, phys->restitution);
        hitMask |= 2;
    }

    if (phys->posY - phys->radius < wallMinY) {
        phys->posY = wallMinY + phys->radius;
        AtlaspherePhysics_CalculateBounce(phys, 0, INT_TO_Q8(1), phys->restitution);
        hitMask |= 4;
    } else if (phys->posY + phys->radius > wallMaxY) {
        phys->posY = wallMaxY - phys->radius;
        AtlaspherePhysics_CalculateBounce(phys, 0, -INT_TO_Q8(1), phys->restitution);
        hitMask |= 8;
    }

    return hitMask;
}

void AtlaspherePhysics_CalculateBounce(struct atlasphere_physics *phys, s32 normalX, s32 normalY, s32 bounciness)
{
    s32 dot, impulse;

    if (phys == NULL)
        return;

    dot = Q8_MUL(phys->velX, normalX) + Q8_MUL(phys->velY, normalY);

    if (dot < 0) {
        impulse = Q8_MUL(INT_TO_Q8(1) + bounciness, dot);
        phys->velX -= Q8_MUL(impulse, normalX);
        phys->velY -= Q8_MUL(impulse, normalY);
        phys->flags |= ATLASPHERE_FLAG_BOUNCING;
    }
}

void AtlaspherePhysics_ApplyFriction(struct atlasphere_physics *phys, s32 surfaceFriction)
{
    if (phys == NULL || surfaceFriction <= 0)
        return;

    if (phys->velX > 0) {
        phys->velX -= surfaceFriction;
        if (phys->velX < 0)
            phys->velX = 0;
    } else if (phys->velX < 0) {
        phys->velX += surfaceFriction;
        if (phys->velX > 0)
            phys->velX = 0;
    }

    if (phys->velY > 0) {
        phys->velY -= surfaceFriction;
        if (phys->velY < 0)
            phys->velY = 0;
    } else if (phys->velY < 0) {
        phys->velY += surfaceFriction;
        if (phys->velY > 0)
            phys->velY = 0;
    }

    if (ABS(phys->velX) < Q8(0.20) && ABS(phys->velY) < Q8(0.20)) {
        phys->flags &= ~ATLASPHERE_FLAG_BOUNCING;
    }
}
