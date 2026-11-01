#ifndef GUARD_GAME_OBJECTS_PLATFORM_H
#define GUARD_GAME_OBJECTS_PLATFORM_H

#include "core.h"
#include "game/entities/moving_sprite.h"
#include "game/entities/ctrl.h"

/* Plataformas, Transportadores, Pads de Salto y Guía de Cámara (Platform, PlatformMover, LaunchPad, CameraLead)
 * Implementa plataformas estáticas, móviles, de caída, giratorias (Flip), rocas destructibles,
 * portales de salida/bonus/ruta de gema, trampolines de impulso y el objeto guía de cámara.
 */

#define PLATFORM_TYPE_STILL         0
#define PLATFORM_TYPE_MOVING        1
#define PLATFORM_TYPE_WARP_EXIT     2
#define PLATFORM_TYPE_WARP_BONUS    3
#define PLATFORM_TYPE_WARP_GEM_PATH 4
#define PLATFORM_TYPE_FALLING       5
#define PLATFORM_TYPE_FLIP          6
#define PLATFORM_TYPE_ROCK          7

#define PLATFORM_KIND_EXIT_PAD      0
#define PLATFORM_KIND_BONUS         1
#define PLATFORM_KIND_SMALL         2
#define PLATFORM_KIND_MEDIUM        3
#define PLATFORM_KIND_LARGE         4
#define PLATFORM_KIND_ROCK          5
#define PLATFORM_KIND_GEM_YELLOW    6
#define PLATFORM_KIND_GEM_BLUE      7
#define PLATFORM_KIND_GEM_GREEN     8
#define PLATFORM_KIND_GEM_RED       9
#define PLATFORM_KIND_GEM_PATH_DONE 10
#define PLATFORM_KIND_FLIP          11

struct platform_mover {
    struct ctrl base;       /* 0x00 */
    s32 rangeX;             /* 0x10 */
    s32 rangeY;             /* 0x14 */
    u8 dirX;                /* 0x18 */
    u8 dirY;                /* 0x19 */
    u8 pad1A[2];
    s32 lastX;              /* 0x1C */
    s32 lastY;              /* 0x20 */
    s32 distX;              /* 0x24 */
    s32 distY;              /* 0x28 */
    u8 active;              /* 0x2C */
    u8 pad2D[3];
    s32 kind;               /* 0x30 */
    u32 timer;              /* 0x34 */
    u32 time;               /* 0x38 */
};

struct platform {
    struct moving_sprite base; /* 0x00 (0x78 bytes) */
    s32 type;                  /* 0x78 */
    u8 exitMirror;             /* 0x7C */
    u8 pad7D[3];
};

struct launch_pad {
    struct moving_sprite base; /* 0x00 (0x78 bytes) */
};

struct camera_lead {
    struct moving_sprite base; /* 0x00 (0x78 bytes) */
    s32 offset;                /* 0x78 */
    s32 targetOffset;          /* 0x7C */
};

/* platform.c */
void Platform_Update(struct platform *self);
u8 Platform_GetExitMirror(struct platform *self);
void Platform_SetExitMirror(struct platform *self, u8 value);
s32 Platform_GetClassId(struct platform *self);
void Platform_Destroy(struct platform *self);
void Platform_ClearVulnerable(struct platform *self);
void Platform_Init(struct platform *self);

/* platform_create.c */
struct platform *Platform_Create(u16 id, u16 x, u16 y, u16 index, s32 kind);

/* platform_contact.c */
s32 Platform_CheckPlayerContact(struct platform *self);

/* platform_collide.c */
void Platform_ResolveCollision(struct platform *self, void *state);

/* platform_mover.c */
void PlatformMover_Update(struct platform_mover *self, struct moving_sprite *part);
void PlatformMover_MovePlayer(struct platform_mover *self, struct moving_sprite *part);
void PlatformMover_SetTargetMotionYFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index);
void PlatformMover_SetTargetMotionXFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index);
void PlatformMover_StartTargetMotionYFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index);
void PlatformMover_StartTargetMotionXFromSet(struct platform_mover *self, struct moving_sprite *part, s32 index);
void PlatformMover_Destroy(struct platform_mover *self);
void PlatformMover_Init(struct platform_mover *self, s32 distX, s32 distY, u8 dirX, u8 dirY, s32 kind);
void PlatformMover_ClearActive(struct platform_mover *self);

/* launch_pad.c */
struct launch_pad *LaunchPad_Spawn(u16 id, u16 x, u16 y, u16 unused);
void LaunchPad_TouchPlayer(struct launch_pad *self);
void LaunchPad_Destroy(struct launch_pad *self);
void LaunchPad_ClearVulnerable(struct launch_pad *self);
void LaunchPad_Init(struct launch_pad *self);

/* camera_lead.c */
void CameraLead_SetUnk32(struct camera_lead *self);
void CameraLead_Reset(struct camera_lead *self);
void CameraLead_Update(struct camera_lead *self);
void CameraLead_Destroy(struct camera_lead *self);
void CameraLead_Init(struct camera_lead *self);
void CameraLead_SetOffset(struct camera_lead *self, s32 v);
s32 CameraLead_GetOffset(struct camera_lead *self);

#endif /* GUARD_GAME_OBJECTS_PLATFORM_H */
