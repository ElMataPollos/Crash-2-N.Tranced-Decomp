#include "core.h"
#include "engine/cartridge.h"
#include "engine/sys/system.h"
#include "engine/sys/key_input.hpp"
#include "game/vehicles/carpet.h"

/*
 * src/engine/sys/cartridge.c
 *
 * Detección de GPIO/EEPROM/RTC, validación de cabecera ROM,
 * hooks de reinicio de cartucho y stubs de nivel (Alfombra Mágica y Wakeboard).
 *
 * Funciones mapeadas y verificadas en Ghidra:
 *   - 0x08015550: CarpetPlayer_CheckCollision
 *   - 0x08015ba4: CarpetPlayer_Step
 *   - 0x080408fc: Wakeboard_InitSprites
 *   - 0x08040cac: Wakeboard_HideSprites
 *   - 0x08043fc8: Wakeboard_RunLevel
 */

/* Punteros globales de hardware y sistema en EWRAM */
#define PTR_KEY_INPUT_18        (*(vu32 *)0x02000018)
#define PTR_SOUND_CTX_E6C       (*(void **)0x02000e6c)
#define PTR_GLOBAL_CTX_E70      (*(void **)0x02000e70)
#define PTR_ACTOR_CTX_E88       (*(void **)0x02000e88)
#define PTR_SYS_CTX_E8C         (*(void **)0x02000e8c)
#define PTR_KEY_CTX_EA0         (*(void **)0x02000ea0)
#define PTR_SPRITE_FRAME_E80    (*(void **)0x02000e80)
#define PTR_ANIM_QUEUE_EC0      (*(void **)0x02000ec0)

/* Literales de dirección en ROM */
#define DAT_08015c14    ((const vu32 *)0x02000018)
#define DAT_08015c18    ((void * const *)0x02000e6c)
#define DAT_08015cb0    ((void * const *)0x02000e6c)
#define DAT_08015cb4    ((void * const *)0x02000e70)
#define DAT_08015d58    ((void * const *)0x02000e88)
#define DAT_08015d5c    ((void * const *)0x02000e8c)
#define DAT_08015d60    ((void * const *)0x02000ea0)
#define DAT_08015e1c    ((void * const *)0x02000e70)

#define DAT_0804099c    0x0000ffff
#define DAT_080409a0    ((void * const *)0x02000e80)
#define DAT_080409a4    ((void * const *)0x02000ec0)

/* Declaraciones externas auxiliares */
extern void _call_via_r2(void *obj, u32 arg1, u32 func_ptr);
extern void _call_via_r3(void *obj, u32 arg1, u32 arg2, u32 func_ptr);
extern void BrightnessFade_IsActive(void *ctx, u32 param1, u32 param2);
extern void IntroLogos_TriggerUniversalFade(void *player);
extern bool8 MagmaSphere_GetControlFlags(void *ctx);
extern void *DynEntity_SpawnRelative(void *ctx, u32 type, u32 p1, u32 p2, u32 p3, u32 p4, void *parent);
extern u8   KeyInput_GetDpadDirection(void *ctx);
extern void MagmaSphere_GetPhysicsMode(void *ctx);
extern void IntroLogos_StepSequence(void *player);

extern void *SpriteObj_Create_60(u32 classId, u32 p1, u32 p2, u32 p3);
extern void *SpriteObj_GetFrame(void *bank, u32 frameIdx);
extern void Sprite_ResetStepTimer(void *sprite);
extern void Sprite_ResetFrame(void *sprite);
extern void Sprite_SetAnimDone(void *sprite, u32 done);
extern void AnimQueue_PushEntity(void *queue, void *entity);

extern void *OperatorNew(u32 size);
extern void *Wakeboard_Destroy(void *mem, void *arg);
extern u32  Wakeboard_LevelLoop(void);
extern void Wakeboard_Cleanup(void *obj, s32 mode);

/* =========================================================================
 * 0x08015550: CarpetPlayer_CheckCollision
 * Verificación de impacto y colisión de obstáculos para la alfombra voladora
 * ========================================================================= */
bool8 CarpetPlayer_CheckCollision(void *player)
{
    u8 *p = (u8 *)player;
    u8 *sub = *(u8 **)(p + 0x10);

    if ((sub[0x88] & 8) == 0) {
        u8 *ctrl = *(u8 **)(p + 0xc);
        if (sub[0x89] > 2) {
            s16 off1 = *(s16 *)(ctrl + 0x28);
            _call_via_r2(p + off1, 0x1a, *(u32 *)(ctrl + 0x2c));
            {
                u8 *c60 = ctrl + 0x60;
                s16 off2 = *(s16 *)c60;
                _call_via_r3(p + off2, *(u32 *)(p + 0x10), 0x1a, *(u32 *)(c60 + 4));
            }
        } else {
            s16 off1 = *(s16 *)(ctrl + 0x28);
            _call_via_r2(p + off1, 0x1c, *(u32 *)(ctrl + 0x2c));
        }
        p[0x32] = 0;
        p[0x30] = 1;
        p[0x28] = 4;
        return TRUE;
    }
    return FALSE;
}

/* =========================================================================
 * 0x08015ba4: CarpetPlayer_Step
 * Ciclo principal de actualización de movimiento y controles de la alfombra
 * ========================================================================= */
void CarpetPlayer_Step(void *player)
{
    u8 *p = (u8 *)player;
    u32 uVar4 = *DAT_08015c14;
    u32 uVar5;
    u8 *ctrl;
    u8 bVar3;

    if (CarpetPlayer_CheckCollision(player)) {
        return;
    }

    if ((uVar4 & 0x10000) != 0) {
        BrightnessFade_IsActive(*DAT_08015c18, 0x23, 0x100);
        ctrl = *(u8 **)(p + 0xc);
        _call_via_r2(p + *(s16 *)(ctrl + 0x28), 5, *(u32 *)(ctrl + 0x2c));
        _call_via_r3(p + *(s16 *)(ctrl + 0x60), *(u32 *)(p + 0x10), 0x13, *(u32 *)(ctrl + 0x64));
        *(u32 *)(p + 0x18) = 0;
        p[0x32] = 0;
        p[0x30] = 1;
        p[0x28] = 7;
        return;
    }

    uVar5 = (uVar4 >> 16) & 2;
    if ((uVar4 & 0x20000) != 0) {
        IntroLogos_TriggerUniversalFade(player);
        return;
    }

    if (((uVar4 & 0x1000000) != 0) || ((uVar4 & 0x300) == 0x300)) {
        BrightnessFade_IsActive(*DAT_08015cb0, 0x15, 0x100);
        if (!MagmaSphere_GetControlFlags(*DAT_08015cb4) || ((uVar4 & 0x200) == 0)) {
            ctrl = *(u8 **)(p + 0xc);
            _call_via_r2(p + *(s16 *)(ctrl + 0x28), 0xc, *(u32 *)(ctrl + 0x2c));
            _call_via_r3(p + *(s16 *)(ctrl + 0x60), *(u32 *)(p + 0x10), 0xf, *(u32 *)(ctrl + 0x64));
            *(u32 *)(p + 0x18) = 0;
            *(u32 *)(p + 0x1c) = 0x10;
            p[0x31] = 0;
            p[0x2f] = 1;
            p[0x27] = 0x1f;
        } else {
            ctrl = *(u8 **)(p + 0xc);
            _call_via_r2(p + *(s16 *)(ctrl + 0x28), 0x31, *(u32 *)(ctrl + 0x2c));
            _call_via_r3(p + *(s16 *)(ctrl + 0x60), *(u32 *)(p + 0x10), 0xf, *(u32 *)(ctrl + 0x64));
            *(u32 *)(p + 0x18) = uVar5;
            *(u32 *)(p + 0x1c) = 0x20;
            p[0x31] = (u8)uVar5;
            p[0x2f] = 1;
            p[0x27] = 0x20;
        }
        {
            u8 **piVar1 = (u8 **)DAT_08015d58;
            (*piVar1)[0xb4] = 0;
            (*piVar1)[0xb4] = 0;
            {
                u8 *iVar6 = (u8 *)DynEntity_SpawnRelative(*DAT_08015d5c, 0x20, 1, 0, 10, 0, *piVar1);
                iVar6[0x18] &= ~4;
                iVar6[0x34] = (iVar6[0x34] & ~4) | 1;
            }
        }
    }

    bVar3 = KeyInput_GetDpadDirection(*DAT_08015d60);
    if (bVar3 == 2 || (bVar3 >= 7 && bVar3 <= 8)) {
        ctrl = *(u8 **)(p + 0xc);
        _call_via_r2(p + *(s16 *)(ctrl + 0x28), 0x10, *(u32 *)(ctrl + 0x2c));
        _call_via_r3(p + *(s16 *)(ctrl + 0x60), *(u32 *)(p + 0x10), 3, *(u32 *)(ctrl + 0x64));
        *(u32 *)(p + 0x1c) = 0;
        p[0x31] = 0;
        p[0x2f] = 1;
        p[0x27] = 0x1e;
    } else if (bVar3 == 0) {
        Carpet_SetAnimationMode((struct carpet_player *)player);
        p[0x31] = 0;
        p[0x2f] = 1;
        p[0x27] = 0x1e;
    }

    if ((uVar4 & 0x200) == 0) {
        if (*(s32 *)(p + 8) == 4) {
            p[0x29] = 0;
            IntroLogos_StepSequence(player);
        } else if (*(u32 *)(p + 0x18) != 0) {
            *(u32 *)(p + 0x18) = uVar4 & 0x200;
        }
    } else if (*(s32 *)(p + 8) == 3 && MagmaSphere_GetPhysicsMode(*DAT_08015e1c)) {
        p[0x29] = 1;
        ctrl = *(u8 **)(p + 0xc);
        _call_via_r2(p + *(s16 *)(ctrl + 0x28), 4, *(u32 *)(ctrl + 0x2c));
        _call_via_r3(p + *(s16 *)(ctrl + 0x60), *(u32 *)(p + 0x10), 0x18, *(u32 *)(ctrl + 0x64));
        p[0x31] = 0;
        p[0x2f] = 1;
        p[0x27] = 0x1c;
    }

    Carpet_Update((struct carpet_player *)player);
}

/* =========================================================================
 * 0x080408fc: Wakeboard_InitSprites
 * Inicialización de 48 objetos sprite para estelas acuáticas y olas
 * ========================================================================= */
void Wakeboard_InitSprites(void *entity)
{
    u8 *ent = (u8 *)entity;
    u32 i;
    for (i = 0; i < 0x30; i++) {
        void *sprite = SpriteObj_Create_60(DAT_0804099c, 0, 0, 0);
        void **slot = (void **)(ent + 0xa0 + i * 4);
        u8 *s;
        *slot = sprite;
        s = (u8 *)sprite;
        *(void **)(s + 0x2c) = SpriteObj_GetFrame(*DAT_080409a0, 0x2c);
        s[0x40] = (i & 1) ? 0x11 : 0x10;
        Sprite_ResetStepTimer(sprite);
        Sprite_ResetFrame(sprite);
        Sprite_SetAnimDone(sprite, 0);
        s[0x18] |= 0x10;
        s[0x19] |= 0x04;
        s[0x18] &= 0x7f;
        s[0x18] &= ~0x04;
        s[0x18] &= ~0x02;
        AnimQueue_PushEntity(*DAT_080409a4, sprite);
    }
}

/* =========================================================================
 * 0x08040cac: Wakeboard_HideSprites
 * Desactiva y oculta los sprites de las estelas acuáticas
 * ========================================================================= */
void Wakeboard_HideSprites(void *entity)
{
    u8 *ent = (u8 *)entity;
    void **slot = (void **)(ent + 0xa0);
    s32 count = 0x2f;
    do {
        u8 *sprite = (u8 *)*slot++;
        sprite[0x19] |= 0x04;
        count--;
    } while (count >= 0);
    ent[0x18] &= ~0x04;
}

/* =========================================================================
 * 0x08043fc8: Wakeboard_RunLevel
 * Instancia el nivel de wakeboard, ejecuta su bucle principal y lo destruye
 * ========================================================================= */
u8 Wakeboard_RunLevel(s32 arg)
{
    void *mem = OperatorNew(0x30);
    void *obj = Wakeboard_Destroy(mem, (void *)arg);
    u8 res = (u8)Wakeboard_LevelLoop();
    if (obj != NULL) {
        Wakeboard_Cleanup(obj, 3);
    }
    return res;
}

/* =========================================================================
 * Rutinas de Hardware del Cartucho: Cabecera, Detección y Reinicio
 * ========================================================================= */

/* Validación del checksum de complemento de cabecera de ROM oficial de GBA */
bool8 Cartridge_ValidateHeader(const struct CartridgeHeader *header)
{
    u8 complement = 0;
    const u8 *ptr = (const u8 *)header + 0xA0;
    s32 i;

    if (header->fixedValue != 0x96) {
        return FALSE;
    }

    for (i = 0; i < 0x1D; i++) {
        complement += *ptr++;
    }
    complement = -(complement + 0x19);

    return (header->complementCheck == complement);
}

/* Detección de chips de memoria de guardado (EEPROM / SRAM / Flash) */
u8 Cartridge_DetectBackup(void)
{
    const u8 *rom = (const u8 *)0x08000000;
    const u32 romLimit = 0x08000000 + 0x01000000; /* Búsqueda en los primeros 16MB */
    const u8 *cursor = rom;

    /* Crash Bandicoot 2: N-Tranced utiliza EEPROM 8KB o Flash para partidas guardadas */
    while (cursor < (const u8 *)romLimit) {
        if (cursor[0] == 'E' && cursor[1] == 'E' && cursor[2] == 'P' &&
            cursor[3] == 'R' && cursor[4] == 'O' && cursor[5] == 'M') {
            return BACKUP_TYPE_EEPROM_8KB;
        }
        if (cursor[0] == 'S' && cursor[1] == 'R' && cursor[2] == 'A' && cursor[3] == 'M') {
            return BACKUP_TYPE_SRAM_32KB;
        }
        if (cursor[0] == 'F' && cursor[1] == 'L' && cursor[2] == 'A' &&
            cursor[3] == 'S' && cursor[4] == 'H') {
            return BACKUP_TYPE_FLASH_64KB;
        }
        cursor += 4;
    }

    return BACKUP_TYPE_NONE;
}

/* Reinicialización de registros de control de bus y estado del cartucho */
void Cartridge_Reset(void)
{
    /* Configuración de Waitstates del Bus de Cartucho GBA en WAITCNT (0x04000204) */
    vu16 *pWaitcnt = (vu16 *)0x04000204;
    *pWaitcnt = 0x4317; /* WS0: 3,1; WS1: 3,1; WS2: 3,1; Prefetch habilitado */
}
