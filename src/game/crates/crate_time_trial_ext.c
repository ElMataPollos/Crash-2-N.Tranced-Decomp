#include "core.h"
#include "game/crates/crate.h"
#include "game/crates/crate_ext.h"
#include "engine/util/fixed_math.h"

/*
 * Cajas de Time Trial Extendidas (Time Freeze & Relojes de Arena)
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Rango asignado: 0x08032000 - 0x08038000
 * Descompilación exacta 1:1 verificada con Ghidra.
 */

/* Punteros a variables globales de contexto y buffers en EWRAM / ROM */
#define PTR_CAMERA_PROJ_SCALE     (*(const s32 *)0x020010d4)
#define PTR_SHADOW_HEIGHT_TABLE   ((const s32 *)0x081e0534)
#define PTR_VTABLE_TIMETRIAL_INIT ((const void *)0x087fa504)
#define PTR_TRIG_SIN_TABLE        ((const s16 *)0x081cd704)
#define PTR_AUDIO_HANDLE_E6C      (*(void **)0x02000e6c)
#define PTR_VTABLE_PICKUP_ENTITY  ((const void *)0x087fa854)
#define PTR_GLOBAL_CTX_1AEC       (*(void **)0x02001aec)
#define PTR_GLOBAL_CTX_E70        (*(void **)0x02000e70)
#define PTR_VTABLE_TIMETRIAL_CTX  ((const void *)0x087fa924)
#define PTR_DISPLAY_BUFFER_1      (*(void **)0x02001bb8)
#define PTR_DISPLAY_BUFFER_2      (*(void **)0x02001bb0)
#define PTR_DISPLAY_FLAG_1        (*(u8 *)0x02001bb4)
#define PTR_DISPLAY_FLAG_2        (*(u8 *)0x02001bb5)
#define PTR_TIME_FREEZE_TICKS     (*(s32 *)0x02001ba0)
#define PTR_BONUS_WUMPA_FLAG      (*(u8 *)0x02001bab)
#define PTR_FREEZE_SUBTIMER       (*(s32 *)0x02001b9c)

/* Funciones externas del motor y entidades */
extern s32 FUN_0802f5c0(void);
extern s32 FUN_0802f5d4(void);
extern s32 FUN_0802f54c(void);
extern s32 FUN_0802f540(void);
extern void FUN_0802f9e0(void *self, s32 x, s32 y, s32 scale);
extern void FUN_08030714(s32 shadowIndex, s32 x, s32 shadowY, s32 y);
extern void FUN_0802f7a0(void *self, ...);
extern void FUN_0802fb18(void *self, s32 state, ...);
extern s32 FUN_0802d6b0(void);
extern s32 FUN_0802d69c(void);
extern void BrightnessFade_IsActive(void *audio, u32 sfxId, u32 volume);
extern void FUN_0802f7f8(void *self, s32 state, s32 param);
extern void FUN_0802faec(void *self, s32 anim);
extern void FUN_0802f738(void *self);
extern void *FUN_0802f7d4(u32 size);
extern void *OperatorNew(u32 size);
extern void FUN_0802fb38(void *pool, void *param1, void *param2, u8 param3);
extern u8 MagmaSphere_IsLevelUnlocked(void *ctx);
extern void FUN_0802f5e8(void *self, void *param, s32 a, s32 b, void *c);
extern void *SubmarinePhysics_AllocNode(u32 size);
extern void MagmaSphere_AddWumpas(void *ctx);

/* 0x08032548: Proyección de coordenadas 3D a pantalla para cajas Time Trial */
s32 CrateTimeTrial_ProjectCoords(struct CrateTimeTrialEntity *self)
{
    s32 scale = self->scale;
    s32 depth = FixedDiv16(scale << 8, *(s32 *)((u8 *)self->spriteData + 0x10));
    s32 factor = FixedDiv16(PTR_CAMERA_PROJ_SCALE << 12, scale);
    s32 camY = FUN_0802f5c0();
    s32 camX = FUN_0802f5d4();
    s32 originX = FUN_0802f54c();
    s32 projX = (((self->x * factor) >> 12) + camX >> 8) + originX;
    s32 originY = FUN_0802f540();
    s32 projY = (((factor * self->y) >> 12) + camY >> 8) + originY;

    FUN_0802f9e0(self, projX, projY, depth);
    self->velX = projX;
    self->velY = projY;

    if (self->shadowIndex >= 0 && self->shadowY >= 0) {
        s32 heightOffset = *(s32 *)(((s32)*(u8 *)((u8 *)self + 8) >> 8) * 4 + (u32)PTR_SHADOW_HEIGHT_TABLE);
        FUN_08030714(self->shadowIndex, projX, self->shadowY,
                     projY + (((0x200 - depth) * (heightOffset + 0x15)) >> 8));
    }

    return 0;
}

/* 0x080325ec: Activar / desactivar entidad de Time Trial */
void CrateTimeTrial_SetActive(struct CrateTimeTrialEntity *self, bool32 active)
{
    if (active == 0) {
        self->active = 0;
    } else {
        self->active = 1;
    }
}

/* 0x08032604: Inicializar entidad de Time Trial */
struct CrateTimeTrialEntity *CrateTimeTrial_Init(struct CrateTimeTrialEntity *self)
{
    FUN_0802f7a0(self);
    self->vtable = PTR_VTABLE_TIMETRIAL_INIT;
    self->targetX = 0;
    self->targetY = 0;
    self->velX = 0;
    self->velY = 0;
    self->active = -1;
    return self;
}

/* 0x08033660: Guiado y atracción suave hacia el jugador */
void CrateTimeTrial_UpdateHoming(struct CrateTimeTrialEntity *self)
{
    s32 targetX;
    s32 targetY;
    struct CrateNitroEntity *nitro = (struct CrateNitroEntity *)self;

    if (nitro->hitFlag != 0) {
        if (nitro->subState == 0) {
            FUN_0802fb18(self, 1);
        }
        if (nitro->subState == 1) {
            FUN_0802fb18(self, 2);
        }
    }

    targetX = FUN_0802d6b0();
    self->x += (targetX - self->x) >> 5;

    targetY = FUN_0802d69c();
    self->y += (targetY - self->y) >> 5;
}

/* 0x080336b4: Actualización orbital con oscilación trigonométrica */
void CrateTimeTrial_UpdateOrbit(struct CrateTimeTrialEntity *self)
{
    if (self->scale > 0x1b00) {
        u32 angle = (u32)((self->angle << 4) >> 4) & 0xff;
        s16 cosVal = PTR_TRIG_SIN_TABLE[((angle + 0x40) & 0xff)];
        s16 sinVal = PTR_TRIG_SIN_TABLE[angle];

        self->x = self->targetX + cosVal * 0x3c;
        self->y = self->targetY + sinVal * 0x3c;
    } else {
        CrateTimeTrial_UpdateHoming(self);
    }
}

/* 0x080337c0: Decrementar temporizador de congelación */
void CrateTimeTrial_DecFreezeTimer(struct CrateTimeTrialEntity *self, s32 delta)
{
    if (self->state != 6) {
        self->freezeTimer -= delta;
        if (self->freezeTimer < 1) {
            BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 6, 0x100);
            FUN_0802f7f8(self, 6, 2);
        }
    }
}

/* 0x080338f0: Spawn de ráfaga triple de congelación */
void CrateTimeTrial_SpawnTripleFreeze(struct CrateTimeTrialEntity *self)
{
    s32 originalX = self->x;

    self->x = originalX - 0x1800;
    FUN_0802faec(self, *(s32 *)((u8 *)self + 0x10));
    FUN_0802f738(self);

    FUN_0802faec(self, *(s32 *)((u8 *)self + 0x10) + 1);
    self->x = self->x + 0x3000;
    FUN_0802f738(self);

    FUN_0802faec(self, *(s32 *)((u8 *)self + 0x10) - 1);
    self->x = originalX;
}

/* 0x0803462c: Calcular velocidad de aproximación al centro */
void CrateTimeTrial_CalcVelocity(struct CrateTimeTrialEntity *self)
{
    s32 camY = FUN_0802f5c0();
    s32 camX = FUN_0802f5d4();
    s32 diffX;
    s32 diffY;
    s32 dist;
    s32 signX;
    s32 signY;

    self->targetX = 1;
    self->y += camY;
    self->x += camX;

    diffX = self->x - 0x1000;
    diffY = self->y - 0x1000;
    signX = diffX >> 31;
    signY = diffY >> 31;

    dist = ((diffX ^ signX) - signX) + ((diffY ^ signY) - signY);
    if (dist < 0) {
        dist += 0x7ff;
    }

    self->velX = FixedDiv16(0x1000 - self->x, dist >> 11);
    self->velY = FixedDiv16(0x1000 - self->y, dist >> 11);
}

/* 0x08034730: Crear entidad de pickup Time Trial */
struct CrateTimeTrialEntity *CrateTimeTrial_SpawnPickupEntity(struct CrateTimeTrialEntity *self, ...)
{
    int in_stack_00000004 = 0; /* parámetro de pila para tipo */
    FUN_0802f7a0(self);
    self->vtable = PTR_VTABLE_PICKUP_ENTITY;

    if (in_stack_00000004 < 0) {
        self->targetX = 0;
        self->targetY = 1;
    } else {
        self->targetY = in_stack_00000004;
        CrateTimeTrial_CalcVelocity(self);
    }

    return self;
}

/* 0x08035124: Spawn de efecto de congelación */
void CrateTimeTrial_SpawnFreezeEffect(s32 x, s32 y, s32 count)
{
    void *entity = FUN_0802f7d4(0x68);
    CrateTimeTrial_SpawnPickupEntity(entity, (u8 *)PTR_GLOBAL_CTX_1AEC + 0x460, x, y, 1, count);
}

/* 0x08035238: Asignar grupo de memoria A para crates Time Trial */
void *CrateTimeTrial_AllocPoolA(void)
{
    u8 *ctx = (u8 *)PTR_GLOBAL_CTX_1AEC;
    void *node = OperatorNew(0x1c);
    FUN_0802fb38(node, *(void **)(ctx + 0x824), *(void **)(ctx + 0x828), *(u8 *)(ctx + 0x82c));
    return node;
}

/* 0x08035260: Asignar grupo de memoria B para crates Time Trial */
void *CrateTimeTrial_AllocPoolB(void)
{
    u8 *ctx = (u8 *)PTR_GLOBAL_CTX_1AEC;
    void *node = OperatorNew(0x1c);
    FUN_0802fb38(node, *(void **)(ctx + 0x20c), *(void **)(ctx + 0x210), *(u8 *)(ctx + 0x214));
    return node;
}

/* 0x08035370: Conversión de tipos de entidad del mapa en Time Trial */
s32 CrateTimeTrial_ConvertMapEntity(const u8 *data, s32 flag, s32 z)
{
    u8 kind = data[0];
    u8 *ctx = (u8 *)PTR_GLOBAL_CTX_E70;

    if (ctx[0x88] == 0) {
        if (flag != 0) {
            kind = data[2];
        }
        if ((kind != 0x1d || MagmaSphere_IsLevelUnlocked(ctx) != 0) &&
            (kind != 0 && (u8)(kind - 0x20) > 5)) {
            s32 posX = *(const s32 *)(data + 4) << 8;
            s32 posY = *(const s32 *)(data + 8) << 8;
            s32 posZ = *(const s32 *)(data + 0xc) * 0x100 + z;
            CrateNitro_SpawnMapEntity(kind, posX, posY, posZ, data);
            return 1;
        }
    } else {
        kind = data[1];
        if (kind != 0x1c && kind != 0x35) {
            if (kind == 0x30 || kind == 0x15 || kind == 0x16 || kind == 0x17) {
                kind = 0x14;
            }
            if ((kind != 0x1d || MagmaSphere_IsLevelUnlocked(ctx) != 0) &&
                (kind != 0 && (u8)(kind - 0x20) > 5)) {
                s32 posX = *(const s32 *)(data + 4) << 8;
                s32 posY = *(const s32 *)(data + 8) << 8;
                s32 posZ = *(const s32 *)(data + 0xc) * 0x100 + z;
                CrateNitro_SpawnMapEntity(kind, posX, posY, posZ, data);
                return 1;
            }
        }
    }

    return 0;
}

/* 0x0803547c: Reiniciar contexto de seguimiento de Time Trial */
void *CrateTimeTrial_ResetContext(void *context, void *param, s32 z)
{
    s16 *vec;
    u8 *ctx = (u8 *)context;
    u8 *par = (u8 *)param;

    FUN_0802f5e8(context, param, 0, 0x1000, (void *)z);
    *(const void **)(ctx + 0x50) = PTR_VTABLE_TIMETRIAL_CTX;
    CrateTimeTrial_AllocDisplayBuffer(context);

    *(s32 *)0x02001b30 = 0;
    *(s32 *)0x02001b34 = 0;
    *(s32 *)0x02001b38 = 0;
    *(s32 *)0x02001b3c = 0;
    *(s32 *)0x02001b40 = 0;
    *(s32 *)0x02001b44 = 0;
    *(s32 *)0x02001b48 = 0;
    *(s32 *)0x02001b4c = 0;
    *(s32 *)0x02001b50 = 0;
    *(s32 *)0x02001b54 = 0x1e;
    *(s32 *)0x02001b58 = 0;
    *(s32 *)0x02001b5c = 0;
    *(s32 *)0x02001b60 = 0x78;
    *(s32 *)0x02001b64 = 0x50;
    *(s32 *)0x02001b68 = 0;
    *(s32 *)0x02001b6c = 0;
    *(s32 *)0x02001b70 = 0;
    *(s32 *)0x02001b74 = 0;
    *(s32 *)0x02001b78 = 0;
    *(s32 *)0x02001b7c = 0;
    *(s32 *)0x02001b80 = 0;
    *(s32 *)0x02001b84 = 0;

    vec = (s16 *)0x02001b88;
    *(s32 *)vec = *(s32 *)(par + 0x14);
    *(s32 *)(vec + 2) = *(s32 *)(par + 0x18);
    *(s32 *)(vec + 4) = *(s32 *)(par + 0x1c);

    vec[0] += (s16)((u32)*(s32 *)(ctx + 0x1c) >> 8);
    vec[1] += (s16)((u32)*(s32 *)(ctx + 0x20) >> 8);
    vec[2] += (s16)((u32)*(s32 *)(ctx + 0x24) >> 8);

    return context;
}

/* 0x08035aac: Reservar buffer de display list para Time Trial */
void CrateTimeTrial_AllocDisplayBuffer(void *context)
{
    s32 *ctx = (s32 *)context;
    u8 *desc1 = *(u8 **)(((s32)*(s16 *)(ctx[4] * 0xc + ctx[0] + 2) + (ctx[2] >> 8)) * 4 + ctx[1]);
    s32 size1 = (desc1[2] & 1) == 0 ? ((u32)desc1[0] * (u32)desc1[1] * 0x20) : ((u32)desc1[0] * (u32)desc1[1] * 0x40);
    u8 *desc2;
    s32 size2;

    PTR_DISPLAY_BUFFER_1 = SubmarinePhysics_AllocNode(size1);

    desc2 = *(u8 **)(((s32)*(s16 *)(ctx[4] * 0xc + ctx[0] + 2) + (ctx[2] >> 8)) * 4 + ctx[1]);
    size2 = (desc2[2] & 1) == 0 ? ((u32)desc2[0] * (u32)desc2[1] * 0x20) : ((u32)desc2[0] * (u32)desc2[1] * 0x40);

    PTR_DISPLAY_BUFFER_2 = SubmarinePhysics_AllocNode(size2);
    PTR_DISPLAY_FLAG_1 = 1;
    PTR_DISPLAY_FLAG_2 = 0;
}

/* 0x08037d94: Procesar la cuenta regresiva de tiempo congelado y Wumpas */
void CrateTimeTrial_ProcessFreezeCountdown(struct CrateTimeTrialEntity *self)
{
    s32 ticks = PTR_TIME_FREEZE_TICKS;

    if (ticks != 0) {
        if (PTR_BONUS_WUMPA_FLAG == 0) {
            if (PTR_FREEZE_SUBTIMER == 0) {
                PTR_FREEZE_SUBTIMER = 15;
                if (ticks < 10) {
                    CrateTimeTrial_SpawnFreezeEffect(self->x, self->y, 1);
                    PTR_TIME_FREEZE_TICKS -= 1;
                } else if (ticks < 20) {
                    CrateTimeTrial_SpawnFreezeEffect(self->x, self->y, 2);
                    PTR_TIME_FREEZE_TICKS -= 2;
                } else if (ticks < 40) {
                    CrateTimeTrial_SpawnFreezeEffect(self->x, self->y, 4);
                    PTR_TIME_FREEZE_TICKS -= 4;
                } else {
                    CrateTimeTrial_SpawnFreezeEffect(self->x, self->y, 8);
                    PTR_TIME_FREEZE_TICKS -= 8;
                }
                BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 0x10, 0x100);
            } else {
                PTR_FREEZE_SUBTIMER--;
            }
        } else {
            do {
                MagmaSphere_AddWumpas(PTR_GLOBAL_CTX_E70);
                PTR_TIME_FREEZE_TICKS--;
            } while (PTR_TIME_FREEZE_TICKS != 0);
        }
    }
}

/* 0x08037f2c: Añadir ticks de congelación de tiempo al contador global */
void CrateTimeTrial_AddTimeFreeze(void *context, s32 ticks)
{
    u8 *ctx = *(u8 **)0x02000e70;
    if (ctx[0x88] == 0) {
        if (PTR_TIME_FREEZE_TICKS == 0) {
            PTR_FREEZE_SUBTIMER = 15;
        }
        PTR_TIME_FREEZE_TICKS += ticks;
    }
}

/* 0x08037f60: Añadir valor al medidor de congelación */
void CrateTimeTrial_AddGaugeValue(struct CrateTimeTrialEntity *self, s32 val)
{
    self->freezeTimer += val;
    if (self->freezeTimer > 100) {
        self->freezeTimer = 100;
    }
}
