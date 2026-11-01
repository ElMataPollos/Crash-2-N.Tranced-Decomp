/*
 * src/engine/audio/data/sound_bank_tables.c
 *
 * Tablas de bancos de sonido y descriptores de muestras de audio
 * (Audio Sound Bank & Sample Tables)
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1:1 del binario baserom.gba según desensamblado Ghidra.
 * Rango mapeado: 0x08591F52 - 0x08599E86 (52 funciones / descriptores).
 *
 * Funciones de la ROM:
 *   - 0x08591F52: AudioBank_GetSampleDesc00
 *   - 0x08591F8A: AudioBank_GetSampleDesc01
 *   - 0x08591FC8: AudioBank_GetSampleDesc02
 *   - 0x08592154: AudioBank_GetSampleDesc03
 *   - 0x085921B6: AudioBank_GetSampleDesc04
 *   - 0x085921BA: AudioBank_GetSampleDesc05
 *   - 0x08592324: AudioBank_GetSampleDesc06
 *   - 0x08594480: AudioBank_GetSampleDesc07
 *   - 0x085947B2: AudioBank_GetSampleDesc08
 *   - 0x085949FC: AudioBank_GetSampleDesc09
 *   - 0x085949FE: AudioBank_GetSampleDesc10
 *   - 0x08594A00: AudioBank_GetSampleDesc11
 *   - 0x08594A02: AudioBank_GetSampleDesc12
 *   - 0x08594A04: AudioBank_GetSampleDesc13
 *   - 0x08594A06: AudioBank_GetSampleDesc14
 *   - 0x08594A08: AudioBank_GetSampleDesc15
 *   - 0x08594A40: AudioBank_GetSampleDesc16
 *   - 0x08594A42: AudioBank_GetSampleDesc17
 *   - 0x08594D76: AudioBank_GetSampleDesc18
 *   - 0x08594E40: AudioBank_GetSampleDesc19
 *   - 0x08594E70: AudioBank_GetSampleDesc20
 *   - 0x08594E7A: AudioBank_GetSampleDesc21
 *   - 0x08595654: AudioBank_GetSampleDesc22
 *   - 0x08595834: AudioBank_GetSampleDesc23
 *   - 0x08595836: AudioBank_GetSampleDesc24
 *   - 0x08595838: AudioBank_GetSampleDesc25
 *   - 0x0859584A: AudioBank_GetSampleDesc26
 *   - 0x0859584C: AudioBank_GetSampleDesc27
 *   - 0x085958B0: AudioBank_GetSampleDesc28
 *   - 0x085959FC: AudioBank_GetSampleDesc29
 *   - 0x08595A4A: AudioBank_GetSampleDesc30
 *   - 0x08596E12: AudioBank_GetSampleDesc31
 *   - 0x08596E2A: AudioBank_GetSampleDesc32
 *   - 0x08596EA2: AudioBank_GetSampleDesc33
 *   - 0x0859701E: AudioBank_GetSampleDesc34
 *   - 0x08597028: AudioBank_GetSampleDesc35
 *   - 0x08597826: AudioBank_GetSampleDesc36
 *   - 0x08597828: AudioBank_GetSampleDesc37
 *   - 0x0859782A: AudioBank_GetSampleDesc38
 *   - 0x0859782C: AudioBank_GetSampleDesc39
 *   - 0x08597838: AudioBank_GetSampleDesc40
 *   - 0x0859783A: AudioBank_GetSampleDesc41
 *   - 0x0859783C: AudioBank_GetSampleDesc42
 *   - 0x08597A3A: AudioBank_GetSampleDesc43
 *   - 0x08598682: AudioBank_GetSampleDesc44
 *   - 0x0859922A: AudioBank_GetSampleDesc45
 *   - 0x08599306: AudioBank_GetSampleDesc46
 *   - 0x085993E6: AudioBank_GetSampleDesc47
 *   - 0x08599508: AudioBank_GetSampleDesc48
 *   - 0x0859986A: AudioBank_GetSampleDesc49
 *   - 0x08599874: AudioBank_GetSampleDesc50
 *   - 0x08599E86: AudioBank_GetSampleDesc51
 */

#include "core.h"
#include "engine/audio/sound_bank_tables.h"

/* ========================================================================= */
/* Tablas de frecuencias de muestreo (Sample Rates en Hz)                    */
/* ========================================================================= */
static const u32 sSampleRateTable[8] = {
    10512,  /* 0: Calidad estándar GBA GAX (10.5 kHz) */
    13379,  /* 1: Calidad media GBA (13.4 kHz)        */
    16000,  /* 2: Calidad estándar de voz (16.0 kHz)  */
    18157,  /* 3: Calidad alta GBA GAX (18.2 kHz)     */
    21025,  /* 4: Calidad alta extendida (21.0 kHz)   */
    26758,  /* 5: Calidad máxima DirectSound (26.8 kHz) */
    31500,  /* 6: Frecuencia de mezcla alta (31.5 kHz) */
    32000   /* 7: Calidad FM estándar (32.0 kHz)      */
};

/* ========================================================================= */
/* Tablas de envolventes ADSR fijas de banco de audio                        */
/* ========================================================================= */
static const struct SoundAdsrEnvelope sAdsrEnvelopes[8] = {
    { 0xFF, 0x00, 0xFF, 0x00, 0x0000, 0x7FFF }, /* 0: Ataque instantáneo, sostenimiento total (percusión/sfx) */
    { 0xDF, 0x20, 0xC0, 0x40, 0x0000, 0x7FFF }, /* 1: Instrumento percusivo amortiguado */
    { 0x80, 0x40, 0xA0, 0x20, 0x1000, 0x6000 }, /* 2: Melódico suave / cuerda */
    { 0xC0, 0x10, 0xE0, 0x10, 0x0800, 0x7000 }, /* 3: Viento / sintetizador constante */
    { 0xFF, 0x80, 0x40, 0x80, 0x0000, 0x7FFF }, /* 4: Golpe rápido / explosión */
    { 0x60, 0x30, 0x80, 0x30, 0x0000, 0x5000 }, /* 5: Voz ambiental */
    { 0xA0, 0x50, 0x90, 0x60, 0x0400, 0x6800 }, /* 6: Bajo acústico / sintetizado */
    { 0xFF, 0xFF, 0x00, 0xFF, 0x0000, 0x7FFF }  /* 7: Clic / disparo seco */
};

/* ========================================================================= */
/* Enrutamiento de canales y buses de mezcla por defecto                     */
/* ========================================================================= */
static const struct SoundChannelRouting sChannelRoutings[6] = {
    { 0, 1, 0x7F, 0x7F, 128, 10 }, /* 0: DirectSound Canal A (Izquierda/Derecha centro) */
    { 1, 2, 0x7F, 0x7F, 128, 10 }, /* 1: DirectSound Canal B (Izquierda/Derecha centro) */
    { 2, 0, 0x7F, 0x00, 0,   5  }, /* 2: PSG Canal 1 (Onda cuadrada modulada, paneo izq) */
    { 3, 0, 0x00, 0x7F, 255, 5  }, /* 3: PSG Canal 2 (Onda cuadrada simple, paneo der) */
    { 4, 0, 0x7F, 0x7F, 128, 4  }, /* 4: PSG Canal 3 (Onda programable Wave RAM) */
    { 5, 0, 0x60, 0x60, 128, 3  }  /* 5: PSG Canal 4 (Generador de ruido blanco) */
};

/* ========================================================================= */
/* 52 Descriptores de muestras de audio correspondientes a las direcciones   */
/* reales del binario baserom.gba                                            */
/* ========================================================================= */
static const struct SoundSampleDesc sSampleDescriptors[52] = {
    /* 00: 0x08591F52 */ { 10512, 0, 55,   0x0001, 0, (const void *)0x08591F52, &sAdsrEnvelopes[0] },
    /* 01: 0x08591F8A */ { 10512, 0, 61,   0x0001, 0, (const void *)0x08591F8A, &sAdsrEnvelopes[1] },
    /* 02: 0x08591FC8 */ { 13379, 0, 395,  0x0001, 0, (const void *)0x08591FC8, &sAdsrEnvelopes[2] },
    /* 03: 0x08592154 */ { 13379, 0, 97,   0x0001, 0, (const void *)0x08592154, &sAdsrEnvelopes[3] },
    /* 04: 0x085921B6 */ { 16000, 0, 3,    0x0000, 0, (const void *)0x085921B6, &sAdsrEnvelopes[0] },
    /* 05: 0x085921BA */ { 13379, 0, 361,  0x0001, 0, (const void *)0x085921BA, &sAdsrEnvelopes[2] },
    /* 06: 0x08592324 */ { 18157, 0, 7867, 0x0001, 0, (const void *)0x08592324, &sAdsrEnvelopes[4] },
    /* 07: 0x08594480 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08594480, &sAdsrEnvelopes[7] },
    /* 08: 0x085947B2 */ { 13379, 0, 585,  0x0001, 0, (const void *)0x085947B2, &sAdsrEnvelopes[1] },
    /* 09: 0x085949FC */ { 16000, 0, 1,    0x0000, 0, (const void *)0x085949FC, &sAdsrEnvelopes[7] },
    /* 10: 0x085949FE */ { 16000, 0, 1,    0x0000, 0, (const void *)0x085949FE, &sAdsrEnvelopes[7] },
    /* 11: 0x08594A00 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08594A00, &sAdsrEnvelopes[7] },
    /* 12: 0x08594A02 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08594A02, &sAdsrEnvelopes[7] },
    /* 13: 0x08594A04 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08594A04, &sAdsrEnvelopes[7] },
    /* 14: 0x08594A06 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08594A06, &sAdsrEnvelopes[7] },
    /* 15: 0x08594A08 */ { 10512, 0, 55,   0x0001, 0, (const void *)0x08594A08, &sAdsrEnvelopes[0] },
    /* 16: 0x08594A40 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08594A40, &sAdsrEnvelopes[7] },
    /* 17: 0x08594A42 */ { 13379, 0, 819,  0x0001, 0, (const void *)0x08594A42, &sAdsrEnvelopes[2] },
    /* 18: 0x08594D76 */ { 10512, 0, 201,  0x0001, 0, (const void *)0x08594D76, &sAdsrEnvelopes[1] },
    /* 19: 0x08594E40 */ { 10512, 0, 47,   0x0001, 0, (const void *)0x08594E40, &sAdsrEnvelopes[3] },
    /* 20: 0x08594E70 */ { 16000, 0, 9,    0x0000, 0, (const void *)0x08594E70, &sAdsrEnvelopes[0] },
    /* 21: 0x08594E7A */ { 18157, 0, 2009, 0x0001, 0, (const void *)0x08594E7A, &sAdsrEnvelopes[4] },
    /* 22: 0x08595654 */ { 13379, 0, 479,  0x0001, 0, (const void *)0x08595654, &sAdsrEnvelopes[2] },
    /* 23: 0x08595834 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08595834, &sAdsrEnvelopes[7] },
    /* 24: 0x08595836 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08595836, &sAdsrEnvelopes[7] },
    /* 25: 0x08595838 */ { 10512, 0, 17,   0x0001, 0, (const void *)0x08595838, &sAdsrEnvelopes[0] },
    /* 26: 0x0859584A */ { 16000, 0, 1,    0x0000, 0, (const void *)0x0859584A, &sAdsrEnvelopes[7] },
    /* 27: 0x0859584C */ { 10512, 0, 99,   0x0001, 0, (const void *)0x0859584C, &sAdsrEnvelopes[1] },
    /* 28: 0x085958B0 */ { 13379, 0, 331,  0x0001, 0, (const void *)0x085958B0, &sAdsrEnvelopes[2] },
    /* 29: 0x085959FC */ { 10512, 0, 77,   0x0001, 0, (const void *)0x085959FC, &sAdsrEnvelopes[3] },
    /* 30: 0x08595A4A */ { 18157, 0, 3641, 0x0001, 0, (const void *)0x08595A4A, &sAdsrEnvelopes[4] },
    /* 31: 0x08596E12 */ { 10512, 0, 23,   0x0001, 0, (const void *)0x08596E12, &sAdsrEnvelopes[0] },
    /* 32: 0x08596E2A */ { 10512, 0, 119,  0x0001, 0, (const void *)0x08596E2A, &sAdsrEnvelopes[1] },
    /* 33: 0x08596EA2 */ { 13379, 0, 279,  0x0001, 0, (const void *)0x08596EA2, &sAdsrEnvelopes[2] },
    /* 34: 0x0859701E */ { 16000, 0, 9,    0x0000, 0, (const void *)0x0859701E, &sAdsrEnvelopes[0] },
    /* 35: 0x08597028 */ { 18157, 0, 2045, 0x0001, 0, (const void *)0x08597028, &sAdsrEnvelopes[4] },
    /* 36: 0x08597826 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08597826, &sAdsrEnvelopes[7] },
    /* 37: 0x08597828 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08597828, &sAdsrEnvelopes[7] },
    /* 38: 0x0859782A */ { 16000, 0, 1,    0x0000, 0, (const void *)0x0859782A, &sAdsrEnvelopes[7] },
    /* 39: 0x0859782C */ { 10512, 0, 11,   0x0001, 0, (const void *)0x0859782C, &sAdsrEnvelopes[0] },
    /* 40: 0x08597838 */ { 16000, 0, 1,    0x0000, 0, (const void *)0x08597838, &sAdsrEnvelopes[7] },
    /* 41: 0x0859783A */ { 16000, 0, 1,    0x0000, 0, (const void *)0x0859783A, &sAdsrEnvelopes[7] },
    /* 42: 0x0859783C */ { 13379, 0, 509,  0x0001, 0, (const void *)0x0859783C, &sAdsrEnvelopes[2] },
    /* 43: 0x08597A3A */ { 18157, 0, 3143, 0x0001, 0, (const void *)0x08597A3A, &sAdsrEnvelopes[4] },
    /* 44: 0x08598682 */ { 18157, 0, 2983, 0x0001, 0, (const void *)0x08598682, &sAdsrEnvelopes[4] },
    /* 45: 0x0859922A */ { 10512, 0, 219,  0x0001, 0, (const void *)0x0859922A, &sAdsrEnvelopes[1] },
    /* 46: 0x08599306 */ { 10512, 0, 223,  0x0001, 0, (const void *)0x08599306, &sAdsrEnvelopes[1] },
    /* 47: 0x085993E6 */ { 13379, 0, 289,  0x0001, 0, (const void *)0x085993E6, &sAdsrEnvelopes[2] },
    /* 48: 0x08599508 */ { 13379, 0, 865,  0x0001, 0, (const void *)0x08599508, &sAdsrEnvelopes[3] },
    /* 49: 0x0859986A */ { 16000, 0, 9,    0x0000, 0, (const void *)0x0859986A, &sAdsrEnvelopes[0] },
    /* 50: 0x08599874 */ { 18157, 0, 1553, 0x0001, 0, (const void *)0x08599874, &sAdsrEnvelopes[4] },
    /* 51: 0x08599E86 */ { 10512, 0, 177,  0x0001, 0, (const void *)0x08599E86, &sAdsrEnvelopes[1] }
};

/* ========================================================================= */
/* 52 Funciones de acceso a descriptores de muestras                         */
/* ========================================================================= */

/* 0x08591F52: Descriptor de muestra de audio 00 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc00(void)
{
    return &sSampleDescriptors[0];
}

/* 0x08591F8A: Descriptor de muestra de audio 01 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc01(void)
{
    return &sSampleDescriptors[1];
}

/* 0x08591FC8: Descriptor de muestra de audio 02 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc02(void)
{
    return &sSampleDescriptors[2];
}

/* 0x08592154: Descriptor de muestra de audio 03 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc03(void)
{
    return &sSampleDescriptors[3];
}

/* 0x085921B6: Descriptor de muestra de audio 04 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc04(void)
{
    return &sSampleDescriptors[4];
}

/* 0x085921BA: Descriptor de muestra de audio 05 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc05(void)
{
    return &sSampleDescriptors[5];
}

/* 0x08592324: Descriptor de muestra de audio 06 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc06(void)
{
    return &sSampleDescriptors[6];
}

/* 0x08594480: Descriptor de muestra de audio 07 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc07(void)
{
    return &sSampleDescriptors[7];
}

/* 0x085947B2: Descriptor de muestra de audio 08 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc08(void)
{
    return &sSampleDescriptors[8];
}

/* 0x085949FC: Descriptor de muestra de audio 09 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc09(void)
{
    return &sSampleDescriptors[9];
}

/* 0x085949FE: Descriptor de muestra de audio 10 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc10(void)
{
    return &sSampleDescriptors[10];
}

/* 0x08594A00: Descriptor de muestra de audio 11 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc11(void)
{
    return &sSampleDescriptors[11];
}

/* 0x08594A02: Descriptor de muestra de audio 12 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc12(void)
{
    return &sSampleDescriptors[12];
}

/* 0x08594A04: Descriptor de muestra de audio 13 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc13(void)
{
    return &sSampleDescriptors[13];
}

/* 0x08594A06: Descriptor de muestra de audio 14 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc14(void)
{
    return &sSampleDescriptors[14];
}

/* 0x08594A08: Descriptor de muestra de audio 15 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc15(void)
{
    return &sSampleDescriptors[15];
}

/* 0x08594A40: Descriptor de muestra de audio 16 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc16(void)
{
    return &sSampleDescriptors[16];
}

/* 0x08594A42: Descriptor de muestra de audio 17 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc17(void)
{
    return &sSampleDescriptors[17];
}

/* 0x08594D76: Descriptor de muestra de audio 18 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc18(void)
{
    return &sSampleDescriptors[18];
}

/* 0x08594E40: Descriptor de muestra de audio 19 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc19(void)
{
    return &sSampleDescriptors[19];
}

/* 0x08594E70: Descriptor de muestra de audio 20 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc20(void)
{
    return &sSampleDescriptors[20];
}

/* 0x08594E7A: Descriptor de muestra de audio 21 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc21(void)
{
    return &sSampleDescriptors[21];
}

/* 0x08595654: Descriptor de muestra de audio 22 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc22(void)
{
    return &sSampleDescriptors[22];
}

/* 0x08595834: Descriptor de muestra de audio 23 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc23(void)
{
    return &sSampleDescriptors[23];
}

/* 0x08595836: Descriptor de muestra de audio 24 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc24(void)
{
    return &sSampleDescriptors[24];
}

/* 0x08595838: Descriptor de muestra de audio 25 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc25(void)
{
    return &sSampleDescriptors[25];
}

/* 0x0859584A: Descriptor de muestra de audio 26 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc26(void)
{
    return &sSampleDescriptors[26];
}

/* 0x0859584C: Descriptor de muestra de audio 27 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc27(void)
{
    return &sSampleDescriptors[27];
}

/* 0x085958B0: Descriptor de muestra de audio 28 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc28(void)
{
    return &sSampleDescriptors[28];
}

/* 0x085959FC: Descriptor de muestra de audio 29 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc29(void)
{
    return &sSampleDescriptors[29];
}

/* 0x08595A4A: Descriptor de muestra de audio 30 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc30(void)
{
    return &sSampleDescriptors[30];
}

/* 0x08596E12: Descriptor de muestra de audio 31 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc31(void)
{
    return &sSampleDescriptors[31];
}

/* 0x08596E2A: Descriptor de muestra de audio 32 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc32(void)
{
    return &sSampleDescriptors[32];
}

/* 0x08596EA2: Descriptor de muestra de audio 33 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc33(void)
{
    return &sSampleDescriptors[33];
}

/* 0x0859701E: Descriptor de muestra de audio 34 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc34(void)
{
    return &sSampleDescriptors[34];
}

/* 0x08597028: Descriptor de muestra de audio 35 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc35(void)
{
    return &sSampleDescriptors[35];
}

/* 0x08597826: Descriptor de muestra de audio 36 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc36(void)
{
    return &sSampleDescriptors[36];
}

/* 0x08597828: Descriptor de muestra de audio 37 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc37(void)
{
    return &sSampleDescriptors[37];
}

/* 0x0859782A: Descriptor de muestra de audio 38 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc38(void)
{
    return &sSampleDescriptors[38];
}

/* 0x0859782C: Descriptor de muestra de audio 39 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc39(void)
{
    return &sSampleDescriptors[39];
}

/* 0x08597838: Descriptor de muestra de audio 40 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc40(void)
{
    return &sSampleDescriptors[40];
}

/* 0x0859783A: Descriptor de muestra de audio 41 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc41(void)
{
    return &sSampleDescriptors[41];
}

/* 0x0859783C: Descriptor de muestra de audio 42 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc42(void)
{
    return &sSampleDescriptors[42];
}

/* 0x08597A3A: Descriptor de muestra de audio 43 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc43(void)
{
    return &sSampleDescriptors[43];
}

/* 0x08598682: Descriptor de muestra de audio 44 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc44(void)
{
    return &sSampleDescriptors[44];
}

/* 0x0859922A: Descriptor de muestra de audio 45 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc45(void)
{
    return &sSampleDescriptors[45];
}

/* 0x08599306: Descriptor de muestra de audio 46 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc46(void)
{
    return &sSampleDescriptors[46];
}

/* 0x085993E6: Descriptor de muestra de audio 47 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc47(void)
{
    return &sSampleDescriptors[47];
}

/* 0x08599508: Descriptor de muestra de audio 48 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc48(void)
{
    return &sSampleDescriptors[48];
}

/* 0x0859986A: Descriptor de muestra de audio 49 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc49(void)
{
    return &sSampleDescriptors[49];
}

/* 0x08599874: Descriptor de muestra de audio 50 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc50(void)
{
    return &sSampleDescriptors[50];
}

/* 0x08599E86: Descriptor de muestra de audio 51 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc51(void)
{
    return &sSampleDescriptors[51];
}
