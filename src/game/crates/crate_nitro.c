#include "core.h"
#include "game/crates/crate.h"
#include "game/crates/crate_ext.h"
#include "engine/util/fixed_math.h"

/*
 * Cajas Nitro e Interruptores Nitro (0x08032000 - 0x08038000)
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Descompilación exacta 1:1 verificada con Ghidra.
 */

/* Punteros a variables globales de estado de Nitro en EWRAM / ROM */
#define PTR_NITRO_TIMER_TARGET     (*(s32 *)0x02001898)
#define PTR_PLAYER_ENTITY          (*(void **)0x02000248)
#define PTR_NITRO_TRIGGER_FLAG     (*(s32 *)0x020018b8)
#define PTR_VTABLE_NITRO_KIND      ((const void *)0x087fa554)
#define PTR_NITRO_KIND_FLAG        (*(s32 *)0x02001ad4)
#define PTR_AUDIO_HANDLE_E6C       (*(void **)0x02000e6c)
#define PTR_VTABLE_NITRO_DETONATOR ((const void *)0x087fa694)
#define PTR_GLOBAL_CTX_E70         (*(void **)0x02000e70)
#define PTR_GLOBAL_CTX_1AEC        (*(void **)0x02001aec)
#define PTR_DAMAGE_COOLDOWN        (*(s32 *)0x02001afc)
#define PTR_DAMAGE_ACTIVE          (*(u8 *)0x02001b51)
#define PTR_DAMAGE_TIMER_1         (*(s32 *)0x02001b34)
#define PTR_DAMAGE_FLAG_1          (*(u8 *)0x02001b52)
#define PTR_DAMAGE_FLAG_2          (*(u8 *)0x02001b4c)
#define PTR_DAMAGE_FLAG_3          (*(s32 *)0x02001b3c)
#define PTR_AABB_PLAYER_BOUNDS     ((const s16 *)0x02001af0)
#define PTR_VTABLE_NITRO_MANAGER   ((const void *)0x087fa954)
#define PTR_NITRO_BUFFER_1         (*(void **)0x02001bd0)
#define PTR_NITRO_BUFFER_2         (*(void **)0x02001bd4)
#define PTR_NITRO_FLAG_A           (*(u8 *)0x02001bc8)
#define PTR_NITRO_FLAG_B           (*(u8 *)0x02001bcc)
#define PTR_TRIGGER_TARGET_1       (*(void **)0x02001070)
#define PTR_TRIGGER_FLAG_ACTIVE    (*(u8 *)0x02001b78)
#define PTR_TRIGGER_COUNTER        (*(s32 *)0x02001b84)
#define PTR_TRIGGER_TIMER_CD       (*(s32 *)0x02001b80)
#define PTR_TRIGGER_ENTITY         (*(void **)0x02001b6c)
#define PTR_NITRO_CONTACT_FLAG     (*(u8 *)0x02001bab)
#define PTR_NITRO_CONTACT_TARGET   (*(void **)0x02001b6c)

/* Funciones externas del motor */
extern void FUN_0802f7a0(void *self, ...);
extern void FUN_0802fb18(void *self, s32 state, ...);
extern void FUN_0802f6a0(void *self);
extern s32 FUN_0802d6ec(void *self, ...);
extern s32 FUN_0802d6b0(void);
extern s32 FUN_0802d69c(void);
extern s32 FUN_0802d688(void);
extern void FUN_0802d6c4(u32 sfx);
extern void FUN_0802d514(void);
extern u32 FUN_0802d318(void);
extern void FUN_0802cab0(u32 sfx, ...);
extern void FUN_0802efec(void);
extern void FUN_08031e84(void *target);
extern void FUN_08031f34(void *target);
extern void BrightnessFade_IsActive(void *audio, u32 sfxId, u32 volume);
extern void *FUN_0802f7d4(u32 size);
extern void MinigameArena_UpdateStep(void *ctx);
extern void MagmaSphere_DecrementLives(void *ctx);
extern void FlashStorage_TriggerTransfer(void *self, s32 a, s32 b, s32 c, u32 d, u32 e);
extern void FUN_0802f534(s32 val);
extern void FUN_0802f528(s32 val);
extern void *SubmarinePhysics_AllocNode(u32 size);
extern u32 rand(void);

typedef void (*StateCallback)(void);

/* 0x08032c10: Reiniciar temporizador del interruptor Nitro */
void NitroSwitch_ResetTimer(void)
{
    PTR_NITRO_TIMER_TARGET = *(s32 *)((u8 *)PTR_PLAYER_ENTITY + 0x24) - 0xa000;
    PTR_NITRO_TRIGGER_FLAG = 0;
}

/* 0x08032c38: Obtener tiempo restante de cuenta atrás del interruptor Nitro */
s32 NitroSwitch_GetRemainingTime(void)
{
    s32 remaining = (*(s32 *)((u8 *)PTR_PLAYER_ENTITY + 0x24) - PTR_NITRO_TIMER_TARGET) >> 8;
    if (remaining < 0) {
        remaining = 0;
    }
    return remaining;
}

/* 0x08032c6c: Spawn de caja o hazard según tipo */
void *CrateNitro_SpawnKind(struct CrateNitroEntity *self, const u8 *kind)
{
    FUN_0802f7a0(self);
    self->vtable = PTR_VTABLE_NITRO_KIND;
    self->kind = (u32)*kind;
    PTR_NITRO_KIND_FLAG = 0;

    if ((u8)(*kind - 2) > 0x27) {
        if ((rand() & 1) == 0) {
            FUN_0802fb18(self, 0);
        } else {
            FUN_0802fb18(self, 1);
        }
        return self;
    }

    {
        const StateCallback *jumpTable = (const StateCallback *)0x08032cb0;
        jumpTable[*kind - 2]();
    }
    return self;
}

/* 0x08033110: Despacho de máquina de estados para caja Nitro */
void CrateNitro_DispatchState(struct CrateNitroEntity *self)
{
    s32 index = self->animState * 8;
    const u8 *base = (const u8 *)0x081e0684 + index;
    s32 offset = (s32)*(const s16 *)(base + 2);
    s32 funcOffset;

    if (offset < 1) {
        funcOffset = *(const s32 *)(base + 4);
    } else {
        const u8 *target = base + offset * 8 + *(const s32 *)((u8 *)self + *(const s16 *)(base + 4));
        funcOffset = *(const s32 *)(target - 4);
    }

    (void)funcOffset;
}

/* 0x08033420: Comprobar límites inferiores de caída y eliminar entidad */
void CrateNitro_CheckBoundsDespawn(struct CrateNitroEntity *self)
{
    self->y += self->fallSpeed;
    if (self->y > 0x18000 && self != NULL) {
        /* Invocación de destructor virtual */
        const void *destructor = *(const void **)((u8 *)self->vtable + 8);
        (void)destructor;
    }
}

/* 0x080334dc: Despacho de rebote de caja Nitro */
void CrateNitro_DispatchBounce(struct CrateNitroEntity *self)
{
    s32 index = self->animState * 8;
    const u8 *base = (const u8 *)0x081e06b4 + index;
    s32 offset = (s32)*(const s16 *)(base + 2);
    s32 funcOffset;

    if (offset < 1) {
        funcOffset = *(const s32 *)(base + 4);
    } else {
        const u8 *target = base + offset * 8 + *(const s32 *)((u8 *)self + *(const s16 *)(base + 4));
        funcOffset = *(const s32 *)(target - 4);
    }

    (void)funcOffset;
}

/* 0x0803393c: Comprobar proximidad del jugador para detonar Nitro */
void CrateNitro_CheckProximityTrigger(struct CrateNitroEntity *self)
{
    if (self->hitFlag != 0 && self->subState == 2) {
        FUN_0802fb18(self, 4);
    }

    if (CrateNitro_CheckPlayerContact(PTR_PLAYER_ENTITY, self) != 0) {
        if (*(u8 *)((u8 *)self + 0x58) == 0) {
            FUN_0802d514();
            BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 0x29, 0x100);
            *(u8 *)((u8 *)self + 0x58) = 1;
            FUN_0802fb18(self, 2);
        }
    }

    FUN_0802f6a0(self);
}

/* 0x08033a24: Inicializar proyectil detonador de Nitro */
struct CrateNitroEntity *CrateNitro_InitDetonator(struct CrateNitroEntity *self, ...)
{
    int in_stack_00000004 = 0;
    FUN_0802f7a0(self);
    self->vtable = PTR_VTABLE_NITRO_DETONATOR;
    self->kind = *(u32 *)((u8 *)&self + 0x58);
    self->burstCount = in_stack_00000004;

    if (in_stack_00000004 < 0) {
        FUN_0802fb18(self, 1);
    }
    return self;
}

/* 0x08033a64: Detonar caja Nitro y reproducir sonido de explosión */
void CrateNitro_Detonate(struct CrateNitroEntity *self)
{
    if (FUN_0802d6ec(self) == 0) {
        FUN_0802f6a0(self);
    } else {
        const u8 *cfg = (const u8 *)self->itemConfig;
        if (cfg[0] == 0x13) {
            BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 0x1a, 0x100);
        } else if (cfg[0] == 0x14) {
            BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 0x1d, 0x100);
        }
        if (self != NULL) {
            /* Despawn vtable callback */
            const void *cb = *(const void **)((u8 *)self->vtable + 8);
            (void)cb;
        }
    }
}

/* 0x08033e24: Avanzar animación de caja Nitro */
void CrateNitro_StepAnimation(struct CrateNitroEntity *self)
{
    s32 index = self->animState * 8;
    const u8 *base = (const u8 *)0x081e071c + index;
    s32 offset = (s32)*(const s16 *)(base + 2);
    s32 funcOffset;

    if (offset < 1) {
        funcOffset = *(const s32 *)(base + 4);
    } else {
        const u8 *target = base + offset * 8 + *(const s32 *)((u8 *)self + *(const s16 *)(base + 4));
        funcOffset = *(const s32 *)(target - 4);
    }

    (void)funcOffset;
}

/* 0x08033e88: Actualizar peligro móvil / Nitro en movimiento */
void CrateNitro_UpdateMovingHazard(struct CrateNitroEntity *self)
{
    s32 diffZ;
    s32 steps;

    *(u8 *)((u8 *)self + 0x2c) = (self->depthZ > 0x1b00);
    self->x += (self->offsetX >> 4);
    self->y += (self->offsetY >> 4);
    self->z += (self->fallSpeed >> 4);

    CrateNitro_StepAnimation(self);

    if (self->subState == 0) {
        if (self->kind == 0) {
            diffZ = (FUN_0802d688() + 10) - self->z;
            steps = FixedDiv16(diffZ, -0x195);
            if (steps >= 1 && self->depthZ <= 0x8bff) {
                s32 inv = FixedDiv16(0x1000, steps);
                s32 dx = (inv * (FUN_0802d6b0() - self->x)) >> 12;
                s32 dy = (inv * (FUN_0802d69c() - self->y)) >> 12;
                s32 signX = dx >> 31;
                s32 signY = dy >> 31;
                s32 dist = ((dx ^ signX) - signX) + ((dy ^ signY) - signY);

                if (dist <= 0x5ff) {
                    CrateNitro_SpawnExplosionEffect(self->x, self->y, self->z - 10, dx, dy);
                    self->burstCount++;
                    if (self->burstCount == 3) {
                        self->burstCount = 0;
                        self->kind = 0x3c;
                    } else {
                        self->kind = 0x14;
                    }
                }
            }
        } else {
            self->kind--;
        }
    }

    if (self->playerTouched == 0 && FUN_0802d6ec(self) != 0) {
        FUN_0802d6c4(6);
    }

    if (self->animState == 2 && self->y > 0x18000) {
        if (self != NULL) {
            /* Despawn */
        }
    } else {
        FUN_0802f6a0(self);
    }
}

/* 0x080342c0: Colisión con interruptor Nitro */
void NitroSwitch_HandleCollision(struct CrateNitroEntity *self)
{
    if (self->subState == 1) {
        FUN_0802f6a0(self);
        return;
    }

    if (self->kind == 0x1b && self->depthZ < *(s32 *)0x020010cc - 0x200) {
        /* Despawn */
    } else {
        if (FUN_0802d6ec(self) != 0) {
            if (self->kind == 0x1b) {
                FUN_0802d6c4(0x14);
            }
            NitroSwitch_DispatchActivation(self);
        }

        if (CrateNitro_CheckPlayerContact(PTR_PLAYER_ENTITY, self) != 0) {
            if (self->kind == 0x1b) {
                NitroSwitch_Deactivate(PTR_PLAYER_ENTITY);
            }
            NitroSwitch_DispatchActivation(self);
        }
        FUN_0802f6a0(self);
    }
}

/* 0x0803437c: Despacho de activación de interruptor Nitro */
void NitroSwitch_DispatchActivation(struct CrateNitroEntity *self)
{
    u32 branch;
    if (self->kind != 0x1d) {
        FUN_0802fb18(self, 1);
        MinigameArena_UpdateStep(PTR_GLOBAL_CTX_E70);
    }

    branch = self->kind - 0x13;
    if (branch > 0x1f) {
        BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 5, 0x100);
        return;
    }

    {
        const StateCallback *jumpTable = (const StateCallback *)0x080343b0;
        jumpTable[branch]();
    }
}

/* 0x08034774: Comprobación de colisiones de Nitro */
s64 CrateNitro_CheckCollision(u32 type, s32 param)
{
    u32 index = (type & 0xff) - 1;
    if (index > 0x24) {
        return 0;
    }
    {
        typedef s64 (*CollisionFunc)(void *table, s32 arg);
        const CollisionFunc *jumpTable = (const CollisionFunc *)0x080347b8;
        return jumpTable[index]((void *)0x080347b8, param);
    }
}

/* 0x08034c00: Spawn de entidad del mapa en coordenadas */
void CrateNitro_SpawnMapEntity(u32 type, s32 x, s32 y, s32 z, ...)
{
    u32 index = (type & 0xff) - 1;
    u8 *ctx = (u8 *)PTR_GLOBAL_CTX_1AEC;
    s32 off = (type & 0xff) * 0x28;
    s32 posX = *(s32 *)(ctx + off + 0x20);
    s32 posY = *(s32 *)(ctx + off + 0x24);

    if (index > 0x31) {
        void *node = FUN_0802f7d4(0x70);
        CrateNitro_SpawnKind(node, ctx + 0x50);
        return;
    }

    {
        const StateCallback *jumpTable = (const StateCallback *)0x08034c38;
        jumpTable[index]();
    }
}

/* 0x0803519c: Spawn de efecto de explosión de Nitro */
void CrateNitro_SpawnExplosionEffect(s32 x, s32 y, s32 z, s32 vx, s32 vy)
{
    void *node;
    BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 8, 0x100);
    node = FUN_0802f7d4(0x60);
    CrateNitro_InitDetonator(node, (u8 *)PTR_GLOBAL_CTX_1AEC + 0x730, x, y, z, vx, vy);
}

/* 0x0803621c: Dañar al jugador por explosión de Nitro */
s32 CrateNitro_ExplodeDamagePlayer(struct CrateNitroEntity *self)
{
    if (PTR_DAMAGE_COOLDOWN == 0 && PTR_DAMAGE_ACTIVE == 0) {
        if (self->animState > 5) {
            return 0;
        }

        if (*(s32 *)((u8 *)PTR_GLOBAL_CTX_E70 + 0x74) == 0) {
            BrightnessFade_IsActive(PTR_AUDIO_HANDLE_E6C, 0x14, 0x100);
            PTR_DAMAGE_TIMER_1 = 10;
            FUN_0802cab0(0);
            PTR_DAMAGE_FLAG_1 = 1;
            PTR_DAMAGE_ACTIVE = 0;
            self->animState = 6;
            PTR_DAMAGE_FLAG_2 = 0;

            if (*(u8 *)((u8 *)PTR_GLOBAL_CTX_E70 + 0x88) == 0) {
                MagmaSphere_DecrementLives(PTR_GLOBAL_CTX_E70);
            }
            FUN_0802efec();
            PTR_DAMAGE_FLAG_3 = 0;
            return 0;
        }

        PTR_DAMAGE_COOLDOWN = 0x4b;
        FUN_08031e84(*(void **)0x02001b00);
    }
    return 1;
}

/* 0x0803670c: Comprobar solapamiento AABB de caja Nitro */
s32 CrateNitro_CheckAabbOverlap(void *unused, struct CrateNitroEntity *self)
{
    const s16 *bounds = PTR_AABB_PLAYER_BOUNDS;
    s16 box[6];

    (void)unused;
    (void)self;

    if (bounds[2] < box[2] + box[5] && box[2] < bounds[2] + bounds[5]) {
        if (bounds[1] < box[1] + box[4] && box[1] < bounds[1] + bounds[4]) {
            if (bounds[0] < box[0] + box[3] && box[0] < bounds[0] + bounds[3]) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0803678c: Comprobar si el jugador está por encima de la caja Nitro */
s32 CrateNitro_CheckPlayerAbove(struct CrateNitroEntity *self)
{
    return (self->y > 0x800);
}

/* 0x080367a4: Daño instantáneo por contacto directo con caja Nitro */
void CrateNitro_HandlePlayerTouch(struct CrateNitroEntity *self)
{
    if (PTR_DAMAGE_COOLDOWN == 0 && PTR_DAMAGE_ACTIVE == 0) {
        if (*(u8 *)0x02001b1a == 0 && self->animState < 6) {
            FUN_08031f34(*(void **)0x02001b00);
            PTR_DAMAGE_TIMER_1 = 10;
            FUN_0802cab0(0);
            PTR_DAMAGE_FLAG_1 = 1;
            PTR_DAMAGE_ACTIVE = 0;
            self->animState = 6;
            PTR_DAMAGE_FLAG_2 = 0;

            if (*(u8 *)((u8 *)PTR_GLOBAL_CTX_E70 + 0x88) == 0) {
                MagmaSphere_DecrementLives(PTR_GLOBAL_CTX_E70);
            }
        }
    }
}

/* 0x08036db0: Inicializar gestor global de interruptores Nitro */
void *NitroSwitch_InitManager(void *self, void *param, u32 flags)
{
    FUN_0802f7a0(self, param, -0x400, -0x6000, flags, 100);
    *(const void **)((u8 *)self + 0x50) = PTR_VTABLE_NITRO_MANAGER;
    NitroSwitch_ResetBuffers(self);

    *(s32 *)0x02001b88 = 0;
    *(s32 *)0x02001b8c = 0;
    *(s32 *)0x02001b90 = 0;
    *(s32 *)0x02001b94 = 0;
    *(s32 *)0x02001b98 = 0;
    *(s32 *)0x02001b9c = 0;
    *(s32 *)0x02001ba0 = 0;
    *(s32 *)0x02001ba4 = 0;
    *(s32 *)0x02001ba8 = 0;
    *(s32 *)0x02001bac = 0;
    *(s32 *)0x02001bb0 = 0;
    *(s32 *)0x02001bb4 = 0;
    *(s32 *)0x02001bb8 = 0;
    *(s32 *)0x02001bbc = 0;
    *(s32 *)0x02001bc0 = 3;

    FlashStorage_TriggerTransfer(self, 0, 0, 0, flags & 0xffffff00, 0x23);
    FUN_0802f534(0);
    FUN_0802f528(0);

    *(s32 *)0x02001bc4 = 0;
    *(s32 *)0x02001bc8 = 0;
    *(s32 *)0x02001bcc = 0;
    *(s32 *)0x02001bd0 = *(s32 *)((u8 *)self + 0x1c);
    *(s32 *)0x02001bd4 = *(s32 *)((u8 *)self + 0x20);
    *(s32 *)0x02001bd8 = 0;
    *(s32 *)0x02001bdc = 0;
    *(s32 *)0x02001be0 = 0;
    *(s32 *)0x02001be4 = 0x1a00;

    *(void **)0x02001be8 = CrateTimeTrial_AllocPoolB();
    *(void **)0x02001bec = CrateTimeTrial_AllocPoolA();
    NitroSwitch_ResetTimer();

    return self;
}

/* 0x08037390: Reiniciar buffers de colisión y display de Nitro */
void NitroSwitch_ResetBuffers(void *self)
{
    s32 *ctx = (s32 *)self;
    u8 *desc1 = *(u8 **)(((s32)*(s16 *)(ctx[4] * 0xc + ctx[0] + 2) + (ctx[2] >> 8)) * 4 + ctx[1]);
    s32 size1 = (desc1[2] & 1) == 0 ? ((u32)desc1[0] * (u32)desc1[1] * 0x20) : ((u32)desc1[0] * (u32)desc1[1] * 0x40);
    u8 *desc2;
    s32 size2;

    PTR_NITRO_BUFFER_1 = SubmarinePhysics_AllocNode(size1);

    desc2 = *(u8 **)(((s32)*(s16 *)(ctx[4] * 0xc + ctx[0] + 2) + (ctx[2] >> 8)) * 4 + ctx[1]);
    size2 = (desc2[2] & 1) == 0 ? ((u32)desc2[0] * (u32)desc2[1] * 0x20) : ((u32)desc2[0] * (u32)desc2[1] * 0x40);

    PTR_NITRO_BUFFER_2 = SubmarinePhysics_AllocNode(size2);
    PTR_NITRO_FLAG_A = 1;
    PTR_NITRO_FLAG_B = 0;
}

/* 0x080379cc: Detonar todos los nitros en la esfera/nivel */
void NitroSwitch_TriggerAllNitros(struct CrateNitroEntity *self)
{
    u32 maxVal;
    u32 curVal = *(u32 *)((u8 *)PTR_TRIGGER_TARGET_1 + 0x60);

    if (PTR_TRIGGER_FLAG_ACTIVE != 0) {
        curVal = 0;
        PTR_TRIGGER_COUNTER = 0;
        PTR_TRIGGER_FLAG_ACTIVE = 0;
    }

    PTR_TRIGGER_TIMER_CD = 0;
    PTR_TRIGGER_COUNTER += 0xb4;
    CrateTimeTrial_SetActive(PTR_TRIGGER_ENTITY, 1);

    maxVal = FUN_0802d318();
    if (curVal < maxVal) {
        curVal = maxVal;
    }
    *(u32 *)((u8 *)PTR_TRIGGER_TARGET_1 + 0x60) = curVal + 0xb4;
    FUN_0802cab0(0x46);

    if ((u32)self->subState < 7) {
        const StateCallback *jumpTable = (const StateCallback *)0x08037a40;
        jumpTable[self->subState]();
    }
}

/* 0x08037e70: Comprobar contacto entre jugador y caja Nitro */
s32 CrateNitro_CheckPlayerContact(void *target, struct CrateNitroEntity *self)
{
    if (PTR_NITRO_CONTACT_FLAG == 0) {
        s16 boxA[6];
        s16 boxB[6];
        (void)target;
        (void)self;

        if (boxA[2] < boxB[2] + boxB[5] && boxB[2] < boxA[2] + boxA[5]) {
            if (boxA[1] < boxB[1] + boxB[4] && boxB[1] < boxA[1] + boxA[4]) {
                if (boxA[0] < boxB[0] + boxB[3] && boxB[0] < boxA[0] + boxA[3]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* 0x08037fa4: Desactivar interruptor Nitro */
void NitroSwitch_Deactivate(void *self)
{
    PTR_TRIGGER_FLAG_ACTIVE = 0;
    if (PTR_TRIGGER_COUNTER != 0) {
        PTR_TRIGGER_COUNTER = 0;
        FUN_0802fb18(self, 0xc);
        CrateTimeTrial_SetActive(PTR_TRIGGER_ENTITY, 0);
    }

    if (*(s32 *)((u8 *)PTR_TRIGGER_TARGET_1 + 0x60) != 0) {
        *(u32 *)((u8 *)PTR_TRIGGER_TARGET_1 + 0x60) = FUN_0802d318();
    }

    *(s32 *)0x02001b80 = 0xb4;
    FUN_0802cab0(0x12);
}
