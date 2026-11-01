/*
 * src/game/vehicles/wakeboard/wakeboard_physics.c
 *
 * Física Hidrodinámica y Cinemática de Wakeboard (Río Nilo)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Motor Vicarious Visions (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado de Ghidra.
 *
 * Funciones de la ROM:
 *   - 0x08040d30: WakeboardPhysics_ApproxDistance
 *   - 0x08042d4c: WakeboardPhysics_ResolveBoundary
 *   - 0x08043da8: WakeboardPhysics_ApplyWaterDrag
 *   - 0x08043e0c: WakeboardPhysics_UpdateHydro
 */

#include "game/vehicles/wakeboard.h"
#include "engine/sys/key_input.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* Declaraciones de funciones y símbolos externos de baserom.gba */
extern u16  FUN_0805afd4(u32 val);
extern s32  __divsi3(s32 a, s32 b);
extern s32  Wakeboard_GetLevelEntry(s32 param);
extern u32  FUN_08047970(s32 a, s32 b, u32 c);
extern s32  StepBresenhamLine(s32 a, s32 b, u32 *coords, s32 d);

#define DAT_08042d88 0x08042d88
#define DAT_08043e04 (*((u16 * const *)0x08043e04))
#define DAT_08043e08 ((u8 * const)0x08043e08)
#define DAT_08043ee8 (*((s32 * const *)0x08043ee8))
#define DAT_08043eec 0x08043eec

/* =========================================================================
 * 1. Cálculo de Distancia y Vector Normal 1:1
 * ========================================================================= */

/* 0x08040d30: WakeboardPhysics_ApproxDistance
 * Calcula la aproximación vectorial Euclídea normalizada e integra en los registros físicos */
u32 WakeboardPhysics_ApproxDistance(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    u16 uVar1;
    s32 iVar2;

    *(s32 *)(param_1 + 0x98) = param_2 >> 3;
    *(s32 *)(param_1 + 0x9c) = param_3 >> 3;
    param_4 = param_4 - param_2;
    param_5 = param_5 - param_3;
    uVar1 = FUN_0805afd4(param_4 * param_4 + param_5 * param_5);
    iVar2 = __divsi3(0x400, (s32)uVar1);
    *(s32 *)(param_1 + 0x188) = iVar2 * param_4;
    *(s32 *)(param_1 + 0x18c) = param_5 * iVar2;
    iVar2 = *(s32 *)(param_1 + 0x188);
    *(s32 *)(param_1 + 0x80) = iVar2;
    *(s32 *)(param_1 + 0x68) = iVar2;
    *(u32 *)(param_1 + 0x6c) = 1;
    *(s32 *)(param_1 + 0x70) = iVar2;
    iVar2 = *(s32 *)(param_1 + 0x18c);
    *(s32 *)(param_1 + 0x84) = iVar2;
    *(s32 *)(param_1 + 0x74) = iVar2;
    *(u32 *)(param_1 + 0x78) = 1;
    *(s32 *)(param_1 + 0x7c) = iVar2;
    *(u8 *)(param_1 + 400) = 0;
    *(u8 *)(param_1 + 0x18) = (u8)(*(u8 *)(param_1 + 0x18) | 4);

    return 0;
}

/* =========================================================================
 * 2. Resolución de Límites de Márgenes Fluviales 1:1
 * ========================================================================= */

/* 0x08042d4c: WakeboardPhysics_ResolveBoundary
 * Resuelve límites de contención del río Nilo en el eje horizontal */
u32 WakeboardPhysics_ResolveBoundary(u32 *param_1)
{
    u32 uVar1;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;
    s32 iVar5;
    s32 iVar6;

    iVar6 = *(s32 *)(*(s32 *)param_1);
    uVar4 = param_1[0xc] - (u32)iVar6;
    uVar2 = (u32)((s32)uVar4 >> 0x1f);
    uVar1 = param_1[0xe] - (u32)iVar6;
    uVar3 = (u32)((s32)uVar1 >> 0x1f);
    iVar5 = (s32)param_1[0xe];
    if ((s32)((uVar4 ^ uVar2) - uVar2) < (s32)((uVar1 ^ uVar3) - uVar3)) {
        iVar5 = (s32)param_1[0xc];
    }
    uVar1 = (u32)((s32)(iVar6 - iVar5) >> 0x1f);
    return (u32)((s32)(((iVar6 - iVar5) ^ (s32)uVar1) - (s32)uVar1) <= *(s32 *)DAT_08042d88);
}

/* =========================================================================
 * 3. Entrada de Controles y Resistencia Hidrodinámica 1:1
 * ========================================================================= */

/* 0x08043da8: WakeboardPhysics_ApplyWaterDrag
 * Procesa pulsaciones del teclado/mando y frena la resistencia de avance */
u32 WakeboardPhysics_ApplyWaterDrag(u32 *param_1)
{
    u16 uVar1;
    s32 iVar2;

    KeyInput_Update((u16 *)DAT_08043e04);
    uVar1 = *(u16 *)(DAT_08043e08 + 2);
    if (((uVar1 & 1) != 0) &&
        (iVar2 = Wakeboard_GetLevelEntry((s32)param_1[3]), *(u8 *)(iVar2 + 0x14) != 0)) {
        param_1[6] = 0;
        *param_1 = (u32)param_1[1];
        *(u8 *)((u8 *)param_1 + 0x1d) = 1;
        if (*(u8 *)param_1[1] == 0) {
            *(u8 *)((u8 *)param_1 + 0x14) = 1;
        }
    }
    if (((uVar1 & 8) != 0) &&
        (iVar2 = Wakeboard_GetLevelEntry((s32)param_1[3]), *(u8 *)(iVar2 + 0x14) != 0)) {
        *(u8 *)((u8 *)param_1 + 0x14) = 1;
        *(u8 *)((u8 *)param_1 + 0x15) = 0;
    }
    return 0;
}

/* =========================================================================
 * 4. Actualización de Hidrodinámica y Posición Fluvial 1:1
 * ========================================================================= */

/* 0x08043e0c: WakeboardPhysics_UpdateHydro
 * Actualiza la simulación continua de sustentación sobre el agua y la estela */
u32 WakeboardPhysics_UpdateHydro(s32 *param_1)
{
    u32 uVar1;
    s32 iVar2;
    u8 *pcVar3;
    u32 uVar4;
    u32 local_20[3];

    if (*param_1 != 0) {
        param_1[1] = 0;
        if (param_1[10] == 0) {
            uVar4 = 0x28;
            iVar2 = *(s32 *)(param_1[0xb] + 0x138);
            uVar1 = FUN_08047970(param_1[0xb] + (s32)*(s16 *)(iVar2 + 0x18), *param_1,
                                 *(u32 *)(iVar2 + 0x1c));
            if (uVar1 < 0xf0) {
                iVar2 = *(s32 *)(param_1[0xb] + 0x138);
                iVar2 = (s32)FUN_08047970(param_1[0xb] + (s32)*(s16 *)(iVar2 + 0x18), *param_1,
                                          *(u32 *)(iVar2 + 0x1c));
                uVar4 = (0xf0U - (u32)iVar2) >> 1;
            }
            local_20[1] = 0x50;
            local_20[2] = 0xf0 - uVar4;
            local_20[0] = uVar4;
        } else {
            local_20[0] = 1;
            local_20[1] = 0x7c;
            local_20[2] = 0xe7;
        }
        iVar2 = StepBresenhamLine(*param_1, param_1[0xb], local_20, 0);
        pcVar3 = (u8 *)(*param_1 + iVar2);
        param_1[1] = (s32)pcVar3;
        if (*pcVar3 == '\n') {
            param_1[1] = (s32)(pcVar3 + 1);
        }
        iVar2 = Wakeboard_GetLevelEntry(param_1[3]);
        if ((*(u8 *)(iVar2 + 0x20) != 0) &&
            (iVar2 = param_1[8], param_1[8] = iVar2 + 1, ((iVar2 + 1) & 0x10) != 0)) {
            iVar2 = *DAT_08043ee8;
            *(u32 *)(iVar2 + 0x114) = 0xe7;
            *(u32 *)(iVar2 + 0x118) = 0x97;
            FUN_08047970(iVar2 + *(s16 *)(*(s32 *)(iVar2 + 0x138) + 0x10), DAT_08043eec,
                         *(u32 *)(*(s32 *)(iVar2 + 0x138) + 0x14));
        }
    }
    return 0;
}
