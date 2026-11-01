#ifndef GUARD_GAME_UI_CINEMATIC_H
#define GUARD_GAME_UI_CINEMATIC_H

/*
 * include/game/ui/cinematic.h
 *
 * Definiciones y declaraciones del Director de Cinemáticas y Cámaras de Cutscene.
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Rango ROM asignado: 0x08049000 - 0x0804b800 (35 funciones).
 */

#include "core.h"
#include "engine/gfx/gfx.h"

/* Paquete de sincronización / evento para cinemáticas */
struct cinematic_packet {
    u8 type;
    u8 flags;
    u16 data[2];
    u16 crc;
};

/* Director de cinemáticas y eventos de corte (0x5e0 bytes aprox) */
struct cinematic_director {
    u8 active;
    u8 state;
    u8 pad[2];
    void *vtable;
    void *packetQueue;
    u8 unk_0c[0x10];
    u8 isRunning;
    u8 syncMode;
    u8 pad_1e[2];
    u32 channelMask;
    s32 channelId;
    u8 unk_28[0x24];
    u8 channels[4 * 0x100];
};

/* Cámara cinemática y capas de scroll */
struct camera_cinematic {
    u32 mode;
    void *vtable;
    void *target;
    void *layer0;
    void *layer1;
    void *layer2;
    void *layer3;
    s32 scrollX;
    s32 scrollY;
    s32 maxX;
    s32 maxY;
};

/* =========================================================================
 * Director de Cinemáticas (src/game/ui/cinematic_director.c)
 * Rango ROM: 0x080490a0 - 0x0804a4f0 (24 funciones)
 * ========================================================================= */
u64  CinematicDirector_ConstructQueue(u8 *param_1);
u32  CinematicDirector_DestroyNode(s32 param_1, u32 param_2);
void CinematicDirector_ResetState(u8 *param_1);
u32  CinematicDirector_SetOrientation(void *param_1);
u64  CinematicDirector_GetOrientation(s32 param_1, void *param_2);
u64  CinematicDirector_GetActorPosition(s32 param_1, s32 *param_2);
u64  CinematicDirector_GetActorVelocity(s32 param_1, s32 *param_2);
u32  CinematicDirector_SetupSyncTimer(s32 *param_1);
u32  CinematicDirector_ClearChannels(s32 param_1);
u64  CinematicDirector_BuildPacketCrc(s32 param_1, char param_2, s32 param_3, u16 *param_4, u16 *param_5);
u32  CinematicDirector_EnqueueCommand(s32 param_1, char param_2, u8 param_3, u16 param_4);
void CinematicDirector_FlushCommands(s32 param_1);
u32  CinematicDirector_FreePacketSlot(s32 param_1, s32 param_2);
u32  CinematicDirector_InitPacketPool(s32 param_1);
u64  CinematicDirector_PopParamPacket(s32 param_1, s32 param_2, u16 *param_3);
u32  CinematicDirector_ResetChannelBuffers(s32 param_1);
u32  CinematicDirector_DispatchEvent(s32 param_1, u32 param_2, void *param_3, char param_4);
u32  CinematicDirector_Stop(s32 param_1);
u32  CinematicDirector_Destroy(s32 param_1, u32 param_2);
u32  CinematicDirector_SetActive(s32 param_1, char param_2);
u32  CinematicDirector_SetSyncRate(s32 *param_1, s32 param_2);
u32  CinematicDirector_StartFade(u32 param_1, s32 param_2);
u32  CinematicDirector_SetPaletteBuffer(void *param_1, s32 param_2, u32 param_3);
u32  CinematicDirector_UpdatePaletteSlice(s32 param_1, s32 param_2, u32 param_3);

/* =========================================================================
 * Cámara Cinemática (src/game/level/camera_cinematic.c)
 * Rango ROM: 0x0804a86c - 0x0804b5d4 (11 funciones)
 * ========================================================================= */
u32  CameraCinematic_SetScroll(s32 param_1, s32 param_2, s32 param_3);
u32  CameraCinematic_StepPosition(s32 param_1, s32 param_2, s32 param_3);
u32  CameraCinematic_ClampBounds(s32 param_1, s32 *param_2, s32 *param_3);
u32  CameraCinematic_Destroy(s32 param_1, u32 param_2);
u32  CameraCinematic_TransformLight(s32 param_1);
u64  CameraCinematic_InitArena(s32 *param_1, void *param_2, s32 param_3);
void CameraCinematic_SetKeyframes(s32 param_1, u8 *param_2);
u32  CameraCinematic_FreeArena(s32 *param_1, u32 param_2);
u32  CameraCinematic_RenderFrame(s32 param_1, u8 param_2, void *param_3);
u32  CameraCinematic_ClearBuffer(void);
u64  CameraCinematic_StreamBgTiles(s32 param_1, s32 param_2, s32 param_3);

#endif /* GUARD_GAME_UI_CINEMATIC_H */
