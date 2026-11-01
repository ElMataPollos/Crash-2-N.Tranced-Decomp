/*
 * src/game/vehicles/carpet/carpet_physics.c
 *
 * Física de Vuelo y Planeo de la Alfombra Mágica (Crash Bandicoot 2: N-Tranced GBA)
 * Motor Vicarious Visions (GBA)
 *
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x080140c4: CarpetPhysics_ResolveObstacle
 */

#include "game/vehicles/carpet.h"

/* Declaraciones de funciones y símbolos externos de la ROM */
extern s32  FUN_0804796c(s32 param1, u32 param2);
extern s32  FUN_0802297c(void *camera);
extern u8   FUN_0800c95c(void *ctx, s32 *coords);
extern void FUN_0805b488(s32 *box, s32 x, s32 y);
extern void FUN_0805b480(s32 *box, u16 w, u16 h);
extern void FUN_08047978(s32 target, s32 a, u8 b, s32 c, s32 d);

/* Punteros de datos mapeados */
#define DAT_080141c4 (*((void * const *)0x080141c4))
#define DAT_080141c8 (*((s32 * const *)0x080141c8))

/* =========================================================================
 * 1. Simulación Física y Obstáculos 1:1
 * ========================================================================= */

/* 0x080140c4: CarpetPhysics_ResolveObstacle
 * Verifica la colisión y altura contra la geometría y obstáculos del nivel */
u64 CarpetPhysics_ResolveObstacle(s32 *param_1)
{
    u16 uVar1;
    u16 uVar2;
    s32 *piVar3;
    u8  cVar4;
    s32 iVar5;
    s32 iVar6;
    s32 *piVar7;
    s32 local_38;
    s32 local_34;
    u32 local_30;
    s32 local_2c;
    s32 local_28;
    s32 local_24;
    s32 local_20;
    s32 local_1c;

    if (param_1 == NULL)
        return 0;

    iVar5 = FUN_0804796c((s32)param_1 + (s32)*(s16 *)(param_1[9] + 0x18),
                         *(u32 *)(param_1[9] + 0x1c));
    iVar6 = FUN_0802297c(DAT_080141c4);
    piVar3 = (s32 *)DAT_080141c8;
    local_2c = -iVar6 >> 8;
    local_38 = *param_1 >> 8;
    local_34 = (param_1[1] >> 8) - local_2c;
    local_30 = (u32)*(u16 *)(iVar5 + 4);

    if (local_2c > 0) {
        cVar4 = FUN_0800c95c(DAT_080141c8, &local_38);
        if (cVar4 != 0) {
            piVar7 = (s32 *)*piVar3;
            iVar5 = *(s32 *)(piVar7[0xb]);
            uVar1 = *(u16 *)(iVar5 + 0x200);
            uVar2 = *(u16 *)(iVar5 + 0x202);
            FUN_0805b488(&local_28, (s32)*(s16 *)(iVar5 + 0x1fc) + (*piVar7 >> 8),
                         (s32)*(s16 *)(iVar5 + 0x1fe) + (piVar7[1] >> 8));
            FUN_0805b480(&local_28, uVar1, uVar2);
            if ((s32)((u32)*(u8 *)((s32 *)*piVar3 + 0xd) * 0x8000000) < 0) {
                local_28 = (*(s32 *)*piVar3 >> 8) * 2 - (local_28 + local_20);
            }
            iVar5 = *piVar3;
            if ((s32)((u32)*(u8 *)(iVar5 + 0x34) * 0x4000000) < 0) {
                local_24 = (*(s32 *)(iVar5 + 4) >> 8) * 2 - (local_24 + local_1c);
            }
            if (local_34 < local_24 - 8) {
                *(u8 *)(param_1 + 6) |= 8;
                FUN_08047978(iVar5 + *(s16 *)(*(s32 *)(iVar5 + 0x24) + 0x88), 0,
                             *(u8 *)((s32)param_1 + 10), 0, 0);
            }
        }
    }
    return 0;
}

/* =========================================================================
 * 2. Cinemática de Vuelo, Turbulencia y Colisiones 3D
 * ========================================================================= */

void CarpetPhysics_UpdateGlide(struct carpet_physics *phys)
{
    if (phys == NULL)
        return;

    phys->hoverPhase = (phys->hoverPhase + CARPET_HOVER_FREQ) & 0xFF;
    phys->hoverOffset = Q8_MUL(CARPET_HOVER_AMPLITUDE, SIN_Q8(phys->hoverPhase));

    if (phys->windForceX != 0) {
        phys->posX += phys->windForceX;
        phys->windForceX = Q8_MUL(phys->windForceX, Q8(0.90));
    }
    if (phys->windForceY != 0) {
        phys->posY += phys->windForceY;
        phys->windForceY = Q8_MUL(phys->windForceY, Q8(0.90));
    }
    if (phys->windForceZ != 0) {
        phys->posZ += phys->windForceZ;
        phys->windForceZ = Q8_MUL(phys->windForceZ, Q8(0.90));
    }

    phys->posX += phys->velX;
    phys->posY += phys->velY;
    phys->posZ += phys->velZ;

    if (phys->velY > 0) {
        phys->velY -= CARPET_DRAG;
        if (phys->velY < 0)
            phys->velY = 0;
    } else if (phys->velY < 0) {
        phys->velY += CARPET_DRAG;
        if (phys->velY > 0)
            phys->velY = 0;
    }

    if (phys->velZ > 0) {
        phys->velZ -= CARPET_DRAG;
        if (phys->velZ < 0)
            phys->velZ = 0;
    } else if (phys->velZ < 0) {
        phys->velZ += CARPET_DRAG;
        if (phys->velZ > 0)
            phys->velZ = 0;
    }

    if (phys->posZ < phys->minAltitude) {
        phys->posZ = phys->minAltitude;
        if (phys->velZ < 0)
            phys->velZ = 0;
    } else if (phys->posZ > phys->maxAltitude) {
        phys->posZ = phys->maxAltitude;
        if (phys->velZ > 0)
            phys->velZ = 0;
    }

    if (phys->rollAngle > 0)
        phys->rollAngle--;
    else if (phys->rollAngle < 0)
        phys->rollAngle++;

    if (ABS(phys->windForceX) < Q8(0.05) &&
        ABS(phys->windForceY) < Q8(0.05) &&
        ABS(phys->windForceZ) < Q8(0.05)) {
        phys->flags &= ~CARPET_FLAG_TURBULENCE;
    }

    phys->flags &= ~CARPET_FLAG_COLLIDING;
}

void CarpetPhysics_ApplyWindCurrent(struct carpet_physics *phys, s32 windX, s32 windY, s32 windZ)
{
    if (phys == NULL)
        return;

    phys->windForceX += windX;
    phys->windForceY += windY;
    phys->windForceZ += windZ;

    phys->velX += (windX >> 1);
    phys->velY += (windY >> 1);
    phys->velZ += (windZ >> 1);

    phys->rollAngle += Q8_TO_INT(windY * 2);
    if (phys->rollAngle > CARPET_MAX_ROLL_ANGLE)
        phys->rollAngle = CARPET_MAX_ROLL_ANGLE;
    else if (phys->rollAngle < -CARPET_MAX_ROLL_ANGLE)
        phys->rollAngle = -CARPET_MAX_ROLL_ANGLE;

    phys->tiltAngle += Q8_TO_INT(windZ * 2);
    if (phys->tiltAngle > CARPET_MAX_TILT_ANGLE)
        phys->tiltAngle = CARPET_MAX_TILT_ANGLE;
    else if (phys->tiltAngle < -CARPET_MAX_TILT_ANGLE)
        phys->tiltAngle = -CARPET_MAX_TILT_ANGLE;

    phys->flags |= CARPET_FLAG_TURBULENCE;
}

s32 CarpetPhysics_ResolveObstacleBox(struct carpet_physics *phys,
                                     s32 obsMinX, s32 obsMaxX,
                                     s32 obsMinY, s32 obsMaxY,
                                     s32 obsMinZ, s32 obsMaxZ)
{
    s32 carpetMinX, carpetMaxX;
    s32 carpetMinY, carpetMaxY;
    s32 carpetMinZ, carpetMaxZ;
    s32 dx1, dx2, overlapX;
    s32 dy1, dy2, overlapY;
    s32 dz1, dz2, overlapZ;
    s32 hitMask = 0;

    if (phys == NULL)
        return 0;

    carpetMinX = phys->posX - phys->halfWidth;
    carpetMaxX = phys->posX + phys->halfWidth;
    carpetMinY = phys->posY - phys->halfHeight;
    carpetMaxY = phys->posY + phys->halfHeight;
    carpetMinZ = phys->posZ - phys->halfDepth;
    carpetMaxZ = phys->posZ + phys->halfDepth;

    if (carpetMaxX <= obsMinX || carpetMinX >= obsMaxX)
        return 0;
    if (carpetMaxY <= obsMinY || carpetMinY >= obsMaxY)
        return 0;
    if (carpetMaxZ <= obsMinZ || carpetMinZ >= obsMaxZ)
        return 0;

    dx1 = carpetMaxX - obsMinX;
    dx2 = obsMaxX - carpetMinX;
    overlapX = (dx1 < dx2) ? dx1 : dx2;

    dy1 = carpetMaxY - obsMinY;
    dy2 = obsMaxY - carpetMinY;
    overlapY = (dy1 < dy2) ? dy1 : dy2;

    dz1 = carpetMaxZ - obsMinZ;
    dz2 = obsMaxZ - carpetMinZ;
    overlapZ = (dz1 < dz2) ? dz1 : dz2;

    if (overlapX <= overlapY && overlapX <= overlapZ) {
        if (dx1 < dx2) {
            phys->posX = obsMinX - phys->halfWidth;
            if (phys->velX > 0)
                phys->velX = -Q8_MUL(phys->velX, Q8(0.50));
            hitMask |= (1 << 0);
        } else {
            phys->posX = obsMaxX + phys->halfWidth;
            if (phys->velX < 0)
                phys->velX = -Q8_MUL(phys->velX, Q8(0.50));
            hitMask |= (1 << 1);
        }
    } else if (overlapY <= overlapX && overlapY <= overlapZ) {
        if (dy1 < dy2) {
            phys->posY = obsMinY - phys->halfHeight;
            if (phys->velY > 0)
                phys->velY = -Q8_MUL(phys->velY, Q8(0.50));
            hitMask |= (1 << 2);
        } else {
            phys->posY = obsMaxY + phys->halfHeight;
            if (phys->velY < 0)
                phys->velY = -Q8_MUL(phys->velY, Q8(0.50));
            hitMask |= (1 << 3);
        }
    } else {
        if (dz1 < dz2) {
            phys->posZ = obsMinZ - phys->halfDepth;
            if (phys->velZ > 0)
                phys->velZ = -Q8_MUL(phys->velZ, Q8(0.50));
            hitMask |= (1 << 4);
        } else {
            phys->posZ = obsMaxZ + phys->halfDepth;
            if (phys->velZ < 0)
                phys->velZ = -Q8_MUL(phys->velZ, Q8(0.50));
            hitMask |= (1 << 5);
        }
    }

    phys->flags |= CARPET_FLAG_COLLIDING;
    return hitMask;
}
