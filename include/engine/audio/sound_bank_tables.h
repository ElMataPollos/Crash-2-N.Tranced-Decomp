#ifndef GUARD_ENGINE_AUDIO_SOUND_BANK_TABLES_H
#define GUARD_ENGINE_AUDIO_SOUND_BANK_TABLES_H

#include "core.h"
#include "gba/gba.h"

/*
 * include/engine/audio/sound_bank_tables.h
 *
 * Tablas de bancos de sonido y descriptores de muestras de audio
 * (Audio Sound Bank & Sample Tables)
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Rango de ROM en baserom.gba: 0x08591F52 a 0x08599E86 (52 descriptores/funciones)
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Descriptor de Envolvente ADSR (Attack, Decay, Sustain, Release) */
struct SoundAdsrEnvelope {
    u8 attackRate;        /* Tasa de ataque */
    u8 decayRate;         /* Tasa de decaimiento */
    u8 sustainLevel;      /* Nivel de sostenimiento */
    u8 releaseRate;       /* Tasa de liberación */
    u16 initialVolume;    /* Volumen inicial */
    u16 targetVolume;     /* Volumen objetivo / pico */
};

/* Enrutamiento y mezcla de canal de audio DirectSound / PSG */
struct SoundChannelRouting {
    u8 channelId;         /* ID del canal de hardware (0-3 PSG, 4-5 DirectSound) */
    u8 dmaChannel;        /* Canal DMA asignado (ej. DMA1/DMA2) */
    u8 leftVolume;        /* Volumen canal izquierdo */
    u8 rightVolume;       /* Volumen canal derecho */
    u16 panning;          /* Balance panorámico (0: izq, 128: centro, 255: der) */
    u16 priority;         /* Prioridad de mezcla y asignación */
};

/* Descriptor de Muestra de Audio (Sample Descriptor) */
struct SoundSampleDesc {
    u32 sampleRate;       /* Frecuencia de muestreo en Hz (ej. 10512, 13379, 18157, 26758) */
    u32 loopStart;        /* Offset de inicio de bucle */
    u32 loopLength;       /* Longitud de muestra / bucle en bytes */
    u16 flags;            /* Banderas: bit 0 = loop, bit 1 = 16-bit, bit 2 = delta */
    u16 format;           /* Formato de compresión / codificación */
    const void *sampleData; /* Puntero a datos PCM/ADPCM en ROM */
    const struct SoundAdsrEnvelope *envelope; /* Puntero a envolvente ADSR */
};

/* Banco de Voces de Sonido GAX / DirectSound */
struct SoundVoiceBank {
    u16 bankId;           /* Identificador de banco de voces */
    u16 sampleCount;      /* Número de descriptores de muestras */
    u32 flags;            /* Banderas de configuración de banco */
    const struct SoundSampleDesc *samples; /* Puntero a tabla de muestras */
    const struct SoundChannelRouting *routing; /* Configuración de enrutamiento */
};

/* ========================================================================= */
/* 52 Funciones de acceso a descriptores de audio (0x08591F52 - 0x08599E86)   */
/* ========================================================================= */

/* 0x08591F52: Descriptor de muestra de audio 00 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc00(void);

/* 0x08591F8A: Descriptor de muestra de audio 01 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc01(void);

/* 0x08591FC8: Descriptor de muestra de audio 02 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc02(void);

/* 0x08592154: Descriptor de muestra de audio 03 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc03(void);

/* 0x085921B6: Descriptor de muestra de audio 04 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc04(void);

/* 0x085921BA: Descriptor de muestra de audio 05 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc05(void);

/* 0x08592324: Descriptor de muestra de audio 06 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc06(void);

/* 0x08594480: Descriptor de muestra de audio 07 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc07(void);

/* 0x085947B2: Descriptor de muestra de audio 08 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc08(void);

/* 0x085949FC: Descriptor de muestra de audio 09 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc09(void);

/* 0x085949FE: Descriptor de muestra de audio 10 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc10(void);

/* 0x08594A00: Descriptor de muestra de audio 11 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc11(void);

/* 0x08594A02: Descriptor de muestra de audio 12 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc12(void);

/* 0x08594A04: Descriptor de muestra de audio 13 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc13(void);

/* 0x08594A06: Descriptor de muestra de audio 14 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc14(void);

/* 0x08594A08: Descriptor de muestra de audio 15 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc15(void);

/* 0x08594A40: Descriptor de muestra de audio 16 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc16(void);

/* 0x08594A42: Descriptor de muestra de audio 17 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc17(void);

/* 0x08594D76: Descriptor de muestra de audio 18 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc18(void);

/* 0x08594E40: Descriptor de muestra de audio 19 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc19(void);

/* 0x08594E70: Descriptor de muestra de audio 20 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc20(void);

/* 0x08594E7A: Descriptor de muestra de audio 21 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc21(void);

/* 0x08595654: Descriptor de muestra de audio 22 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc22(void);

/* 0x08595834: Descriptor de muestra de audio 23 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc23(void);

/* 0x08595836: Descriptor de muestra de audio 24 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc24(void);

/* 0x08595838: Descriptor de muestra de audio 25 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc25(void);

/* 0x0859584A: Descriptor de muestra de audio 26 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc26(void);

/* 0x0859584C: Descriptor de muestra de audio 27 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc27(void);

/* 0x085958B0: Descriptor de muestra de audio 28 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc28(void);

/* 0x085959FC: Descriptor de muestra de audio 29 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc29(void);

/* 0x08595A4A: Descriptor de muestra de audio 30 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc30(void);

/* 0x08596E12: Descriptor de muestra de audio 31 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc31(void);

/* 0x08596E2A: Descriptor de muestra de audio 32 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc32(void);

/* 0x08596EA2: Descriptor de muestra de audio 33 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc33(void);

/* 0x0859701E: Descriptor de muestra de audio 34 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc34(void);

/* 0x08597028: Descriptor de muestra de audio 35 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc35(void);

/* 0x08597826: Descriptor de muestra de audio 36 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc36(void);

/* 0x08597828: Descriptor de muestra de audio 37 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc37(void);

/* 0x0859782A: Descriptor de muestra de audio 38 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc38(void);

/* 0x0859782C: Descriptor de muestra de audio 39 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc39(void);

/* 0x08597838: Descriptor de muestra de audio 40 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc40(void);

/* 0x0859783A: Descriptor de muestra de audio 41 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc41(void);

/* 0x0859783C: Descriptor de muestra de audio 42 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc42(void);

/* 0x08597A3A: Descriptor de muestra de audio 43 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc43(void);

/* 0x08598682: Descriptor de muestra de audio 44 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc44(void);

/* 0x0859922A: Descriptor de muestra de audio 45 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc45(void);

/* 0x08599306: Descriptor de muestra de audio 46 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc46(void);

/* 0x085993E6: Descriptor de muestra de audio 47 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc47(void);

/* 0x08599508: Descriptor de muestra de audio 48 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc48(void);

/* 0x0859986A: Descriptor de muestra de audio 49 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc49(void);

/* 0x08599874: Descriptor de muestra de audio 50 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc50(void);

/* 0x08599E86: Descriptor de muestra de audio 51 */
const struct SoundSampleDesc *AudioBank_GetSampleDesc51(void);

#ifdef __cplusplus
}
#endif

#endif /* GUARD_ENGINE_AUDIO_SOUND_BANK_TABLES_H */
