/*
 * src/engine/audio/psg.c
 *
 * Motor de Canales PSG (Programmable Sound Generator), Voces y Callbacks Hardware
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1:1 del binario baserom.gba según desensamblado Ghidra.
 * Funciones de la ROM:
 *   - 0x0805B468: Psg_GetChannelBufferOffsetA
 *   - 0x0805B474: Psg_GetChannelBufferOffsetB
 *   - 0x0805B480: Psg_SetVoiceBounds
 *   - 0x0805B488: Psg_SetVoicePosition
 *   - 0x0805B490: Psg_DestroyVoice
 *   - 0x0805B4B0: Psg_SetVoicePitch
 *   - 0x0805B538: Psg_GetVoiceEnvelope
 *   - 0x0805B610: Psg_CalculateFrequencySweep
 *   - 0x0805BC48: Psg_DispatchChannelCallback
 *   - 0x0805BCA0: Psg_GetChannelVolume
 *   - 0x0805BCA4: Psg_GetChannelStatus
 *   - 0x0805BCD8: Psg_ReadChannelWaveRam
 */

#include "core.h"
#include "engine/direct_sound.h"
#include "globals.h"

/* Funciones externas del runtime / motor de juego */
extern void OperatorDelete(void *ptr);
extern void FUN_0803c79c(void);
extern void FUN_08047970(void *target, u32 arg, void *fn);

/* Constantes literales y tablas fijas en ROM */
static const u32 DAT_0805b470 = 0x0000070C; /* Offset al búfer de canal primario */
static const u32 DAT_0805b47c = 0x0000050C; /* Offset al búfer de canal secundario */
static const u32 DAT_0805b4ac = 0x087F84B4; /* Vtable por defecto de voz PSG */

/*
 * 0x0805B468: Psg_GetChannelBufferOffsetA
 * Devuelve el puntero desplazado al búfer primario del canal PSG (+0x70C).
 */
void *Psg_GetChannelBufferOffsetA(void *channel)
{
    return (void *)((int)channel + DAT_0805b470);
}

/*
 * 0x0805B474: Psg_GetChannelBufferOffsetB
 * Devuelve el puntero desplazado al búfer secundario del canal PSG (+0x50C).
 */
void *Psg_GetChannelBufferOffsetB(void *channel)
{
    return (void *)((int)channel + DAT_0805b47c);
}

/*
 * 0x0805B480: Psg_SetVoiceBounds
 * Asigna los límites espaciales o de frecuencia mínimo y máximo para la voz PSG.
 */
void Psg_SetVoiceBounds(void *voice, s32 minVal, s32 maxVal)
{
    struct PsgVoice *v = (struct PsgVoice *)voice;
    v->boundMin = minVal;
    v->boundMax = maxVal;
}

/*
 * 0x0805B488: Psg_SetVoicePosition
 * Configura la posición espacial X, Y de la fuente emisora de sonido.
 */
void Psg_SetVoicePosition(void *voice, s32 posX, s32 posY)
{
    struct PsgVoice *v = (struct PsgVoice *)voice;
    v->posX = posX;
    v->posY = posY;
}

/*
 * 0x0805B490: Psg_DestroyVoice
 * Destructor de voz PSG: restaura la vtable base y libera memoria si la bandera 1 está activa.
 */
void Psg_DestroyVoice(void *voice, u32 flags)
{
    struct PsgVoice *v = (struct PsgVoice *)voice;
    v->vtable = (const void *)DAT_0805b4ac;

    if (flags & 1) {
        OperatorDelete(voice);
    }
}

/*
 * 0x0805B4B0: Psg_SetVoicePitch
 * Configura la frecuencia base de reproducción (pitch) y el barrido (sweep).
 */
void Psg_SetVoicePitch(void *voice, s32 pitch, s32 sweep)
{
    struct PsgVoice *v = (struct PsgVoice *)voice;
    v->pitch = sweep;
    v->sweep = pitch;
}

/*
 * 0x0805B538: Psg_GetVoiceEnvelope
 * Retorna el valor actual del generador de envolvente ADSR de la voz (+0x70).
 */
u32 Psg_GetVoiceEnvelope(void *voice)
{
    struct PsgVoice *v = (struct PsgVoice *)voice;
    return v->envelope;
}

/*
 * 0x0805B610: Psg_CalculateFrequencySweep
 * Modula la frecuencia calculando el desplazamiento armónico en la tabla de frecuencias.
 */
u32 Psg_CalculateFrequencySweep(void *params)
{
    struct PsgSweepParams *p = (struct PsgSweepParams *)params;
    s32 accumShifted = p->accum >> 8;
    s32 sweepIdx = p->index;
    const u8 *tableBase = (const u8 *)p->sweepTable;
    s16 entryOffset = *(const s16 *)(tableBase + (sweepIdx * 12) + 2);
    s32 tableOffset = (s32)entryOffset + accumShifted;

    return p->freqTable[tableOffset];
}

/*
 * 0x0805BC48: Psg_DispatchChannelCallback
 * Extrae el argumento indexado de la tabla de eventos, actualiza el estado e invoca el callback.
 */
void Psg_DispatchChannelCallback(void *chan, s32 index)
{
    void **chanPtrs = (void **)chan;
    u8 *argSource = (u8 *)chanPtrs[0];
    u32 *entryList = *(u32 **)(argSource + 4);
    u32 callbackArg = entryList[index];

    FUN_0803c79c();

    u8 *targetObj = (u8 *)chanPtrs[1];
    u8 *callbackDesc = *(u8 **)(targetObj + 0x0C);
    s16 targetOffset = *(s16 *)(callbackDesc + 0x18);
    void *callbackFn = *(void **)(callbackDesc + 0x1C);

    FUN_08047970(targetObj + targetOffset, callbackArg, callbackFn);
}

/*
 * 0x0805BCA0: Psg_GetChannelVolume
 * Retorna el nivel de volumen o ganancia fijado para el canal PSG (+0x20).
 */
u32 Psg_GetChannelVolume(void *chan)
{
    struct PsgChannel *c = (struct PsgChannel *)chan;
    return c->volume;
}

/*
 * 0x0805BCA4: Psg_GetChannelStatus
 * Retorna el puntero al objeto activo o estado de procesamiento del canal (+0x04).
 */
u32 Psg_GetChannelStatus(void *chan)
{
    struct PsgChannel *c = (struct PsgChannel *)chan;
    return (u32)c->targetObject;
}

/*
 * 0x0805BCD8: Psg_ReadChannelWaveRam
 * Lee una muestra de forma de onda del búfer Wave RAM del canal PSG (+0xE0 + index).
 */
u8 Psg_ReadChannelWaveRam(void *chan, s32 index)
{
    struct PsgChannel *c = (struct PsgChannel *)chan;
    return c->waveRam[index];
}
