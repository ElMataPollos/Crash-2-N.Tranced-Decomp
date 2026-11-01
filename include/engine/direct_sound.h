#ifndef GUARD_ENGINE_DIRECT_SOUND_H
#define GUARD_ENGINE_DIRECT_SOUND_H

#include "core.h"
#include "gba/gba.h"

/* Controlador de Audio DirectSound DMA y Canales de Hardware PSG
 * Crash Bandicoot 2: N-Tranced (Game Boy Advance)
 *
 * Mapeo de ROM:
 *   - 0x0805B064 - 0x0805B467: Hardware DirectSound, Timers y Transferencia DMA
 *   - 0x0805B468 - 0x0805BCE0: Canales PSG, Envolventes, Barrido de Frecuencia y Callbacks
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Registros de Control de Audio Direct Sound / PSG del GBA */
#define REG_SOUND1CNT_L    (*(vu16 *)(REG_BASE + 0x60))
#define REG_SOUND1CNT_H    (*(vu16 *)(REG_BASE + 0x62))
#define REG_SOUND1CNT_X    (*(vu16 *)(REG_BASE + 0x64))
#define REG_SOUND2CNT_L    (*(vu16 *)(REG_BASE + 0x68))
#define REG_SOUND2CNT_H    (*(vu16 *)(REG_BASE + 0x6C))
#define REG_SOUND3CNT_L    (*(vu16 *)(REG_BASE + 0x70))
#define REG_SOUND3CNT_H    (*(vu16 *)(REG_BASE + 0x72))
#define REG_SOUND3CNT_X    (*(vu16 *)(REG_BASE + 0x74))
#define REG_SOUND4CNT_L    (*(vu16 *)(REG_BASE + 0x78))
#define REG_SOUND4CNT_H    (*(vu16 *)(REG_BASE + 0x7C))
#define REG_SOUNDCNT_L     (*(vu16 *)(REG_BASE + 0x80))
#define REG_SOUNDCNT_H     (*(vu16 *)(REG_BASE + 0x82))
#define REG_SOUNDCNT_X     (*(vu16 *)(REG_BASE + 0x84))
#define REG_SOUNDBIAS      (*(vu16 *)(REG_BASE + 0x88))

/* Estructura de Configuración de Hardware de Transferencia / Driver */
struct SoundDriverHardwareConfig {
    u16 unk_00;
    u16 unk_02;
    u16 maxBlocks;       /* 0x04: Límite superior de bloques (ej. 0x40 para 4k, 0x400 para 64k) */
    u16 waitcntMask;     /* 0x06: Máscara para REG_WAITCNT */
    u8  addressBits;     /* 0x08: Número de bits de dirección (6 para 4k, 14 para 64k) */
    u8  pad_09[3];
};

/* Parámetros de temporizador para DirectSound DMA */
struct SoundTimerParams {
    u16 timeoutTicks;    /* 0x00: Número de ticks para timeout */
    u16 reloadValue;     /* 0x02: Valor de recarga del temporizador (TMxCNT_L) */
    u16 controlFlags;    /* 0x04: Banderas de control (TMxCNT_H) */
};

/* Estructura para voz PSG / sintetizador por hardware */
struct PsgVoice {
    s32 posX;            /* 0x00: Posición X */
    s32 posY;            /* 0x04: Posición Y */
    s32 boundMin;        /* 0x08: Límite mínimo */
    s32 boundMax;        /* 0x0C: Límite máximo */
    s32 unk_10;          /* 0x10 */
    s32 unk_14;          /* 0x14 */
    s32 pitch;           /* 0x18: Tono / Pitch */
    s32 sweep;           /* 0x1C: Barrido / Frecuencia modulada */
    s32 unk_20;          /* 0x20 */
    const void *vtable;  /* 0x24: Puntero a tabla virtual (0x087F84B4) */
    u8  pad_28[0x48];    /* 0x28 - 0x6F */
    u32 envelope;        /* 0x70: Parámetros de envolvente ADSR */
};

/* Parámetros de barrido de frecuencia para canales PSG */
struct PsgSweepParams {
    const void *sweepTable;  /* 0x00: Tabla de compensación de frecuencia */
    const u32  *freqTable;   /* 0x04: Tabla de frecuencias en Hertz */
    s32         accum;       /* 0x08: Acumulador de fase (formato 24.8) */
    s32         step;        /* 0x0C: Paso de modulación */
    s32         index;       /* 0x10: Índice en tabla de barrido (multiplicado por 12) */
};

/* Descriptor de callback de canal */
struct PsgCallbackInfo {
    u8   pad_00[0x18];
    s16  targetOffset;       /* 0x18: Desplazamiento del objeto destino */
    u8   pad_1A[2];
    void *callbackFn;        /* 0x1C: Función a invocar */
};

/* Estructura de canal de audio PSG */
struct PsgChannel {
    void                  *argSource;      /* 0x00: Fuente de argumentos/tabla */
    void                  *targetObject;   /* 0x04: Objeto destino / Estado */
    u8                     pad_08[0x18];   /* 0x08 - 0x1F */
    u32                    volume;         /* 0x20: Nivel de volumen */
    u8                     pad_24[0xBC];   /* 0x24 - 0xDF */
    u8                     waveRam[0x20];  /* 0xE0: Búfer de formas de onda (Wave RAM) */
};

/* ========================================================================= */
/* Funciones en src/engine/audio/direct_sound.c (0x0805B064 - 0x0805B467)     */
/* ========================================================================= */

/* 0x0805B064: Configura el temporizador de hardware asignado a DirectSound */
u32 DirectSound_ConfigureDmaTimer(u8 timerIndex, void **outIntrFunc);

/* 0x0805B09c: Inicia el temporizador de hardware para control de timeouts */
u32 DirectSound_StartDmaTimer(const u16 *timerParams);

/* 0x0805B124: Detiene el temporizador y restaura el estado previo de IME/IE */
void DirectSound_StopDmaTimer(void);

/* 0x0805B168: Ejecuta transferencia directa por hardware DMA3 hacia/desde el bus */
void DirectSound_DmaTransfer(const void *src, void *dst, u32 count);

/* 0x0805B1E8: Lee un bloque de flujo de datos serializados usando DMA3 */
u32 DirectSound_ReadStream(u32 blockIndex, u16 *outData);

/* 0x0805B298: Escribe un bloque serializado de audio/datos usando DMA3 con temporización */
u32 DirectSound_WriteStream(u32 blockIndex, const u16 *inData);

/* 0x0805B374: Verifica la integridad de un bloque escrito leyendo y comparando datos */
u32 DirectSound_VerifyStream(u16 blockIndex, const s16 *expectedData);

/* 0x0805B3CC: Sincroniza un bloque realizando hasta 3 intentos de escritura y verificación */
u32 DirectSound_SyncStream(u16 blockIndex, const void *data, u32 retryCount);

/* 0x0805B40C: Limpieza y relleno rápido de búferes de memoria alineados a 32 bits */
void *DirectSound_FastClear(void *dst, u32 value, u32 size);

/* ========================================================================= */
/* Funciones en src/engine/audio/psg.c (0x0805B468 - 0x0805BCE0)              */
/* ========================================================================= */

/* 0x0805B468: Obtiene el puntero al búfer primario del canal PSG (+0x70C) */
void *Psg_GetChannelBufferOffsetA(void *channel);

/* 0x0805B474: Obtiene el puntero al búfer secundario del canal PSG (+0x50C) */
void *Psg_GetChannelBufferOffsetB(void *channel);

/* 0x0805B480: Configura los límites espaciales/frecuencia de la voz */
void Psg_SetVoiceBounds(void *voice, s32 minVal, s32 maxVal);

/* 0x0805B488: Configura la posición espacial de la voz */
void Psg_SetVoicePosition(void *voice, s32 posX, s32 posY);

/* 0x0805B490: Destruye una voz PSG y opcionalmente libera su memoria */
void Psg_DestroyVoice(void *voice, u32 flags);

/* 0x0805B4B0: Configura los parámetros de tono y modulación de la voz */
void Psg_SetVoicePitch(void *voice, s32 pitch, s32 sweep);

/* 0x0805B538: Obtiene el estado actual de la envolvente de la voz */
u32 Psg_GetVoiceEnvelope(void *voice);

/* 0x0805B610: Calcula el barrido armónico de frecuencia usando tablas ROM */
u32 Psg_CalculateFrequencySweep(void *params);

/* 0x0805BC48: Despacha un callback asociado al estado del canal de audio */
void Psg_DispatchChannelCallback(void *chan, s32 index);

/* 0x0805BCA0: Obtiene el nivel de volumen del canal */
u32 Psg_GetChannelVolume(void *chan);

/* 0x0805BCA4: Obtiene el puntero o estado de actividad del canal */
u32 Psg_GetChannelStatus(void *chan);

/* 0x0805BCD8: Lee un byte del búfer de forma de onda (Wave RAM) del canal */
u8 Psg_ReadChannelWaveRam(void *chan, s32 index);

#ifdef __cplusplus
}
#endif

#endif /* GUARD_ENGINE_DIRECT_SOUND_H */
