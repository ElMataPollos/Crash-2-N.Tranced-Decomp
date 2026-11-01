/*
 * src/engine/sys/link.c
 *
 * Subsistema de Gestión de Cable Link Multijugador y Máquina de Estados
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 * Reconstrucción exacta 1-a-1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x0802ca38 - 0x0802f0a4 (37 funciones)
 */

#include "engine/link.h"
#include "engine/sys/system.h"
#include "engine/gfx/fade.h"

/* =========================================================================
 * Declaraciones Externas de Motores, Submarinos, Cajas y Gráficos
 * ========================================================================= */

extern s32 __divsi3(s32 a, s32 b);
extern s32 FixedMul(s32 a, s32 b);
extern void FrameLimiter_WaitForVBlank(void);
extern void PaletteCache_Reset(void *cache);
extern void VramDmaQueue_Clear(void *queue);
extern void ObjVramCursor_ResetBuffer(void *cursor, u32 flags);
extern void ObjVramCursor_Rewind(void *cursor);
extern void SubmarinePhysics_InitPool(void *pool);
extern void SubmarinePhysics_ResetPool(void);
extern void SubmarinePhysics_ClearGlobalForces(void);
extern void DynSprite_InitGroup(void *group, u32 mode);

extern void NitroSwitch_ResetBuffers(void *ctx);
extern void NitroSwitch_TriggerAllNitros(void *ctx);
extern void FlashStorage_ResetState(void *ctx);
extern u32 CrateNitro_CheckAabbOverlap(void *ctx, void *aabb);
extern void CrateTimeTrial_AddTimeFreeze(void *ctx, s32 freezeTicks);
extern void CrateTimeTrial_AddGaugeValue(void *ctx, s32 value);
extern void FUN_08001c1c(void *a, void *b);
extern u32 BrightnessFade_IsActive(void *ctx, u32 a, u32 b);
extern void FUN_0803678c(void *ctx, u32 a);

/* =========================================================================
 * Punteros y Variables Globales en EWRAM/IWRAM (Mapeadas a DAT_ de Ghidra)
 * ========================================================================= */

extern s32 *DAT_0802ca40;  /* 0x02000f48: gLinkPhase */
extern s32 *DAT_0802caac;  /* 0x02000f50: gLinkDurationTicks */
extern s32 *DAT_0802cac4;  /* 0x02000f54: gLinkDurationFixed */
extern s32 *DAT_0802d320;  /* 0x02000f58: gLinkStateValue */

extern void **DAT_0802d4e8; /* 0x02000f5c: Contexto NitroSwitch */
extern void **DAT_0802d510; /* Contexto NitroSwitch */
extern void **DAT_0802d524; /* Contexto con handler 0x4c */
extern void **DAT_0802d538; /* Contexto FlashStorage */
extern void **DAT_0802d57c; /* Contexto con vtable 0x50 */
extern void **DAT_0802d5b0; /* Contexto CrateNitro */
extern u8  *DAT_0802d5b4;   /* Flag CrateNitro */
extern void **DAT_0802d618; /* Contexto TimeTrial Freeze */
extern void **DAT_0802d62c; /* Contexto TimeTrial Gauge */
extern void **DAT_0802d648; /* Contexto con evento 0x38 */
extern void **DAT_0802d684; /* Callback 0x30 */
extern void **DAT_0802d698; /* Callback 0x44 */
extern void **DAT_0802d6ac; /* Callback 0x40 */
extern void **DAT_0802d6c0; /* Callback 0x3c */
extern void **DAT_0802d6d4; /* Callback 0x2c */
extern void **DAT_0802d6fc; /* Callback 0x24 */

extern void *DAT_0802d790;
extern void *DAT_0802d794;
extern void *DAT_0802d798;
extern void *DAT_0802d79c;
extern void **DAT_0802d7a0;
extern void **DAT_0802d7a4;
extern u8   *DAT_0802d7a8;
extern s32  *DAT_0802d7ac;
extern void **DAT_0802d7b0;
extern void **DAT_0802d7c8;

extern u8   *DAT_0802df50;
extern s32  *DAT_0802df54;
extern u8   *DAT_0802df58;
extern u8   *DAT_0802df68;
extern s32  *DAT_0802df78;

extern u8   *DAT_0802e030;
extern s32  *DAT_0802e034;

extern void **DAT_0802e5c4;
extern u32  *DAT_0802e5c8;
extern s32  *DAT_0802e5cc;
extern s16   DAT_0802e5d0[];
extern void *DAT_0802e5d4[];
extern s32  *DAT_0802e5d8;
extern s32  *DAT_0802e5dc;
extern s32  *DAT_0802e5e0;
extern void *DAT_0802e5e4;
extern u8   *DAT_0802e5e8;
extern u8   *DAT_0802e5ec;
extern s32  *DAT_0802e5f0;

extern u8   *DAT_0802e610;
extern u8   *DAT_0802e614;
extern u16  *DAT_0802e618;
extern u32   DAT_0802e61c;
extern u16  *DAT_0802e6a8;
extern u32   DAT_0802e6ac;
extern s32  *DAT_0802e6b0;
extern s32  *DAT_0802e6b4;
extern s32  *DAT_0802e6b8;
extern s32  *DAT_0802e6bc;
extern s32  *DAT_0802e6c0;
extern s16  *DAT_0802e6c4;

extern s32  *DAT_0802e6f8;
extern s32  *DAT_0802e6fc;
extern s32  *DAT_0802e71c;
extern s32  *DAT_0802e734;
extern s32  *DAT_0802e754;

extern void **DAT_0802e77c;
extern s32  *DAT_0802e7a8;
extern s32  *DAT_0802e7ac;

extern void **DAT_0802e7f4;
extern s32  *DAT_0802e7f8;
extern s32  *DAT_0802e7fc;
extern s32  *DAT_0802e848;
extern s32  *DAT_0802e84c;
extern void **DAT_0802e850;

extern void **DAT_0802e8e4;
extern s32  *DAT_0802e8e8;
extern s32   DAT_0802e8ec[];
extern s32  *DAT_0802e8f0;
extern s32  *DAT_0802e8f4;
extern s32  *DAT_0802e8f8;
extern void **DAT_0802e8fc;
extern void **DAT_0802e900;
extern s32  *DAT_0802e904;

extern void **DAT_0802e948;
extern s32  *DAT_0802e9b8;

extern void **DAT_0802ea68;
extern s32  *DAT_0802ea6c;
extern void **DAT_0802ebc0;
extern s32  *DAT_0802ebc4;
extern void **DAT_0802ed08;
extern s32  *DAT_0802ed50;

extern void **DAT_0802ee98;
extern s32  *DAT_0802ee9c;
extern s32  *DAT_0802eea0;
extern s32  *DAT_0802eef0;
extern void *DAT_0802eef8[];

extern s32  *DAT_0802efe4;
extern s32  *DAT_0802efe8;
extern s32  *DAT_0802eff4;
extern s32  *DAT_0802f0c8;
extern s32  *DAT_0802f0cc;
extern void **DAT_0802f0d0;

/* =========================================================================
 * 1. Link_GetPhase (0x0802ca38)
 * Retorna la fase actual de la sesión de enlace.
 * ========================================================================= */
s32 Link_GetPhase(void)
{
    return *DAT_0802ca40;
}

/* =========================================================================
 * 2. Link_GetDurationTicks (0x0802ca9c)
 * Convierte duración fija 8.8 a fotogramas/ticks a 60Hz.
 * ========================================================================= */
s32 Link_GetDurationTicks(void)
{
    return (*DAT_0802caac * 0x3c) >> 8;
}

/* =========================================================================
 * 3. Link_SetDurationTicks (0x0802cab0)
 * Convierte ticks a formato fijo 8.8 (ticks * 256 / 60).
 * ========================================================================= */
void Link_SetDurationTicks(s32 ticks)
{
    *DAT_0802cac4 = __divsi3(ticks << 8, 0x3c);
}

/* =========================================================================
 * 4. Link_GetStateValue (0x0802d318)
 * Retorna el valor actual del estado de enlace.
 * ========================================================================= */
s32 Link_GetStateValue(void)
{
    return *DAT_0802d320;
}

/* =========================================================================
 * 5. Link_ResetNitroBuffers (0x0802d4d8)
 * Reinicia los búferes de cajas Nitro a través del contexto global.
 * ========================================================================= */
void Link_ResetNitroBuffers(void)
{
    NitroSwitch_ResetBuffers(*DAT_0802d4e8);
}

/* =========================================================================
 * 6. Link_TriggerAllNitros (0x0802d500)
 * Detona todas las cajas Nitro en la sesión multijugador.
 * ========================================================================= */
void Link_TriggerAllNitros(void)
{
    NitroSwitch_TriggerAllNitros(*DAT_0802d510);
}

/* =========================================================================
 * 7. Link_CallContextHandler4C (0x0802d514)
 * Ejecuta el callback en offset 0x4c del contexto activo.
 * ========================================================================= */
void Link_CallContextHandler4C(void)
{
    void (*handler)(void) = *(void (**)(void))((u8 *)*DAT_0802d524 + 0x4c);
    handler();
}

/* =========================================================================
 * 8. Link_ResetFlashStorage (0x0802d528)
 * Reinicia el estado del almacenamiento flash.
 * ========================================================================= */
void Link_ResetFlashStorage(void)
{
    FlashStorage_ResetState(*DAT_0802d538);
}

/* =========================================================================
 * 9. Link_DispatchContextEvent40 (0x0802d55c)
 * Despacha evento de contexto con offset de tabla en +0x50 y entrada en +0x40.
 * ========================================================================= */
s64 Link_DispatchContextEvent40(void *param)
{
    u8 *ctx = (u8 *)*DAT_0802d57c;
    u8 *vtab = *(u8 **)(ctx + 0x50);
    s16 offset = *(s16 *)(vtab + 0x40);
    void (*fn)(void *, void *) = *(void (**)(void *, void *))(vtab + 0x44);

    fn(ctx + offset, param);
    return 0;
}

/* =========================================================================
 * 10. Link_CheckNitroAabbOverlap (0x0802d598)
 * Comprueba solapamiento AABB de Nitro si el flag está activo.
 * ========================================================================= */
u64 Link_CheckNitroAabbOverlap(void *aabb)
{
    if (*DAT_0802d5b4 == 0) {
        return (u64)CrateNitro_CheckAabbOverlap(*DAT_0802d5b0, aabb);
    }
    return 0;
}

/* =========================================================================
 * 11. Link_AddTimeFreeze (0x0802d608)
 * Añade tiempo de congelación en modo contrarreloj multijugador.
 * ========================================================================= */
void Link_AddTimeFreeze(s32 freezeTicks)
{
    CrateTimeTrial_AddTimeFreeze(*DAT_0802d618, freezeTicks);
}

/* =========================================================================
 * 12. Link_AddGaugeValue (0x0802d61c)
 * Incrementa el indicador de medidor en contrarreloj.
 * ========================================================================= */
void Link_AddGaugeValue(s32 value)
{
    CrateTimeTrial_AddGaugeValue(*DAT_0802d62c, value);
}

/* =========================================================================
 * 13. Link_DispatchContextEvent38 (0x0802d630)
 * Despacha evento de contexto con offset en +0x38 y función en +0x3c.
 * ========================================================================= */
void Link_DispatchContextEvent38(void)
{
    u8 *ctx = (u8 *)*DAT_0802d648;
    u8 *vtab = *(u8 **)(ctx + 0x50);
    s16 offset = *(s16 *)(vtab + 0x38);
    void (*fn)(void *) = *(void (**)(void *))(vtab + 0x3c);

    fn(ctx + offset);
}

/* =========================================================================
 * 14. Link_DispatchCallback30 (0x0802d674)
 * Ejecuta el callback en offset 0x30 del contexto.
 * ========================================================================= */
void Link_DispatchCallback30(void)
{
    void (*fn)(void) = *(void (**)(void))((u8 *)*DAT_0802d684 + 0x30);
    fn();
}

/* =========================================================================
 * 15. Link_DispatchCallback44 (0x0802d688)
 * Ejecuta el callback en offset 0x44 del contexto.
 * ========================================================================= */
void Link_DispatchCallback44(void)
{
    void (*fn)(void) = *(void (**)(void))((u8 *)*DAT_0802d698 + 0x44);
    fn();
}

/* =========================================================================
 * 16. Link_DispatchCallback40 (0x0802d69c)
 * Ejecuta el callback en offset 0x40 del contexto.
 * ========================================================================= */
void Link_DispatchCallback40(void)
{
    void (*fn)(void) = *(void (**)(void))((u8 *)*DAT_0802d6ac + 0x40);
    fn();
}

/* =========================================================================
 * 17. Link_DispatchCallback3C (0x0802d6b0)
 * Ejecuta el callback en offset 0x3c del contexto.
 * ========================================================================= */
void Link_DispatchCallback3C(void)
{
    void (*fn)(void) = *(void (**)(void))((u8 *)*DAT_0802d6c0 + 0x3c);
    fn();
}

/* =========================================================================
 * 18. Link_DispatchCallback2C (0x0802d6c4)
 * Ejecuta el callback en offset 0x2c pasando un parámetro.
 * ========================================================================= */
void Link_DispatchCallback2C(void *param)
{
    void (*fn)(void *) = *(void (**)(void *))((u8 *)*DAT_0802d6d4 + 0x2c);
    fn(param);
}

/* =========================================================================
 * 19. Link_DispatchCallback24 (0x0802d6ec)
 * Ejecuta el callback en offset 0x24 pasando un parámetro.
 * ========================================================================= */
void Link_DispatchCallback24(void *param)
{
    void (*fn)(void *) = *(void (**)(void *))((u8 *)*DAT_0802d6fc + 0x24);
    fn(param);
}

/* =========================================================================
 * 20. Link_InitSessionGraphics (0x0802d714)
 * Inicializa descriptores gráficos DMA, colas VRAM y grupos de sprites.
 * ========================================================================= */
void Link_InitSessionGraphics(void)
{
    u16 local_c[2];
    u8 *desc = (u8 *)DAT_0802d790;

    FrameLimiter_WaitForVBlank();

    local_c[0] = 0;
    *(u16 **)desc = local_c;
    *(u32 *)(desc + 4) = 0x05000000;
    *(void **)(desc + 8) = DAT_0802d794;

    *(u16 **)desc = local_c;
    *(u32 *)(desc + 4) = 0x06000000;
    *(void **)(desc + 8) = DAT_0802d798;

    SubmarinePhysics_InitPool(DAT_0802d79c);
    ObjVramCursor_ResetBuffer(*DAT_0802d7a0, 0);
    ObjVramCursor_Rewind(*DAT_0802d7a0);
    VramDmaQueue_Clear(*DAT_0802d7a0);
    SubmarinePhysics_ResetPool();
    SubmarinePhysics_ClearGlobalForces();
    PaletteCache_Reset(*DAT_0802d7a4);

    if (*(s32 *)(DAT_0802d7a8 + *DAT_0802d7ac * 0x34) == 0) {
        DynSprite_InitGroup(*DAT_0802d7b0, 1);
    } else {
        DynSprite_InitGroup(*DAT_0802d7c8, 2);
    }
}

/* =========================================================================
 * 21. Link_SetActiveFlag (0x0802df38)
 * Configura el flag activo correspondiente al slot de jugador.
 * ========================================================================= */
void Link_SetActiveFlag(void)
{
    u8 *dest = DAT_0802df68;
    if (*(s32 *)(DAT_0802df50 + *DAT_0802df54 * 0x34) == 0) {
        dest = DAT_0802df58;
    }
    *dest = 1;
}

/* =========================================================================
 * 22. Link_IncrementCounter (0x0802df6c)
 * Incrementa el contador global de pulsos de enlace.
 * ========================================================================= */
void Link_IncrementCounter(void)
{
    *DAT_0802df78 = *DAT_0802df78 + 1;
}

/* =========================================================================
 * 23. Link_CheckPlayerStatus (0x0802e010)
 * Comprueba si el estado del jugador actual en la tabla es igual a 2.
 * ========================================================================= */
u64 Link_CheckPlayerStatus(void)
{
    return (*(s32 *)(DAT_0802e030 + *DAT_0802e034 * 0x34) == 2);
}

/* =========================================================================
 * 24. Link_UpdatePlayerPositions (0x0802e51c)
 * Actualiza coordenadas de jugadores, aplica multiplicación fija y callbacks.
 * ========================================================================= */
void Link_UpdatePlayerPositions(void)
{
    s32 *player = (s32 *)*DAT_0802e5c4;
    s32 oldPos = player[2];
    s32 mode = player[4];
    u32 counter;
    s32 mulVal;

    Sio_NodeStepAnim((struct SioNode *)player);

    if (mode != 5 && mode != 4 && mode != 3) {
        counter = (*DAT_0802e5c8 + 1) & 0x7f;
        *DAT_0802e5c8 = counter;
        mulVal = DAT_0802e5d0[counter];
        *DAT_0802e5cc = mulVal;
        *DAT_0802e5cc = FixedMul(mulVal, 0xb00);
    }

    {
        void (*stepFn)(void) = (void (*)(void))DAT_0802e5d4[*DAT_0802e5d8];
        stepFn();
    }

    *DAT_0802e5dc += *DAT_0802e5e0;

    player = (s32 *)*DAT_0802e5c4;
    if ((oldPos >> 8) != (player[2] >> 8)) {
        s32 idx = (s32)*(s16 *)(player[4] * 0xc + *player + 2) + (player[2] >> 8);
        void (*cb)(void *, u8) = *(void (**)(void *, u8))(*(s32 *)(player[1] + idx * 4) + 4);
        cb(DAT_0802e5e4, *DAT_0802e5e8);
        *DAT_0802e5ec = 1;
    }

    Sio_SetParam2(*DAT_0802e5f0);
}

/* =========================================================================
 * 25. Link_SyncAffineMatrix (0x0802e5f4)
 * Sincroniza matriz afín de transformación y coordenadas SIO.
 * ========================================================================= */
void Link_SyncAffineMatrix(void)
{
    s32 scale;
    s32 deltaZ;
    s32 sum;
    s32 deltaX;

    if (*DAT_0802e610 != 0) {
        if (*DAT_0802e614 == 0) {
            *DAT_0802e6a8 = (u16)DAT_0802e6ac;
        } else {
            *DAT_0802e618 = (u16)DAT_0802e61c;
        }
        *DAT_0802e610 = 0;
        *DAT_0802e614 ^= 1;
    }

    scale = __divsi3(*DAT_0802e6b0 << 8, 0x5500);
    deltaZ = Sio_GetDeltaZ();
    sum = __divsi3((*DAT_0802e6b4 + *DAT_0802e6b8) * 0x2f00, *DAT_0802e6b0);

    *DAT_0802e6bc = 0x4000 - ((scale * (sum + deltaZ)) >> 8);
    deltaX = Sio_GetDeltaX();
    *DAT_0802e6c0 = 0x4400 - ((scale * deltaX) >> 8);

    DAT_0802e6c4[0] = (s16)scale;
    DAT_0802e6c4[1] = 0;
    DAT_0802e6c4[2] = 0;
    DAT_0802e6c4[3] = (s16)scale;

    Sio_DmaTransferSync();
}

/* =========================================================================
 * 26. Link_StepVelocityDamping (0x0802e6c8)
 * Amortigua la velocidad hacia los límites permitidos.
 * ========================================================================= */
void Link_StepVelocityDamping(s32 step, s32 maxVel)
{
    s32 delta = Link_GetTimeDelta();
    s32 threshold = (*DAT_0802e6f8 == 0) ? 0xc00 : 0x300;

    if (delta < -threshold) {
        s32 val = *DAT_0802e6fc + step;
        if (val > maxVel) {
            val = maxVel;
        }
        *DAT_0802e6fc = val;
        *DAT_0802e6f8 = 1;
    } else if (delta > threshold) {
        s32 val = *DAT_0802e71c - step;
        if (val < -maxVel) {
            val = -maxVel;
        }
        *DAT_0802e71c = val;
        *DAT_0802e6f8 = 1;
    } else {
        s32 val = *DAT_0802e734;
        if (val < 0) {
            val += step;
            if (val > 0) val = 0;
        } else {
            val -= step;
            if (val < 0) val = 0;
        }
        *DAT_0802e734 = val;
        *DAT_0802e754 = 0;
    }
}

/* =========================================================================
 * 27. Link_StateInit (0x0802e758)
 * Estado 0: Inicialización de cámara y parámetros de sesión.
 * ========================================================================= */
void Link_StateInit(void)
{
    u8 *player = (u8 *)*DAT_0802e77c;
    s32 diff;

    if (player[0xe] != 0) {
        s32 mode = *(s32 *)(player + 0x10);
        if (mode == 2 || mode == 6) {
            Sio_NodeResetAnim((struct SioNode *)player, 1);
        } else {
            Sio_NodeResetAnim((struct SioNode *)*DAT_0802e77c, 0);
        }
    }

    diff = (Link_GetPhase() << 8) - *DAT_0802e7ac;
    if (diff > 0x14000) {
        diff = 0x14000;
    } else if (diff < 0x5a00) {
        diff = 0x5a00;
    }
    *DAT_0802e7a8 = diff;
    *DAT_0802e7ac = (Link_GetPhase() << 8) - diff;
}

/* =========================================================================
 * 28. Link_StateWaitConnect (0x0802e7c8)
 * Estado 1: Espera de enlace y sincronización de fotogramas.
 * ========================================================================= */
void Link_StateWaitConnect(void)
{
    u8 *player = (u8 *)*DAT_0802e7f4;
    u8 active = player[0xe];
    s32 diff;

    Link_StepVelocityDamping(0x18, 0x280);

    if (Link_GetDurationTicks() == 0x1e) {
        *DAT_0802e7f8 = (Link_GetPhase() << 8) - *DAT_0802e7fc;
    } else {
        *DAT_0802e848 += 0x80;
    }

    if (active != 0) {
        if (*DAT_0802e84c > 0x13600) {
            Link_CheckPhaseTransition();
        }
        Sio_NodeResetAnim((struct SioNode *)*DAT_0802e850, 2);
    }

    diff = (Link_GetPhase() << 8) - *DAT_0802e848;
    if (diff > 0x14000) {
        diff = 0x14000;
    } else if (diff < 0x5a00) {
        diff = 0x5a00;
    }
    *DAT_0802e84c = diff;
    *DAT_0802e848 = (Link_GetPhase() << 8) - diff;
}

/* =========================================================================
 * 29. Link_StateSyncPlayers (0x0802e86c)
 * Estado 2: Sincronización de participantes con límite de tiempo.
 * ========================================================================= */
void Link_StateSyncPlayers(void)
{
    u8 *player = (u8 *)*DAT_0802e8e4;
    u8 active = player[0xe];
    s32 diff;

    Link_StepVelocityDamping(0x18, 0x280);
    *DAT_0802e8e8 += DAT_0802e8ec[*DAT_0802e8f0 * 4];

    if (active != 0) {
        Sio_NodeResetAnim((struct SioNode *)*DAT_0802e8e4, 2);
    }

    *DAT_0802e8f4 += 1;
    if (*DAT_0802e8f4 > 200) {
        *DAT_0802e8f8 = 1;
        Sio_NodeResetAnim((struct SioNode *)*DAT_0802e8e4, 3);
        FUN_08001c1c(*DAT_0802e8fc, *DAT_0802e900);
    }

    diff = (Link_GetPhase() << 8) - *DAT_0802e8e8;
    if (diff > 0x14000) {
        diff = 0x14000;
    } else if (diff < 0x8700) {
        diff = 0x8700;
    }
    *DAT_0802e904 = diff;
    *DAT_0802e8e8 = (Link_GetPhase() << 8) - diff;
}

/* =========================================================================
 * 30. Link_StateReady (0x0802e920)
 * Estado 3: Cuenta atrás para el inicio del juego.
 * ========================================================================= */
void Link_StateReady(void)
{
    u8 *player = (u8 *)*DAT_0802e948;
    s32 diff;

    if (player[0xe] != 0) {
        s32 mode = *(s32 *)(player + 0x10);
        if (mode >= 0 && mode <= 1) {
            Sio_NodeResetAnim((struct SioNode *)player, 0);
        } else if (mode == 6) {
            Sio_NodeResetAnim((struct SioNode *)player, 2);
        }
    }

    diff = (Link_GetPhase() << 8) - *DAT_0802e9b8;
    if (diff > 0x14000) {
        diff = 0x14000;
    } else if (diff < 0x5a00) {
        diff = 0x5a00;
    }
    *DAT_0802e948 = (void *)diff;
}

/* =========================================================================
 * 31. Link_StateRunning (0x0802ea34)
 * Estado 4: Carrera / partida activa con desvanecimiento de brillo.
 * ========================================================================= */
void Link_StateRunning(void)
{
    u8 *player = (u8 *)*DAT_0802ea68;

    Link_StepVelocityDamping(0x20, 0x400);

    if (player[0xe] != 0) {
        Sio_NodeResetAnim((struct SioNode *)player, 4);
    }

    if (BrightnessFade_IsActive(*DAT_0802ea68, 0, 0x100) == 0) {
        FUN_0803678c(*DAT_0802ea68, 1);
    }
}

/* =========================================================================
 * 32. Link_StateFinish (0x0802eb8c)
 * Estado 5: Llegada a meta y fin de carrera.
 * ========================================================================= */
void Link_StateFinish(void)
{
    u8 *player = (u8 *)*DAT_0802ebc0;

    Link_StepVelocityDamping(0x20, 0x400);

    if (player[0xe] != 0) {
        Sio_NodeResetAnim((struct SioNode *)player, 5);
    }

    if (BrightnessFade_IsActive(*DAT_0802ebc0, 0, 0x100) == 0) {
        FUN_0803678c(*DAT_0802ebc0, 2);
    }
}

/* =========================================================================
 * 33. Link_StateExit (0x0802ece4)
 * Estado 6: Desconexión y salida al menú principal.
 * ========================================================================= */
void Link_StateExit(void)
{
    u8 *player = (u8 *)*DAT_0802ed08;

    Link_StepVelocityDamping(0x18, 0x280);

    if (player[0xe] != 0) {
        Sio_NodeResetAnim((struct SioNode *)player, 6);
    }

    FUN_08001c1c(*DAT_0802ed08, (void *)*DAT_0802ed50);
}

/* =========================================================================
 * 34. Link_UpdateStateMachine (0x0802ee4c)
 * Controlador principal por fotograma de la máquina de estados de enlace.
 * ========================================================================= */
void Link_UpdateStateMachine(void)
{
    s32 state = *DAT_0802ee9c;

    Link_UpdatePlayerPositions();
    Link_SyncAffineMatrix();

    if (state >= 0 && state <= 6) {
        void (*stateFn)(void) = (void (*)(void))DAT_0802eef8[state];
        stateFn();
    }
}

/* =========================================================================
 * 35. Link_GetTimeDelta (0x0802efcc)
 * Calcula la diferencia de tiempo entre el tiempo restante y el jugador.
 * ========================================================================= */
s32 Link_GetTimeDelta(void)
{
    s32 playerTime = *(s32 *)((u8 *)*DAT_0802efe4 + 0x1c);
    return *DAT_0802efe8 - ((playerTime * 0x180) >> 8);
}

/* =========================================================================
 * 36. Link_ResetTimer (0x0802efec)
 * Restablece a cero el temporizador de fotogramas de enlace.
 * ========================================================================= */
void Link_ResetTimer(void)
{
    *DAT_0802eff4 = 0;
}

/* =========================================================================
 * 37. Link_CheckPhaseTransition (0x0802f0a4)
 * Comprueba transición de fase y reinicia animación del nodo.
 * ========================================================================= */
void Link_CheckPhaseTransition(void)
{
    if (*DAT_0802f0c8 == 1) {
        Sio_NodeResetAnim((struct SioNode *)*DAT_0802f0d0, 2);
    }
}
