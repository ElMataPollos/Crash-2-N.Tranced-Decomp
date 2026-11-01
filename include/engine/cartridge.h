#ifndef GUARD_ENGINE_CARTRIDGE_H
#define GUARD_ENGINE_CARTRIDGE_H

/*
 * include/engine/cartridge.h
 *
 * Definición de tipos y prototipos formales de inicio de sistema,
 * control de hardware, stubs de cartucho y rutinas de nivel de
 * Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Rango de funciones mapeadas (18 en total):
 *   Rango 1: 0x080001a2 a 0x08001e0c (13 funciones)
 *   Rango 2: 0x08015550 a 0x08015ba4 (2 funciones)
 *   Rango 3: 0x080408fc a 0x08043fc8 (3 funciones)
 */

#include "core.h"

/* Estructura oficial de Cabecera de ROM de Game Boy Advance (0x08000000 - 0x080000BF) */
struct CartridgeHeader {
    u32 entryPoint;          /* 0x00: Instrucción de salto ARM (b 0x080000c0) */
    u8  nintendoLogo[156];    /* 0x04: Bitmap del logo de Nintendo */
    u8  gameTitle[12];       /* 0xA0: Título del juego en ASCII ("CRASH2" / "CRASH ADV 2") */
    u8  gameCode[4];         /* 0xAC: Código único ("BK2E", "BK2P", etc.) */
    u8  makerCode[2];        /* 0xB0: Código de desarrollador ("7D" = Vivendi Universal) */
    u8  fixedValue;          /* 0xB2: Valor fijo obligatorio (0x96) */
    u8  mainUnitCode;        /* 0xB3: Unidad principal (0x00 para GBA) */
    u8  deviceType;          /* 0xB4: Tipo de dispositivo (0x00 normal, con DACS/GPIO) */
    u8  reservedArea[7];     /* 0xB5: Reservado por Nintendo */
    u8  softwareVersion;     /* 0xBC: Versión de software (0x00) */
    u8  complementCheck;     /* 0xBD: Checksum de complemento de cabecera */
    u16 checksum;            /* 0xBE: Checksum de cartucho */
};

/* Tipos de memoria de guardado del cartucho */
enum CartridgeBackupType {
    BACKUP_TYPE_NONE = 0,
    BACKUP_TYPE_EEPROM_512B,
    BACKUP_TYPE_EEPROM_8KB,
    BACKUP_TYPE_SRAM_32KB,
    BACKUP_TYPE_FLASH_64KB,
    BACKUP_TYPE_FLASH_128KB
};

/* Información de hardware detectado en el cartucho */
struct CartridgeInfo {
    const struct CartridgeHeader *header;
    u8 backupType;
    bool8 hasRtc;
    bool8 hasGpio;
    u32 romSize;
};

/* =========================================================================
 * RANGO 1: Funciones de Boot y Hardware de Sistema (0x080001a2 - 0x08001e0c)
 * ========================================================================= */

/* 0x080001a2: Generador aleatorio de bajo nivel del sistema (semilla 0x02000000) */
u16 Boot_Rand(void);

/* 0x08000a24: División en punto fijo 24.8 para rutinas de arranque/escalado */
s32 Boot_FixedDiv(s32 numerator, s32 denominator);

/* 0x08001b7c: Consulta de la pista de audio actualmente activa en el contexto de sonido */
u32 Sound_GetCurrentTrack(const void *ctx);

/* 0x08001b84: Consulta del volumen maestro/stream actual */
u32 Sound_GetVolume(const void *ctx);

/* 0x08001b88: Establece el volumen objetivo e inicia la transición */
void Sound_SetTargetVolume(void *ctx, u32 volume);

/* 0x08001b9c: Restablece el volumen del canal a su valor por defecto */
void Sound_ResetVolume(void *ctx);

/* 0x08001bb0: Configura el balance (panning) de canales estéreo */
void Sound_SetPan(void *ctx, u32 pan);

/* 0x08001bc4: Configura el balance estéreo de manera inmediata */
void Sound_SetPanImmediate(void *ctx, u32 pan);

/* 0x08001bd8: Ajusta el tono (pitch) de reproducción y frecuencia de hardware */
void Sound_SetPitch(void *ctx, u32 pitch);

/* 0x08001c1c: Ejecuta o cambia a una pista musical en el reproductor de sonido */
void Sound_PlayTrack(void *ctx, u32 trackId);

/* 0x08001c50: Reanuda la reproducción de sonido tras sincronización con VBlank */
void Sound_Resume(void *ctx);

/* 0x08001c74: Pausa la reproducción de sonido durante transición o espera de VBlank */
void Sound_Pause(void *ctx);

/* 0x08001e0c: Cálculo simétrico de seno y coseno en los 4 cuadrantes por LUT */
void Math_GetSinCos(const s32 *lut, s32 *outX, s32 *outY, u32 angle);

/* =========================================================================
 * RANGO 2: Controladores y Stubs de Nivel Alfombra Mágica (0x08015550 - 0x08015ba4)
 * ========================================================================= */

/* 0x08015550: Verificación de contacto con obstáculos y daño en el vehículo alfombra */
bool8 CarpetPlayer_CheckCollision(void *player);

/* 0x08015ba4: Actualización de física, botones e interacciones del vehículo alfombra */
void CarpetPlayer_Step(void *player);

/* =========================================================================
 * RANGO 3: Controladores y Stubs de Nivel Wakeboard (0x080408fc - 0x08043fc8)
 * ========================================================================= */

/* 0x080408fc: Inicializa el arreglo de 48 sprites de estelas acuáticas / ripples */
void Wakeboard_InitSprites(void *entity);

/* 0x08040cac: Oculta y desactiva las partículas y sprites de estelas acuáticas */
void Wakeboard_HideSprites(void *entity);

/* 0x08043fc8: Stub de ejecución e iteración principal del nivel de wakeboard */
u8 Wakeboard_RunLevel(s32 arg);

/* =========================================================================
 * Funciones de Validación de Cabecera y Hooks de Cartucho / Hardware
 * ========================================================================= */

/* Valida la cabecera ROM de Nintendo y la integridad del cartucho */
bool8 Cartridge_ValidateHeader(const struct CartridgeHeader *header);

/* Detecta el medio de guardado instalado en el cartucho */
u8 Cartridge_DetectBackup(void);

/* Reinicializa los buses del cartucho y hardware de backup */
void Cartridge_Reset(void);

/* Copia de bloques IWRAM/EWRAM al inicio */
void Boot_CopyMemoryBlocks(void);

#endif /* GUARD_ENGINE_CARTRIDGE_H */
