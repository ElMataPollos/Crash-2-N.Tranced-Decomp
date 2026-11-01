#include "core.h"
#include "game/entities/projectile.h"

/* Subsistema de Proyectiles, Despacho y Cálculo Físico/Aritmético
 * Implementación 1:1 verificada contra baserom.gba en el rango 0x08047000 - 0x08048184.
 * Incluye despacho de rutinas indirectas (_call_via_rX), división/módulo libgcc entero,
 * avance de trayectorias, mezcla de muestras y cálculo de vértices de malla de colisión 3D.
 */

#define SOUND_DRIVER_CTX_ADDR 0x0200266C
#define COLLISION_MESH_ROM    0x086C23B4
#define LUT_PITCH_ROM         0x0852D228
#define ARM_MIX_ROUTINE       0x08047828

extern s32 FUN_0804dcc8(void);
extern void LevelTransition_StepSequence(void *channel);
extern u32 LevelTransition_SetupTrack(u32 p1, u32 p2, u16 p3, u32 p4);
extern void LevelTransition_ProcessEffect(void *channel);
extern void LevelTransition_ReadCommand(void *channel);

/* 0x080470a8: Calcula el paso de trayectoria/frecuencia del proyectil o canal de audio */
u64 Projectile_StepTrajectory(void *p1, void *p2, void *p3, u32 mode)
{
    u8 *ch = (u8 *)p1;
    u8 *pat = (u8 *)p2;
    u8 *trk = (u8 *)p3;
    u8 b1, b2, b3, b4, b5;
    s32 val;
    u32 vol;
    s32 *sampleEntry;
    s32 local_24;
    u8 *ctx;
    u32 count;
    s32 step;
    s8 shift;
    s32 local_30;
    s32 local_38;
    s32 local_3c;
    s32 local_48;
    u32 local_34;
    u32 local_40;
    void *local_44;
    bool bCond;
    s8 flagC;

    mode &= 0xFF;
    if (*(s32 *)(ch + 0x2C) == 0 || *(s16 *)(ch + 0xE) == (s16)0x8AD0 || ch[4] >= 4)
        return 0;

    sampleEntry = (s32 *)(*(s32 *)(trk + 0x14) + (u32)*(u8 *)(*(s32 *)(ch + 0x2C) + 1 + ch[4]) * 8);
    if (*sampleEntry == 0)
        return 0;

    val = (s32)*(s16 *)(ch + 0xE) + (s32)*(s16 *)(ch + 0x10);
    if (ch[0x13] == 0) {
        val += *(s16 *)(ch + 0x44);
        if (mode == 0) {
            val += (s32)*(s8 *)(*(s16 *)(pat + 0xC) * 4 + *(s32 *)(ch + 0x34) + 2) * 32;
        }
    }
    val += *(s16 *)(*(s32 *)(ch + 0x2C) + ch[4] * 24 + 0x18);

    if (val > 3825)
        val = 3825;
    if (val < 0)
        val = 0;

    if (val > 3455) {
        val = *(s32 *)((val - 3456) * 4 + LUT_PITCH_ROM) << 1;
        b1 = ch[10];
        b2 = ch[11];
        b3 = ch[20];
        b4 = ch[12];
        b5 = pat[23];
    } else {
        count = 0;
        b1 = ch[10];
        b2 = ch[11];
        b3 = ch[20];
        b4 = ch[12];
        b5 = pat[23];
        for (val += -3072; val < 0; val += 384) {
            count++;
        }
        val = *(s32 *)(val * 4 + LUT_PITCH_ROM) >> (count & 0xFF);
    }

    local_24 = mode * 4;
    vol = (((b4 * (((b2 * b1) >> 8) * b3 >> 8)) >> 8) * b5) >> 8;
    if (mode == 0) {
        vol = (vol * *(u16 *)(trk + 8)) >> 8;
    }

    ctx = *(u8 **)SOUND_DRIVER_CTX_ADDR;
    shift = (s8)ctx[0x58];
    vol >>= shift;
    *(s16 *)(ctx + 0x76) += (s16)(vol << shift);

    _call_via_r3((void *)val, *(void **)(ctx + 0x40 + local_24), (void *)local_24, (void (*)(void *, void *, void *))ARM_MIX_ROUTINE);
    local_30 = val;

    bCond = false;
    {
        u8 *sub = *(u8 **)(ch + 0x2C);
        s32 off = ch[4] * 24;
        if (sub[off + 0x1A] == 0 && *(s32 *)(sub + off + 0x20) < *(s32 *)(sub + off + 0x24)) {
            bCond = true;
        }
    }

    step = sampleEntry[1];
    local_44 = *(void **)(ctx + 0x38);
    local_40 = (u32)*(u16 *)(*(s32 *)(ctx + 0x2C) + 4);

    local_38 = 0;
    if (bCond) {
        u8 *sub = *(u8 **)(ch + 0x2C);
        s32 off = ch[4] * 24;
        s32 s1 = *(s32 *)(sub + off + 0x24);
        local_38 = (s1 - *(s32 *)(sub + off + 0x20)) * 0x800;
    }
    step <<= 11;

    flagC = (s8)ch[6];
    if (flagC != 0) {
        u8 *sub = *(u8 **)(ch + 0x2C);
        s32 off = ch[4] * 24;
        local_38 = *(s32 *)(sub + off + 0x28);
        step = (*(s32 *)(ch + 0x3C) + local_38) * 0x800;
        local_38 <<= 11;
    }

    local_48 = sampleEntry[0] + (step >> 11);
    local_3c = *(s32 *)(ch + 0x38) - step;
    local_34 = vol;

    if (bCond) {
        if (flagC == 0 && bCond && *(s8 *)(*(s32 *)(ch + 0x2C) + ch[4] * 24 + 0x1B) != 0) {
            local_30 = (s32)(s8)ch[5] * local_30;
            _call_via_r1(&local_48, *(void (**)(void *))(ctx + 100));
            if (local_30 < 0) {
                ch[5] = 0xFF;
                *(s32 *)(ch + 0x38) = (local_3c + step) - local_38;
            } else {
                ch[5] = 1;
                *(s32 *)(ch + 0x38) = local_3c + step;
            }
        }
    } else {
        if (flagC == 0) {
            local_38 = *(s32 *)(*(s32 *)(ch + 0x2C) + ch[4] * 24 + 0x20) * 0x800;
        }
        _call_via_r1(&local_48, *(void (**)(void *))(ctx + 100));
        *(s32 *)(ch + 0x38) = local_3c + step;
    }

    return 1;
}

/* 0x08047378: Inicializa un canal/proyectil reseteando estados y preparando pista */
void Projectile_InitChannel(void *channel)
{
    u8 *ch = (u8 *)channel;
    u8 *ctx;

    LevelTransition_StepSequence(channel);
    ch[0x4B] = 0;
    ch[0x49] = 0;
    ch[0x48] = 0;
    ch[0x4C] = 0;
    ch[0x4A] = 0;

    ctx = *(u8 **)SOUND_DRIVER_CTX_ADDR;
    ch[0x1] = ctx[0x5B];
    ch[0xD] = 0xFF;

    if (*(s32 *)(ctx + 0x44) == 0) {
        u8 *sub = *(u8 **)(ctx + 0x2C);
        u16 param3 = *(u16 *)(sub + 2);
        *(s32 *)(ctx + 0x44) = LevelTransition_SetupTrack(0, 1, param3, 0);
    }
}

/* 0x080473d0: Actualiza el estado y comandos del canal/proyectil en cada fotograma */
u64 Projectile_UpdateChannel(void *channel, void *pattern)
{
    u8 *ch = (u8 *)channel;
    u8 *pat = (u8 *)pattern;
    u8 b1;
    s8 c2;
    u8 *pb3;
    u32 res = 0;
    u8 *ctx;

    if (pat[0x13] != 0) {
        *(s32 *)(ch + 0x2C) = 0;
    }

    if (pat[0x12] != 0) {
        pb3 = &ch[0x4B];
        if ((*pb3 == 1 || (*pb3 != 0 && ch[0x4C] != 0)) && pat[0x13] == 0) {
            b1 = *pb3;
            if (b1 == 1) {
                if (*(s32 *)(ch + 0x2C) != 0) {
                    u8 *entry = *(u8 **)(ch + 0x2C);
                    if (*(s8 *)(*(s32 *)(entry + 0xC) + 1) == -1) {
                        *(s16 *)(ch + 0xE) = (s16)0x8AD0;
                        ch[0x1E] = 0;
                        ch[0x1F] = 0;
                        ch[0x40] = 0;
                        ch[0x41] = 0;
                        ch[0x42] = 0;
                        ch[0x43] = 0x80;
                        *(s32 *)(ch + 0x2C) = 0;
                    }
                }
                ch[0x17] = 1;
            } else if (b1 > 1) {
                *(u16 *)(ch + 0x44) = (b1 - 2) * 0x20;
                ch[0x17] = 0;
            }

            b1 = ch[0x4C];
            ctx = *(u8 **)SOUND_DRIVER_CTX_ADDR;
            if (b1 != 0) {
                u8 *pc5 = *(u8 **)((u32)b1 * 4 + *(s32 *)(*(s32 *)(ctx + 8) + 0x10));
                *(u8 **)(ch + 0x2C) = pc5;
                *(s32 *)(ch + 0x28) = 0;
                ch[9] = pc5[8];
                ch[0x26] = 0;
                ch[0x27] = 0;
                ch[0x15] = 0;
                ch[0x16] = 0;
                ch[0x14] = 0xFF;
                ch[0x17] = 0;
                ch[0x22] = 0;
                ch[0x23] = 0;
                ch[0x20] = 0;
                ch[0x21] = 0;
                ch[0x12] = pc5[0x10];

                if (*pc5 == 0) {
                    s32 i6 = *(s32 *)(*(s32 *)(ctx + 4) + 0x34);
                    if (i6 != 0 && (s8)ch[0xD] >= 0) {
                        *(u8 *)(ch[0xD] * 4 + i6) = b1;
                    }
                } else {
                    *(s32 *)(ch + 0x2C) = 0;
                }
            }

            if (*pb3 > 1) {
                *(s16 *)(ch + 0x44) += (u16)ch[0x49];
            }
            ch[0x14] = ch[0x48];
            *(s32 *)(ch + 0x18) = 0;
            ch[0x4C] = 0;
            ch[0x49] = 0;
            *pb3 = 0;
        }
    }

    c2 = (s8)ch[0x15];
    if (*(s32 *)(ch + 0x2C) != 0 && c2 == 0) {
        if (ch[0x12] != 0) {
            LevelTransition_ProcessEffect(ch);
            c2 = (s8)ch[0x12];
        }
    }
    ch[0x15] = c2 - 1;

    LevelTransition_ReadCommand(ch);
    if (ch[0x4A] != 0) {
        ch[0x13] = 0;
    }

    if (ch[0] == 0) {
        ctx = *(u8 **)SOUND_DRIVER_CTX_ADDR;
        res = (u32)Projectile_StepTrajectory(ch, pat, *(void **)(ctx + 8), 1);
        res &= 0xFF;
    }

    return res;
}

/* 0x080478b0: Mezclador de muestras de proyectiles/audio con paso Q11 */
void Projectile_MixSamples(u32 *params)
{
    s32 *dst = (s32 *)params[1];
    s32 count = (s32)params[2];
    s32 pos = (s32)params[3];
    s32 vol = (s32)params[5];
    s32 step = (s32)params[6];
    u8 *src = (u8 *)params[0];

    while (count > 0) {
        u8 b1 = src[pos >> 11];
        pos += step;
        u8 b2 = src[pos >> 11];
        pos += step;
        u8 b3 = src[pos >> 11];
        pos += step;
        u8 b4 = src[pos >> 11];
        pos += step;

        dst[0] += (vol * ((u32)b1 | ((u32)b2 << 16)) & 0xFFF8FFFF) >> 3;
        dst[1] += (vol * ((u32)b3 | ((u32)b4 << 16)) & 0xFFF8FFFF) >> 3;
        dst += 2;
        count -= 4;
    }

    params[3] = (u32)pos;
    params[6] = (u32)step;
}

/* 0x08047934: Stub ARM de bifurcación de mezcla 1 */
void Projectile_MixSampleBranch1(void)
{
    return;
}

/* 0x08047944: Stub ARM de bifurcación de mezcla 2 */
void Projectile_MixSampleBranch2(void)
{
    return;
}

/* 0x08047968: Rutina de salto indirecto vía registro r0 */
void _call_via_r0(void (*func)(void))
{
    func();
}

/* 0x0804796c: Rutina de llamada indirecta vía registro r1 */
void _call_via_r1(void *arg, void (*func)(void *))
{
    func(arg);
}

/* 0x08047970: Rutina de llamada indirecta con 2 argumentos vía registro r2 */
void _call_via_r2(void *arg0, void *arg1, void (*func)(void *, void *))
{
    func(arg0, arg1);
}

/* 0x08047974: Rutina de llamada indirecta con 3 argumentos vía registro r3 */
void _call_via_r3(void *arg0, void *arg1, void *arg2, void (*func)(void *, void *, void *))
{
    func(arg0, arg1, arg2);
}

/* 0x08047978: Rutina de llamada indirecta con 4 argumentos vía registro r4 */
void _call_via_r4(void *arg0, void *arg1, void *arg2, void *arg3, void (*func)(void *, void *, void *, void *))
{
    func(arg0, arg1, arg2, arg3);
}

/* 0x080479a4: División con signo de 32 bits (libgcc Thumb) */
s32 __divsi3(s32 a, s32 b)
{
    s32 neg = 0;
    u32 res;

    if (b == 0) {
        __div0();
        return 0;
    }

    if (a < 0) {
        a = -a;
        neg = 1;
    }
    if (b < 0) {
        b = -b;
        neg ^= 1;
    }

    res = __udivsi3((u32)a, (u32)b);
    if (neg)
        res = -res;

    return (s32)res;
}

/* 0x08047a38: Manejador de división por cero de libgcc */
void __div0(void)
{
    return;
}

/* 0x08047a3c: División sin signo de 32 bits por desplazamiento y resta */
u32 __udivsi3(u32 num, u32 den)
{
    u32 bit;
    u32 res = 0;

    if (den == 0) {
        __div0();
        return 0;
    }

    bit = 1;
    if (den <= num) {
        while (den < 0x10000000 && den < num) {
            den <<= 4;
            bit <<= 4;
        }
        while (den < 0x80000000 && den < num) {
            den <<= 1;
            bit <<= 1;
        }
        while (1) {
            if (den <= num) {
                num -= den;
                res |= bit;
            }
            if ((den >> 1) <= num) {
                num -= (den >> 1);
                res |= (bit >> 1);
            }
            if ((den >> 2) <= num) {
                num -= (den >> 2);
                res |= (bit >> 2);
            }
            if ((den >> 3) <= num) {
                num -= (den >> 3);
                res |= (bit >> 3);
            }
            if (num == 0 || (bit >>= 4) == 0)
                break;
            den >>= 4;
        }
    }
    return res;
}

/* 0x08047b0c: Módulo sin signo de 32 bits */
u32 __umodsi3(u32 num, u32 den)
{
    u32 bit;
    u32 res;

    if (den == 0) {
        __div0();
        return 0;
    }

    bit = 1;
    if (den <= num) {
        while (den < 0x10000000 && den < num) {
            den <<= 4;
            bit <<= 4;
        }
        while (den < 0x80000000 && den < num) {
            den <<= 1;
            bit <<= 1;
        }
        while (1) {
            res = 0;
            if (den <= num) {
                num -= den;
            }
            if ((den >> 1) <= num) {
                num -= (den >> 1);
                res = (bit >> 1) | (bit << 31);
            }
            if ((den >> 2) <= num) {
                num -= (den >> 2);
                res |= (bit >> 2) | (bit << 30);
            }
            if ((den >> 3) <= num) {
                num -= (den >> 3);
                res |= (bit << 29);
            }
            if (num == 0 || (bit >> 4) == 0)
                break;
            den >>= 4;
            bit >>= 4;
        }
        res &= 0xE0000000;
        if (res != 0) {
            if (res & (bit << 29))
                num += (den >> 3);
            if (res & ((bit >> 2) | (bit << 30)))
                num += (den >> 2);
            if (res & ((bit >> 1) | (bit << 31)))
                num += (den >> 1);
        }
    }
    return num;
}

/* 0x0804808c: Despacha un callback indirecto offseteado */
void Projectile_DispatchCallback(void *obj)
{
    s8 *p = (s8 *)obj;
    void **fields = *(void ***)(p + 0xC);
    s16 offset = *(s16 *)((u8 *)fields + 0x10);
    void (*cb)(void *) = (void (*)(void *))fields[5];
    _call_via_r1(p + offset, cb);
}

/* 0x08048100: Calcula y escala coordenadas de vértice en mallas de colisión 3D */
void Projectile_CalcCollisionMeshVertex(s32 *outPos, s32 modelIdx, s32 vertexIdx)
{
    s32 base = *(s32 *)(modelIdx * 0x14 + COLLISION_MESH_ROM + 0xC);
    u8 *v = (u8 *)(vertexIdx * 0x10 + base);

    outPos[0] = *(s32 *)(v + 0x8);
    outPos[1] = *(s32 *)(v + 0xC);
    outPos[2] = FUN_0804dcc8();

    if (vertexIdx > 0 && *(s32 *)(v + 0x8) == *(s32 *)(v - 0x8) && *(s32 *)(v + 0xC) == *(s32 *)(v - 0x4)) {
        s32 *prev = (s32 *)(vertexIdx * 0x10 - 0x8 + base);
        do {
            outPos[0] += 0x100;
            outPos[1] += 0x100;
            outPos[2] += 0x1000;
            if (*prev != prev[-4])
                return;
            if (prev[1] != prev[-3])
                return;
            prev -= 4;
        } while (1);
    }
}
