#include "core.h"
#include "engine/cartridge.h"
#include "engine/sys/system.h"
#include "engine/sys/irq.h"

/*
 * src/engine/sys/boot_stubs.c
 *
 * Funciones de bajo nivel de Boot, Inicio del Sistema / Crt0,
 * inicialización y control de hardware de sonido y matemáticas de rotación.
 *
 * Funciones mapeadas y verificadas en Ghidra:
 *   - 0x080001a2: Boot_Rand
 *   - 0x08000a24: Boot_FixedDiv
 *   - 0x08001b7c: Sound_GetCurrentTrack
 *   - 0x08001b84: Sound_GetVolume
 *   - 0x08001b88: Sound_SetTargetVolume
 *   - 0x08001b9c: Sound_ResetVolume
 *   - 0x08001bb0: Sound_SetPan
 *   - 0x08001bc4: Sound_SetPanImmediate
 *   - 0x08001bd8: Sound_SetPitch
 *   - 0x08001c1c: Sound_PlayTrack
 *   - 0x08001c50: Sound_Resume
 *   - 0x08001c74: Sound_Pause
 *   - 0x08001e0c: Math_GetSinCos
 */

extern s32  __divsi3(s32 a, s32 b);
extern void Sound_InitDriver(void *ctx, u32 trackId);
extern void LevelTransition_ResumeAudio(void);
extern void LevelTransition_PauseAudio(void);
extern void LevelTransition_VBlankHandler(void);

/* Símbolos del linker para secciones de memoria */
extern u8 __iwram_lma[];
extern u8 __iwram_start[];
extern u8 __iwram_end[];

extern u8 __ewram_lma[];
extern u8 __ewram_start[];
extern u8 __ewram_end[];

/* 0x080001a2: Generador aleatorio de bajo nivel de inicio del sistema */
u16 Boot_Rand(void)
{
    vu32 *pSeed = (vu32 *)0x02000000;
    u32 seed = *pSeed;
    seed = seed * 0x41C64E6D + 0x3039;
    *pSeed = seed;
    return (u16)(seed >> 4);
}

/* 0x08000a24: División en punto fijo 24.8 para cálculos de inicio */
s32 Boot_FixedDiv(s32 numerator, s32 denominator)
{
    return __divsi3(numerator << 8, denominator);
}

/* 0x08001b7c: Obtener pista activa del contexto de audio */
u32 Sound_GetCurrentTrack(const void *ctx)
{
    return *(const u32 *)((const u8 *)ctx + 8);
}

/* 0x08001b84: Obtener volumen de reproducción */
u32 Sound_GetVolume(const void *ctx)
{
    return *(const u32 *)((const u8 *)ctx + 0x20);
}

/* 0x08001b88: Establecer volumen objetivo */
void Sound_SetTargetVolume(void *ctx, u32 volume)
{
    *(u32 *)((u8 *)ctx + 0x28) = volume;
    *(u8 *)((u8 *)ctx + 0x52) = 0;
    *(u8 *)((u8 *)ctx + 0x53) = 1;
}

/* 0x08001b9c: Restablecer volumen base */
void Sound_ResetVolume(void *ctx)
{
    *(u32 *)((u8 *)ctx + 0x28) = *(const u32 *)((const u8 *)ctx + 0x20);
    *(u8 *)((u8 *)ctx + 0x52) = 1;
    *(u8 *)((u8 *)ctx + 0x53) = 0;
}

/* 0x08001bb0: Configurar paneo estéreo gradual */
void Sound_SetPan(void *ctx, u32 pan)
{
    *(u32 *)((u8 *)ctx + 0x1c) = pan;
    *(u8 *)((u8 *)ctx + 0x50) = 0;
    *(u8 *)((u8 *)ctx + 0x51) = 1;
}

/* 0x08001bc4: Configurar paneo estéreo inmediato */
void Sound_SetPanImmediate(void *ctx, u32 pan)
{
    *(u32 *)((u8 *)ctx + 0x1c) = pan;
    *(u8 *)((u8 *)ctx + 0x50) = 1;
    *(u8 *)((u8 *)ctx + 0x51) = 0;
}

/* 0x08001bd8: Ajustar tono/frecuencia del canal */
void Sound_SetPitch(void *ctx, u32 pitch)
{
    *(u32 *)((u8 *)ctx + 0x30) = pitch;
    if (*(const s32 *)((const u8 *)ctx + 4) == 1) {
        *(s16 *)((u8 *)ctx + 0x64) = (s16)pitch;
    }
}

/* 0x08001c1c: Reproducir pista musical */
void Sound_PlayTrack(void *ctx, u32 trackId)
{
    if (*(const s32 *)((const u8 *)ctx + 4) == 1) {
        if (trackId != *(const u32 *)((const u8 *)ctx + 8) &&
            trackId != *(const u32 *)((const u8 *)ctx + 0xc)) {
            *(u32 *)((u8 *)ctx + 0xc) = trackId;
            Sound_SetTargetVolume(ctx, 0);
        }
    } else {
        Sound_InitDriver(ctx, trackId);
    }
}

/* 0x08001c50: Reanudar audio tras VBlank */
void Sound_Resume(void *ctx)
{
    if (*(const s32 *)((const u8 *)ctx + 4) == 2) {
        FrameLimiter_WaitForVBlank();
        LevelTransition_ResumeAudio();
        *(s32 *)((u8 *)ctx + 4) = 1;
    }
}

/* 0x08001c74: Pausar audio y esperar VBlank */
void Sound_Pause(void *ctx)
{
    if (*(const s32 *)((const u8 *)ctx + 4) == 1) {
        *(s32 *)((u8 *)ctx + 4) = 2;
        FrameLimiter_WaitForVBlank();
        LevelTransition_VBlankHandler();
        LevelTransition_PauseAudio();
    }
}

/* 0x08001e0c: Seno y coseno por tabla simétrica en 4 cuadrantes */
void Math_GetSinCos(const s32 *lut, s32 *outX, s32 *outY, u32 angle)
{
    s32 quadrant = ((s32)angle >> 8) & 3;
    u32 idx = angle & 0xFF;
    s32 valX;

    if (quadrant == 1) {
        *outY = *(const s32 *)((const u8 *)lut + 0x400 + idx * 4);
        valX = -*(const s32 *)((const u8 *)lut + idx * 4);
    } else if (quadrant < 2) {
        if (quadrant != 0) {
            return;
        }
        *outY = *(const s32 *)((const u8 *)lut + idx * 4);
        valX = *(const s32 *)((const u8 *)lut + 0x400 + idx * 4);
    } else if (quadrant == 2) {
        *outY = -*(const s32 *)((const u8 *)lut + idx * 4);
        valX = -*(const s32 *)((const u8 *)lut + 0x400 + idx * 4);
    } else {
        if (quadrant != 3) {
            return;
        }
        *outY = -*(const s32 *)((const u8 *)lut + 0x400 + idx * 4);
        valX = *(const s32 *)((const u8 *)lut + idx * 4);
    }
    *outX = valX;
}

/* Rutina de copia de secciones IWRAM y EWRAM al inicializar la consola */
void Boot_CopyMemoryBlocks(void)
{
    u32 iwramSize = (u32)(__iwram_end - __iwram_start);
    if (iwramSize != 0) {
        MemCopy32(__iwram_start, __iwram_lma, iwramSize);
    }

    u32 ewramSize = (u32)(__ewram_end - __ewram_start);
    if (ewramSize != 0) {
        MemCopy32(__ewram_start, __ewram_lma, ewramSize);
    }
}
