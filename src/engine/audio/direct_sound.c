/*
 * src/engine/audio/direct_sound.c
 *
 * Motor DirectSound DMA y Transferencia Hardware Directa
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1:1 del binario baserom.gba según desensamblado Ghidra.
 * Funciones de la ROM:
 *   - 0x0805B064: DirectSound_ConfigureDmaTimer
 *   - 0x0805B09C: DirectSound_StartDmaTimer
 *   - 0x0805B124: DirectSound_StopDmaTimer
 *   - 0x0805B168: DirectSound_DmaTransfer
 *   - 0x0805B1E8: DirectSound_ReadStream
 *   - 0x0805B298: DirectSound_WriteStream
 *   - 0x0805B374: DirectSound_VerifyStream
 *   - 0x0805B3CC: DirectSound_SyncStream
 *   - 0x0805B40C: DirectSound_FastClear
 */

#include "core.h"
#include "engine/direct_sound.h"
#include "globals.h"

/* Constantes literales y punteros fijos de la ROM / IWRAM */
static const u32 DAT_0805b088 = 0x0200265C; /* Índice del temporizador asignado */
static const u32 DAT_0805b08c = 0x02002664; /* Puntero al registro de control TMxCNT */
static const u32 DAT_0805b090 = 0x04000100; /* REG_TM0CNT_L base */
static const u32 DAT_0805b094 = 0x0805B041; /* Rutina de interrupción de temporizador */

static const u32 DAT_0805b108 = 0x02002668; /* Respaldo de REG_IME */
static const u32 DAT_0805b10c = 0x04000208; /* REG_IME */
static const u32 DAT_0805b110 = 0x02002664; /* Dirección guardada del registro TMxCNT */
static const u32 DAT_0805b114 = 0x04000202; /* REG_IF */
static const u32 DAT_0805b118 = 0x0200265C; /* Índice del temporizador */
static const u32 DAT_0805b11c = 0x02002660; /* Indicador de timeout */
static const u32 DAT_0805b120 = 0x0200265E; /* Contador de ticks de timeout */

static const u32 DAT_0805b154 = 0x04000208; /* REG_IME */
static const u32 DAT_0805b158 = 0x02002664; /* Registro TMxCNT */
static const u32 DAT_0805b15c = 0x04000200; /* REG_IE */
static const u32 DAT_0805b160 = 0x0200265C; /* Índice del temporizador */
static const u32 DAT_0805b164 = 0x02002668; /* Respaldo de REG_IME */

static const u32 DAT_0805b1c8 = 0x04000208; /* REG_IME */
static const u32 DAT_0805b1cc = 0x04000204; /* REG_WAITCNT */
static const u32 DAT_0805b1d0 = 0x0000F8FF; /* Máscara de preservación de WAITCNT */
static const u32 DAT_0805b1d4 = 0x02002670; /* Puntero a configuración activa de driver */
static const u32 DAT_0805b1d8 = 0x040000D4; /* REG_DMA3SAD */
static const u32 DAT_0805b1dc = 0x040000D8; /* REG_DMA3DAD */
static const u32 DAT_0805b1e0 = 0x040000DC; /* REG_DMA3CNT_L / CNT */
static const u32 DAT_0805b1e4 = 0x040000DE; /* REG_DMA3CNT_H */

static const u32 DAT_0805b200 = 0x02002670;
static const u32 DAT_0805b204 = 0x000080FF;
static const u32 DAT_0805b294 = 0x02002670;

static const u32 DAT_0805b2b0 = 0x02002670;
static const u32 DAT_0805b2b4 = 0x000080FF;
static const u32 DAT_0805b2f8 = 0x02002670;
static const u32 DAT_0805b364 = 0x02002670;
static const u32 DAT_0805b368 = 0x087F8454; /* Parámetros de temporizador para escritura */
static const u32 DAT_0805b36c = 0x02002660; /* Indicador de timeout */
static const u32 DAT_0805b370 = 0x0000C001; /* Código de error por timeout */

static const u32 DAT_0805b390 = 0x02002670;
static const u32 DAT_0805b394 = 0x000080FF;

/*
 * 0x0805B064: DirectSound_ConfigureDmaTimer
 * Configura el temporizador de hardware (Timer 0-3) para DirectSound DMA.
 */
u32 DirectSound_ConfigureDmaTimer(u8 timerIndex, void **outIntrFunc)
{
    vu8 *timerSlot = (vu8 *)DAT_0805b088;

    if (timerIndex <= 3) {
        *timerSlot = timerIndex;
        *(vu32 *)DAT_0805b08c = (u32)*timerSlot * 4 + DAT_0805b090;
        *outIntrFunc = (void *)DAT_0805b094;
        return 0;
    }
    return 1;
}

/*
 * 0x0805B09C: DirectSound_StartDmaTimer
 * Prepara e inicia el temporizador asignado, habilitando su interrupción en REG_IE.
 */
u32 DirectSound_StartDmaTimer(const u16 *timerParams)
{
    vu16 *imeReg = (vu16 *)DAT_0805b10c;
    vu16 *timerReg;
    u8 timerIdx;

    *(vu16 *)DAT_0805b108 = *imeReg;
    *imeReg = 0;

    timerReg = *(vu16 **)DAT_0805b110;
    timerReg[1] = 0;

    timerIdx = *(vu8 *)DAT_0805b118;
    *(vu16 *)DAT_0805b114 = (u16)(8 << timerIdx);
    *(vu16 *)(DAT_0805b114 - 2) |= (u16)(8 << timerIdx);

    *(vu8 *)DAT_0805b11c = 0;
    *(vu16 *)DAT_0805b120 = timerParams[0];
    timerReg[0] = timerParams[1];

    *(vu16 **)DAT_0805b110 = timerReg + 1;
    timerReg[1] = timerParams[2];
    *(vu16 **)DAT_0805b110 = timerReg;

    *imeReg = 1;
    return 1;
}

/*
 * 0x0805B124: DirectSound_StopDmaTimer
 * Detiene el temporizador, deshabilita su interrupción y restaura REG_IME.
 */
void DirectSound_StopDmaTimer(void)
{
    vu16 *imeReg = (vu16 *)DAT_0805b154;
    vu16 *timerReg;
    u8 timerIdx;

    *imeReg = 0;

    timerReg = *(vu16 **)DAT_0805b158;
    timerReg[0] = 0;
    *(vu16 **)DAT_0805b158 = timerReg + 1;
    timerReg[1] = 0;
    *(vu16 **)DAT_0805b158 = timerReg;

    timerIdx = *(vu8 *)DAT_0805b160;
    *(vu16 *)DAT_0805b15c &= ~(u16)(8 << timerIdx);
    *imeReg = *(vu16 *)DAT_0805b164;
}

/*
 * 0x0805B168: DirectSound_DmaTransfer
 * Ejecuta una transferencia síncrona por DMA3 configurando WAITCNT y esperando su finalización.
 */
void DirectSound_DmaTransfer(const void *src, void *dst, u32 count)
{
    u16 savedIme;
    u16 waitcntVal;
    struct SoundDriverHardwareConfig *config;
    vu32 *dmaCnt;

    count &= 0xFFFF;
    savedIme = *(vu16 *)DAT_0805b1c8;
    *(vu16 *)DAT_0805b1c8 = 0;

    waitcntVal = *(vu16 *)DAT_0805b1cc & (u16)DAT_0805b1d0;
    config = *(struct SoundDriverHardwareConfig **)DAT_0805b1d4;
    *(vu16 *)DAT_0805b1cc = waitcntVal | config->waitcntMask;

    *(vu32 *)DAT_0805b1d8 = (u32)src;
    *(vu32 *)DAT_0805b1dc = (u32)dst;

    dmaCnt = (vu32 *)DAT_0805b1e0;
    *dmaCnt = count | 0x80000000;

    if (*(vu16 *)((u32)dmaCnt + 2) & 0x8000) {
        while (*(vu16 *)DAT_0805b1e4 & 0x8000) {
            /* Espera activa por finalización de transferencia hardware */
        }
    }

    *(vu16 *)DAT_0805b1c8 = savedIme;
}

/*
 * 0x0805B1E8: DirectSound_ReadStream
 * Lee y deserializa 64 bits de datos desde el bus de cartucho usando DMA3.
 */
u32 DirectSound_ReadStream(u32 blockIndex, u16 *outData)
{
    struct SoundDriverHardwareConfig *config;
    u16 stackBuffer[68];
    u16 *pBuf;
    u16 *pOut;
    u8 addressBits;
    u8 i;
    u8 wordIdx;
    u8 bitIdx;
    u16 accumulated;

    blockIndex &= 0xFFFF;
    config = *(struct SoundDriverHardwareConfig **)DAT_0805b200;

    if (blockIndex >= config->maxBlocks) {
        return DAT_0805b204;
    }

    addressBits = config->addressBits;
    pBuf = stackBuffer + addressBits + 1;

    for (i = 0; i < addressBits; i++) {
        *pBuf = (u16)blockIndex;
        pBuf--;
        blockIndex >>= 1;
    }

    *pBuf = 1;
    pBuf[-1] = 1;

    DirectSound_DmaTransfer(stackBuffer, (void *)0x0D000000, addressBits + 3);
    DirectSound_DmaTransfer((void *)0x0D000000, stackBuffer, 0x44);

    pBuf = stackBuffer + 4;
    pOut = outData + 3;

    for (wordIdx = 0; wordIdx < 4; wordIdx++) {
        accumulated = 0;
        for (bitIdx = 0; bitIdx < 16; bitIdx++) {
            accumulated = (u16)((accumulated << 1) | (*pBuf & 1));
            pBuf++;
        }
        *pOut = accumulated;
        pOut--;
    }

    return 0;
}

/*
 * 0x0805B298: DirectSound_WriteStream
 * Serializa y transfiere un bloque de 64 bits hacia el bus de cartucho por DMA3, monitoreando el bit de ocupado.
 */
u32 DirectSound_WriteStream(u32 blockIndex, const u16 *inData)
{
    struct SoundDriverHardwareConfig *config;
    u16 stackBuffer[82];
    u16 *pBuf;
    u8 addressBits;
    u8 i;
    u8 wordIdx;
    u8 bitIdx;
    u16 currentWord;
    u32 result;

    blockIndex &= 0xFFFF;
    config = *(struct SoundDriverHardwareConfig **)DAT_0805b2b0;

    if (blockIndex >= config->maxBlocks) {
        return DAT_0805b2b4;
    }

    addressBits = config->addressBits;
    pBuf = stackBuffer + addressBits + 66;
    *pBuf = 0;
    pBuf--;

    for (wordIdx = 0; wordIdx < 4; wordIdx++) {
        currentWord = *inData++;
        for (bitIdx = 0; bitIdx < 16; bitIdx++) {
            *pBuf = currentWord;
            pBuf--;
            currentWord >>= 1;
        }
    }

    for (i = 0; i < addressBits; i++) {
        *pBuf = (u16)blockIndex;
        pBuf--;
        blockIndex >>= 1;
    }

    *pBuf = 0;
    pBuf[-1] = 1;

    DirectSound_DmaTransfer(stackBuffer, (void *)0x0D000000, addressBits + 0x43);
    DirectSound_StartDmaTimer((const u16 *)DAT_0805b368);

    result = 0;
    while ((*(vu16 *)0x0D000000 & 1) == 0) {
        if (*(vu8 *)DAT_0805b36c != 0) {
            if ((*(vu16 *)0x0D000000 & 1) == 0) {
                result = DAT_0805b370;
            }
            break;
        }
    }

    DirectSound_StopDmaTimer();
    return result;
}

/*
 * 0x0805B374: DirectSound_VerifyStream
 * Lee de vuelta el bloque indicado y verifica que coincida exactamente con los datos esperados.
 */
u32 DirectSound_VerifyStream(u16 blockIndex, const s16 *expectedData)
{
    struct SoundDriverHardwareConfig *config;
    s16 readBuffer[4];
    u8 i;

    config = *(struct SoundDriverHardwareConfig **)DAT_0805b390;
    if (blockIndex >= config->maxBlocks) {
        return DAT_0805b394;
    }

    DirectSound_ReadStream(blockIndex, (u16 *)readBuffer);

    for (i = 0; i < 4; i++) {
        if (expectedData[i] != readBuffer[i]) {
            return 0x8000;
        }
    }

    return 0;
}

/*
 * 0x0805B3CC: DirectSound_SyncStream
 * Intenta escribir y verificar un bloque hasta 3 veces consecutivas en caso de error.
 */
u32 DirectSound_SyncStream(u16 blockIndex, const void *data, u32 retryCount)
{
    u8 attempt;
    u32 status;

    (void)retryCount;
    status = 0;

    for (attempt = 0; attempt < 3; attempt++) {
        status = DirectSound_WriteStream(blockIndex, (const u16 *)data) & 0xFFFF;
        if (status == 0) {
            status = DirectSound_VerifyStream(blockIndex, (const s16 *)data) & 0xFFFF;
            if (status == 0) {
                break;
            }
        }
    }

    return status;
}

/*
 * 0x0805B40C: DirectSound_FastClear
 * Rellena bloques de memoria con un valor específico usando palabras de 32 bits desenrolladas.
 */
void *DirectSound_FastClear(void *dst, u32 value, u32 size)
{
    u32 *pWord;
    u8 *pByte;
    u32 wordVal;

    pWord = (u32 *)dst;

    if (size > 3 && (((u32)dst & 3) == 0)) {
        value &= 0xFF;
        wordVal = (value << 8) | value;
        wordVal |= (wordVal << 16);

        for (; size > 0x0F; size -= 0x10) {
            pWord[0] = wordVal;
            pWord[1] = wordVal;
            pWord[2] = wordVal;
            pWord[3] = wordVal;
            pWord += 4;
        }

        for (; size > 3; size -= 4) {
            *pWord++ = wordVal;
        }
    }

    pByte = (u8 *)pWord;
    while (size != 0) {
        *pByte++ = (u8)value;
        size--;
    }

    return dst;
}
