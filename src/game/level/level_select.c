/*
 * src/game/level/level_select.c
 *
 * Módulo de Menú de Selección de Nivel, Portales y Coleccionables del Hub
 * Vicarious Visions GBA Engine - Crash Bandicoot 2: N-Tranced
 * Rango ROM: 0x08012CD8 - 0x08013D50 (Funciones 0x08012cd8 a 0x08013cf4)
 *
 * Responsabilidades:
 * - Detección de colisiones y atracción de vidas extras y frutas Wumpa hacia el HUD.
 * - Simulación de parábolas y física de salto de partículas de portales temporales.
 * - Instanciación y renderizado de emisores de luz y efectos afines de portales.
 * - Máquina de estados de transición de entrada/salida de fases (Fade y carga del nivel).
 */

#include "game/level/world_map.h"
#include "engine/sys/memory.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/gfx/fade.h"
#include "engine/util/util.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* Punteros globales del motor en memoria IWRAM */
#define PTR_PLAYER_E88           (*(void **)0x02000e88)
#define PTR_HUD_CONTEXT_1F4      (*(void **)0x020001f4)
#define PTR_AUDIO_CONTEXT_E6c    (*(void **)0x02000e6c)
#define PTR_SPRITE_BANKS_E80     (*(void **)0x02000e80)
#define PTR_FG_ANIM_QUEUE_EBC    (*(void **)0x02000ebc)
#define PTR_BG_ANIM_QUEUE_EC4    (*(void **)0x02000ec4)
#define PTR_ENTITY_CALLBACKS_ED0 (*(void **)0x02000ed0)

/* Vtables y tablas de constantes en ROM */
static const void *const sPickupVtable   = (const void *)0x087f8b34;
static const void *const sParticleVtable = (const void *)0x087f8bc4;
static const void *const sEmitterVtable  = (const void *)0x087f8c54;

static const s32 sHopWidths[3] = { 0x300, 0, 0x200 };
static const s16 *const sHopSineTable = (const s16 *)0x081cd704;

/* Funciones externas del motor */
extern void OperatorDelete(void *ptr);
extern void *OperatorNew(u32 size);
extern void SpriteObj_Construct_60(struct sprite_obj *obj);
extern void *SpriteObj_GetFrame(void *bankSet, u32 bankId);
extern void Sprite_ResetStepTimer(struct sprite_obj *obj);
extern void Sprite_ResetFrame(struct sprite_obj *obj);
extern void Sprite_SetAnimDone(struct sprite_obj *obj, u32 done);
extern void Sprite_GetFrameBox0(struct aabb *box, struct sprite_obj *obj);
extern void Sprite_GetFrameBox1(struct aabb *box, struct sprite_obj *obj);
extern u8   AabbOverlaps(const struct aabb *a, const struct aabb *b);
extern void BrightnessFade_IsActive(void *audioContext, u32 sfxId, u32 volume);
extern void SpriteObj_WorldToScreen(struct sprite_obj *obj, s32 wx, s32 wy, s32 *sx, s32 *sy);
extern void SubmarineHUD_SetCounterActive(void *hud);
extern void SubmarineHUD_SetWumpaActive(void *hud);
extern s32  FUN_08000a24(s32 delta, s32 speed);
extern void AnimQueue_PushEntity(void *queue, struct sprite_obj *obj);
extern void Sprite_UpdateAndDraw(struct sprite_obj *obj);
extern void SpriteObj_SetVisible(struct sprite_obj *obj);
extern void DynEntity_DispatchCallbacks(void *callbacks, u32 flags, void *entity, u32 action, u32 param);
extern int  rand(void);

/*
 * 0x08012cd8: LevelSelect_OperatorDelete
 * Función envoltorio para destrucción segura de instancias dinámicas del menú.
 */
void LevelSelect_OperatorDelete(void *ptr, u32 flags)
{
    if ((flags & 1) != 0) {
        OperatorDelete(ptr);
    }
}

/*
 * 0x08012cf0: LevelSelect_ResetState
 * Restablece los contadores de fases y estado del menú de selección.
 */
void LevelSelect_ResetState(struct LevelSelectMenuState *state)
{
    state->entryCount = 0;
    state->active = 0;
}

/*
 * 0x08012cf8: LevelSelect_CheckLifeOverlap
 * Detecta si el jugador hace contacto con un ítem de vida extra en el hub/selector.
 */
void LevelSelect_CheckLifeOverlap(struct MapPickup *pickup)
{
    void *player = PTR_PLAYER_E88;
    struct aabb boxPickup;
    struct aabb boxPlayer;

    if (((pickup->animDone == 0) || (pickup->timer > 0x16) || (*((s8 *)((uintptr_t)player + 0xA8)) == 1)) &&
        ((pickup->base.flags & 8) == 0) &&
        ((pickup->base.flags & 4) != 0)) {

        Sprite_GetFrameBox0(&boxPickup, &pickup->base);
        Sprite_GetFrameBox0(&boxPlayer, (struct sprite_obj *)player);

        if (AabbOverlaps(&boxPlayer, &boxPickup) != 0) {
            pickup->base.flags |= 8;
            LevelSelect_SendLifeToHud(pickup, 0);
        }
    }
}

/*
 * 0x08012d70: LevelSelect_SendLifeToHud
 * Activa la animación de vuelo parabólico de la vida extra hacia el HUD.
 */
void LevelSelect_SendLifeToHud(struct MapPickup *pickup, s8 mode)
{
    s32 targetX;
    s32 targetY;
    s32 screenX;
    s32 screenY;

    BrightnessFade_IsActive(PTR_AUDIO_CONTEXT_E6c, 0x0F, 0x100);
    pickup->scale = 0xA0;

    if (mode == 0) {
        targetX = 0xB400;
        targetY = 0x0C00;
        pickup->flyMode = 1;
        SubmarineHUD_SetCounterActive(PTR_HUD_CONTEXT_1F4);
    } else {
        u32 r = (u32)rand();
        pickup->direction = (u8)(r & 1);

        if ((r & 1) == 0) {
            targetX = ((r & 0x7F) + 0x24) << 8;
        } else if ((r & 2) == 0) {
            targetX = (0xEB - (r & 0x3F)) << 8;
        } else {
            targetX = ((r & 0x3F) + 5) << 8;
        }

        targetY = ((r & 0x1F) + 0x10) << 8;
        pickup->flyMode = 2;
    }

    pickup->base.flags |= 0x10;
    pickup->inFly = 1;

    SpriteObj_WorldToScreen(&pickup->base, pickup->base.x >> 8, pickup->base.y >> 8, &screenX, &screenY);
    pickup->base.x = screenX << 8;
    pickup->velX = -FUN_08000a24((screenX << 8) - targetX, 0x1400);

    pickup->base.y = screenY << 8;
    pickup->velY = -FUN_08000a24((screenY << 8) - targetY, 0x1400);
}

/*
 * 0x08013154: LevelSelect_InitPickup
 * Inicializa los campos de estado del coleccionable del hub.
 */
void LevelSelect_InitPickup(struct MapPickup *pickup)
{
    pickup->state = 0;
}

/*
 * 0x0801315c: LevelSelect_ConstructPickup
 * Constructor del objeto de sprite para coleccionables del menú.
 */
struct MapPickup *LevelSelect_ConstructPickup(struct MapPickup *pickup)
{
    SpriteObj_Construct_60(&pickup->base);
    pickup->base.vtable = sPickupVtable;
    LevelSelect_InitPickup(pickup);
    return pickup;
}

/*
 * 0x080131dc: LevelSelect_CheckWumpaOverlap
 * Comprueba colisión entre Crash (cuerpo o ataque de giro) y una fruta Wumpa.
 */
void LevelSelect_CheckWumpaOverlap(struct MapPickup *pickup)
{
    void *player = PTR_PLAYER_E88;
    struct aabb boxPickup;
    struct aabb boxPlayer;

    if (((pickup->animDone == 0) || (pickup->timer > 0x16) || (*((s8 *)((uintptr_t)player + 0xA8)) == 1)) &&
        ((pickup->base.flags & 8) == 0) &&
        ((pickup->base.flags & 4) != 0)) {

        Sprite_GetFrameBox0(&boxPickup, &pickup->base);

        if (*((s8 *)((uintptr_t)player + 0x0A)) == 0x16) {
            Sprite_GetFrameBox1(&boxPlayer, (struct sprite_obj *)player);
            if (AabbOverlaps(&boxPlayer, &boxPickup) != 0) {
                pickup->base.flags |= 8;
                LevelSelect_SendWumpaToHud(pickup, 1);
                BrightnessFade_IsActive(PTR_AUDIO_CONTEXT_E6c, 7, 0x80);
            }
        } else {
            Sprite_GetFrameBox0(&boxPlayer, (struct sprite_obj *)player);
            if (AabbOverlaps(&boxPlayer, &boxPickup) != 0) {
                pickup->base.flags |= 8;
                LevelSelect_SendWumpaToHud(pickup, 0);
            }
        }
    }
}

/*
 * 0x08013294: LevelSelect_SendWumpaToHud
 * Lanza la fruta Wumpa hacia el contador de Wumpas en el HUD con trayectoria parabólica.
 */
void LevelSelect_SendWumpaToHud(struct MapPickup *pickup, s8 mode)
{
    s32 targetX;
    s32 targetY;
    s32 screenX;
    s32 screenY;
    s32 frameIndex;

    BrightnessFade_IsActive(PTR_AUDIO_CONTEXT_E6c, 0x10, 0x100);

    if (mode == 0) {
        targetX = 0x1000;
        targetY = 0x1000;
        pickup->flyMode = 1;
        SubmarineHUD_SetWumpaActive(PTR_HUD_CONTEXT_1F4);
    } else {
        u32 r = (u32)rand();
        pickup->direction = (u8)(r & 1);

        if ((r & 1) == 0) {
            targetX = ((r & 0x7F) + 0x24) << 8;
        } else if ((r & 2) == 0) {
            targetX = (0xEB - (r & 0x3F)) << 8;
        } else {
            targetX = ((r & 0x3F) + 5) << 8;
        }

        pickup->flyMode = 2;
        targetY = ((r & 0x1F) + 0x10) << 8;
    }

    pickup->scale = 0xA0;

    frameIndex = 0;
    if (pickup->base.bank->anims[pickup->base.animId].frameCount == 0) {
        frameIndex = -1;
    }
    pickup->base.frame = frameIndex;

    pickup->inFly = 1;
    pickup->base.flags |= 0x10;

    SpriteObj_WorldToScreen(&pickup->base, pickup->base.x >> 8, pickup->base.y >> 8, &screenX, &screenY);
    pickup->base.x = screenX << 8;
    pickup->velX = -FUN_08000a24((screenX << 8) - targetX, 0x1400);

    pickup->base.y = screenY << 8;
    pickup->velY = -FUN_08000a24((screenY << 8) - targetY, 0x1400);
}

/*
 * 0x08013548: LevelSelect_SpawnParticle
 * Instancia una partícula de efecto visual para portales interdimensionales.
 */
struct MapParticle *LevelSelect_SpawnParticle(u16 id, u32 x, u32 y, u32 layer)
{
    struct MapParticle *particle;
    s32 frameIndex;

    particle = (struct MapParticle *)OperatorNew(sizeof(struct MapParticle));
    SpriteObj_Construct_60(&particle->base);
    particle->base.vtable = sParticleVtable;
    LevelSelect_InitParticle(particle);

    particle->base.id = id;
    particle->base.x = (s32)((x & 0xFFFF) << 8);
    particle->base.y = (s32)((y & 0xFFFF) << 8);
    particle->startX = particle->base.x;
    particle->startY = particle->base.y;

    if ((layer & 0xFFFF) == 0xFFFF) {
        AnimQueue_PushEntity(PTR_BG_ANIM_QUEUE_EC4, &particle->base);
    } else {
        AnimQueue_PushEntity(PTR_FG_ANIM_QUEUE_EBC, &particle->base);
    }

    particle->base.bank = SpriteObj_GetFrame(PTR_SPRITE_BANKS_E80, 0x1B);
    particle->base.animId = 1;
    Sprite_ResetStepTimer(&particle->base);
    Sprite_ResetFrame(&particle->base);
    Sprite_SetAnimDone(&particle->base, 0);

    frameIndex = 0;
    if (particle->base.bank->anims[particle->base.animId].frameCount == 0) {
        frameIndex = -1;
    }
    particle->base.frame = frameIndex;

    particle->base.flags &= ~0x30;
    particle->hopCounter = 0;
    particle->mode = 0;
    particle->phase = 0;

    return particle;
}

/*
 * 0x0801370c: LevelSelect_StartParticlePayout
 * Activa el ciclo de dispersión de partículas tras completar un objetivo.
 */
void LevelSelect_StartParticlePayout(struct MapParticle *particle)
{
    particle->state = 3;
    particle->hopCounter = 10;
}

/*
 * 0x0801371c: LevelSelect_UpdateParticleHop
 * Modula la altura y posición de salto de la partícula según tabla senoidal.
 */
void LevelSelect_UpdateParticleHop(struct MapParticle *particle)
{
    s32 yOffset = FixedMul((s32)sHopSineTable[particle->phase * 2], 0x3000);
    s32 xOffset;
    u8 mode;

    particle->base.y = particle->startY - yOffset;

    xOffset = FixedMul((s32)sHopSineTable[particle->phase], sHopWidths[particle->mode - 1]);
    mode = particle->mode;

    if (mode == PARTICLE_MODE_HOP_LEFT) {
        particle->base.x = particle->startX - xOffset;
    } else if (mode == PARTICLE_MODE_HOP_RIGHT) {
        particle->base.x = particle->startX + xOffset;
    } else {
        particle->base.x = particle->startX;
    }
}

/*
 * 0x080137dc: LevelSelect_InitParticle
 * Restablece las banderas de renderizado de la partícula.
 */
void LevelSelect_InitParticle(struct MapParticle *particle)
{
    particle->base.flags |= 0x40;
    particle->state = 0;
}

/*
 * 0x080137ec: LevelSelect_ConstructParticle
 * Constructor del objeto de sprite para partículas de portales.
 */
struct MapParticle *LevelSelect_ConstructParticle(struct MapParticle *particle)
{
    SpriteObj_Construct_60(&particle->base);
    particle->base.vtable = sParticleVtable;
    LevelSelect_InitParticle(particle);
    return particle;
}

/*
 * 0x0801386c: LevelSelect_SetParticleMode
 * Asigna el modo de movimiento de la partícula y reinicia su fase.
 */
void LevelSelect_SetParticleMode(struct MapParticle *particle, s32 mode)
{
    particle->mode = (u8)mode;
    particle->phase = 0;

    if (mode == PARTICLE_MODE_PAYOUT) {
        LevelSelect_StartParticlePayout(particle);
    }
}

/*
 * 0x08013894: LevelSelect_DrawParticle
 * Dibuja la partícula si se encuentra dentro del rango visible respecto al jugador.
 */
void LevelSelect_DrawParticle(struct MapParticle *particle)
{
    void *player = PTR_PLAYER_E88;
    s32 px = *((s32 *)((uintptr_t)player + 0x00)) >> 8;
    s32 py = *((s32 *)((uintptr_t)player + 0x04)) >> 8;
    s32 dx = px - (particle->base.x >> 8);
    s32 dy;

    if (dx < 0) dx = -dx;

    if (dx < 0x181) {
        dy = py - (particle->base.y >> 8);
        if (dy < 0) dy = -dy;

        if (dy < 0x181) {
            Sprite_UpdateAndDraw(&particle->base);
            return;
        }
    }

    SpriteObj_SetVisible(&particle->base);
}

/*
 * 0x080138e0: LevelSelect_SpawnPortalEmitter
 * Instancia un emisor de halo de luz para portales interdimensionales.
 */
struct PortalEmitter *LevelSelect_SpawnPortalEmitter(u16 id, u32 x, u32 y)
{
    struct PortalEmitter *emitter;

    emitter = (struct PortalEmitter *)OperatorNew(sizeof(struct PortalEmitter));
    SpriteObj_Construct_60(&emitter->base);
    emitter->base.vtable = sEmitterVtable;
    LevelSelect_PortalEmitterStub(emitter);

    emitter->base.id = id;
    emitter->base.x = (s32)((x & 0xFFFF) << 8);
    emitter->base.y = (s32)((y & 0xFFFF) << 8);

    return emitter;
}

/*
 * 0x0801392c: LevelSelect_PortalEmitterStub
 * Retorno nulo auxiliar de emisor de portal.
 */
void LevelSelect_PortalEmitterStub(struct PortalEmitter *emitter)
{
    (void)emitter;
}

/*
 * 0x08013cf4: LevelSelect_UpdatePortalTransition
 * Gestiona el fundido sonoro y la animación del vórtice al iniciar la teletransportación.
 */
void LevelSelect_UpdatePortalTransition(struct LevelPortalTrigger *trigger)
{
    struct sprite_obj *target = trigger->targetSprite;

    if (trigger->active == 0) {
        if ((*((s8 *)((uintptr_t)target + 0x98)) != 0) &&
            ((*((u32 *)((uintptr_t)target + 0x9C)) & 4) != 0)) {

            BrightnessFade_IsActive(PTR_AUDIO_CONTEXT_E6c, 0x37, 0x100);
            trigger->active = 1;

            {
                u32 count = target->bank->anims[target->animId].frameCount;
                s32 frame = 1;
                if (count < 2) {
                    frame = (s32)count - 1;
                }
                target->frame = frame;
            }

            DynEntity_DispatchCallbacks(PTR_ENTITY_CALLBACKS_ED0,
                                        *((u32 *)((uintptr_t)target + 0x10)),
                                        target,
                                        4,
                                        0);
        }
    } else {
        if (*((s8 *)((uintptr_t)target + 0x98)) == 0) {
            s32 frame = 0;
            trigger->active = 0;

            if (target->bank->anims[target->animId].frameCount == 0) {
                frame = -1;
            }
            target->frame = frame;

            BrightnessFade_IsActive(PTR_AUDIO_CONTEXT_E6c, 0x36, 0x100);
        }
    }
}
