#include "core.h"
#include "engine/util/fixed_math.h"
#include "engine/audio/sound.h"
#include "game/level/level_events.h"

/*
 * interactive_triggers.c - Desencadenadores interactivos, zonas de contacto y restricciones 3D
 * Reconstrucción 1:1 exacta para Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Funciones implementadas (0x0804bf28 - 0x0804d6a8):
 *   - 0x0804bf28: Trigger_CheckTunnelConstraint
 *   - 0x0804d240: Trigger_CheckBossGroundContact
 *   - 0x0804d2c8: Trigger_CheckRadialZone
 *   - 0x0804d30c: Trigger_CheckPolynomialBoundary
 *   - 0x0804d400: Trigger_CheckAABBZone
 *   - 0x0804d42c: Trigger_EvaluateLinearProfile
 *   - 0x0804d478: Trigger_EvaluateDomeHeight
 *   - 0x0804d6a8: Trigger_EvaluateCubicSplineNormal
 */

#define TUNNEL_ANGLE_SCALE      0x0d97
#define TUNNEL_LUT_ANGLE_TABLE  ((const s16 *)0x086cef44)
#define TUNNEL_MAX_ANGLE_MASK   0x03ff
#define TUNNEL_LUT_HEIGHT_TABLE ((const s32 *)0x086cdf40)
#define TUNNEL_ROUND_14         0x3fff
#define TUNNEL_ROUND_16         0xffff

extern void Boss_CheckGroundCollision(s32 x, s32 y, u32 targetId);

/* 0x0804bf28: Comprueba la restricción de túnel cilíndrico para vehículos o personajes */
void Trigger_CheckTunnelConstraint(s32 *pos, s32 progress, s32 unused1, s32 unused2, const struct TunnelTrigger *tunnel)
{
    s32 s, oldX, oldZ, radius, scaledRad, normS, angle, cosVal, sinVal;
    s32 newX, newZ, heightDiff;

    (void)unused1;
    (void)unused2;

    s = progress + tunnel->startOffset;
    if (s < 0 || s >= tunnel->length) {
        return;
    }

    oldX = pos[0];
    oldZ = pos[2];

    radius = (u16)Sqrt(oldX * oldX + oldZ * oldZ);
    scaledRad = (radius * TUNNEL_ANGLE_SCALE) >> 16;
    if (oldX > 0) {
        scaledRad = -scaledRad;
    }

    normS = (s * 1024) / tunnel->length;
    angle = scaledRad + TUNNEL_LUT_ANGLE_TABLE[normS];

    if ((u32)angle <= TUNNEL_MAX_ANGLE_MASK) {
        /* Evalúa rotación angular con tabla trigonométrica en IWRAM */
        IwramThunk_FixedSquare(angle);
        sinVal = *(const s32 *)0x03002cb0; /* o buffer de salida trigonométrica */
        
        newX = ((tunnel->length * (sinVal >> 22)) >> 8) - s;
        pos[0] = newX;

        heightDiff = TUNNEL_LUT_HEIGHT_TABLE[TUNNEL_LUT_ANGLE_TABLE[normS]] -
                     TUNNEL_LUT_HEIGHT_TABLE[TUNNEL_LUT_ANGLE_TABLE[((s + newX) * 1024) / tunnel->length]];
        if (heightDiff < 0) {
            heightDiff += TUNNEL_ROUND_14;
        }

        newZ = (heightDiff >> 14) * tunnel->triggerId;
        if (newZ < 0) {
            newZ += TUNNEL_ROUND_16;
        }
        newZ >>= 16;
        pos[2] = newZ;

        /* Comprueba si la nueva posición cruzó el eje cero o cambió de cuadrante */
        if (newX == 0 || newZ == 0 ||
            ((oldX >> 31) * 2 + 1 != (newX >> 31) * 2 + 1) ||
            ((oldZ >> 31) * 2 + 1 != (newZ >> 31) * 2 + 1)) {
            pos[0] = oldX;
            pos[2] = oldZ;
        }
    }
}

/* 0x0804d240: Verifica colisión con el suelo en el área de combate del jefe */
void Trigger_CheckBossGroundContact(s32 x, s32 y, const struct BossGroundTrigger *trig)
{
    s32 resX = x;
    s32 resY = y;
    u32 dist;
    s32 offset;

    if (trig->type == 1) {
        s32 dx = trig->baseX - trig->scaleX;
        s32 dy = trig->baseY - trig->scaleY;
        resX += IwramThunk_Vector3Transform(resY * dx) + trig->scaleX;
        resY += IwramThunk_Vector3Transform(x * dy) + trig->scaleY;
    } else if (trig->type == 0) {
        dist = (u16)Sqrt(x * x + y * y);
        offset = dist * trig->scaleX;
        if (offset < 0) {
            offset += 0xff;
        }
        resX = trig->baseX + (offset >> 8);
        resY = trig->baseY;
    }

    Boss_CheckGroundCollision(resX, resY, trig->targetId);
}

/* 0x0804d2c8: Desencadenador radial esférico/cilíndrico */
u32 Trigger_CheckRadialZone(s32 x, s32 y, const struct RadialTrigger *trig)
{
    s32 dy = y - trig->centerY;
    s32 dx = x - trig->centerX;
    s32 distSq = dy * dy + dx * dx;
    s32 radSq = trig->radius * trig->radius;

    if (distSq > radSq) {
        return trig->triggerId;
    }
    return 0;
}

/* 0x0804d30c: Desencadenador delimitado por polinomio cúbico y > P(x) */
u32 Trigger_CheckPolynomialBoundary(s32 x, s32 y, const struct PolynomialTrigger *trig)
{
    s32 termA = IwramThunk_Vector3Transform(x * trig->a);
    termA = IwramThunk_Vector3Transform(x * termA);
    termA = IwramThunk_Vector3Transform(x * termA);

    s32 termB = IwramThunk_Vector3Transform(x * trig->b);
    termB = IwramThunk_Vector3Transform(x * termB);

    s32 termC = IwramThunk_Vector3Transform(x * trig->c);

    s32 boundaryY = termA + termB + termC + trig->d;

    if (boundaryY < y) {
        return trig->triggerId;
    }
    return 0;
}

/* 0x0804d400: Desencadenador rectangular AABB en el plano 2D */
u32 Trigger_CheckAABBZone(s32 x, s32 y, const struct AABBTrigger *trig)
{
    if (x < trig->minX || x > trig->maxX || y < trig->minY || y > trig->maxY) {
        return 0;
    }
    return trig->triggerId;
}

/* 0x0804d42c: Evalúa perfil de altura lineal por tramos */
s32 Trigger_EvaluateLinearProfile(s32 x, s32 unused, const struct LinearProfileTrigger *trig)
{
    s32 startX, endX, startH, endH;

    (void)unused;

    if (x < trig->x1) {
        if (x < trig->x0) {
            startX = 0;
            endX = trig->x0;
            startH = 0;
            endH = trig->h2;
        } else {
            startX = trig->x0;
            endX = trig->x1;
            startH = trig->h2;
            endH = trig->h1;
        }
    } else {
        startX = trig->x1;
        endX = 0x3000;
        startH = trig->h1;
        endH = trig->h0;
    }

    if (startX != endX) {
        return startH + ((x - startX) * (endH - startH)) / (endX - startX);
    }

    return startH;
}

/* 0x0804d478: Evalúa vector normal y cota para un domo/cono */
void Trigger_EvaluateDomeHeight(struct Vector3 *outNormal, s32 dx, s32 dy, const struct DomeTrigger *trig)
{
    u32 dist = (u16)Sqrt(dx * dx + dy * dy);
    s32 r = (trig->radius + 0x6000) - dist;
    s32 slope = 0;
    u32 denom;

    if (r >= 0 && r <= trig->maxHeight) {
        denom = (u16)Sqrt((trig->maxHeight * trig->maxHeight - r * r) * 4) >> 5;
        if (denom == 0) {
            denom = 1;
        }
        slope = (-r * 0x10000) / (s32)denom;
    }

    outNormal->x = slope;
    outNormal->y = 0;
    outNormal->z = 0x100000;

    if (r != 0) {
        s32 invSlope = -(outNormal->x / dx);
        outNormal->x = dx * invSlope;
        outNormal->y = dy * invSlope;
    }
}

/* 0x0804d6a8: Evalúa el vector normal de una curva spline cúbica */
void Trigger_EvaluateCubicSplineNormal(struct Vector3 *outNormal, s32 t, s32 unused, const struct CubicSplineTrigger *trig)
{
    s32 term1, term2, num;

    (void)unused;

    outNormal->y = 0;

    term2 = trig->p1 + trig->p2 - 2 * trig->p0;
    term1 = IwramThunk_Vector3Transform(((trig->p0 - trig->p1) - term2) * t);

    term2 = IwramThunk_Vector3Transform(term2 * t);
    term2 = IwramThunk_Vector3Transform(term2 * t);

    num = (trig->p1 + term1 * 2 + term2 * 3) * -0x1000;

    outNormal->x = num / 0x30;
    outNormal->y = 0;
    outNormal->z = 0x100000;
}
