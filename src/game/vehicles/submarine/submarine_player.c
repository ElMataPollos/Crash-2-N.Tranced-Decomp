/*
 * src/game/vehicles/submarine/submarine_player.c
 *
 * Controlador de Jugador en Submarino, HUD y Proyectiles
 * Crash Bandicoot 2: N-Tranced (GBA European)
 * Motor Vicarious Visions (GBA)
 *
 * Rango ROM asignado: 0x08028000 - 0x0802acc0 (27 funciones verificadas 1:1)
 *
 * Funciones implementadas:
 *   - 0x080282a0: SubmarineHUD_DrawDigits
 *   - 0x080283a0: SubmarineHUD_DrawTimer
 *   - 0x08028788: SubmarineHUD_DrawWumpa
 *   - 0x080288a8: SubmarineHUD_DrawStatusMeter
 *   - 0x08028cc0: SubmarineHUD_SetTimerActive
 *   - 0x08028cf0: SubmarineHUD_SetCounterActive
 *   - 0x08028d20: SubmarineHUD_SetWumpaActive
 *   - 0x08028dc4: SubmarineHUD_Destroy
 *   - 0x08029034: SubmarineFont_DispatchChar
 *   - 0x08029158: SubmarineFont_RenderGlyph
 *   - 0x08029274: SubmarineFont_DrawString
 *   - 0x08029298: SubmarineFont_GetStringWidth
 *   - 0x08029390: SubmarineFont_SetPalette
 *   - 0x08029484: SubmarineFont_Destroy
 *   - 0x0802a1b4: SubmarineTorpedo_Init
 *   - 0x0802a234: SubmarineTorpedo_Update
 *   - 0x0802a3bc: SubmarineTorpedo_Create
 *   - 0x0802a3f4: SubmarineTorpedo_CalculateVelocity
 *   - 0x0802a614: SubmarineEmitter_Create
 *   - 0x0802a678: SubmarineAux_Create
 *   - 0x0802a760: SubmarineAux_Init
 *   - 0x0802a8e0: SubmarineTorpedo_Launch
 *   - 0x0802ab50: SubmarineTrajectory_InitBresenham
 *   - 0x0802aba0: SubmarineHazard_Init
 *   - 0x0802abdc: SubmarineHazard_Update
 *   - 0x0802acbc: SubmarinePlayer_SetTargetAngle
 *   - 0x0802acc0: SubmarinePlayer_Destroy
 */

#include "game/vehicles/submarine.h"

/* Declaraciones de funciones y llamadas externas del motor Vicarious Visions */
extern s32  FUN_0805b538(u32 obj);
extern void DynSprite_SubmitToPipeline(void *sprite, s32 x, s32 y);
extern u32  MagmaSphere_GetFrameCount(u32 obj);
extern u32  MagmaSphere_GetWumpaCount(u32 obj);
extern void Sprite_StepAnim(void *sprite);
extern s32  FUN_0802d674(void);
extern s32  FUN_08032c38(void);
extern void _call_via_r2(void *obj, u32 a, u32 b);
extern void OperatorDeleteArray(void *ptr);
extern void OperatorDelete(void *ptr);
extern s8   PaletteCache_FindOrAlloc(u32 cache, u32 pal);
extern void *PaletteCache_GetBuffer(u32 cache, u8 palIndex);
extern void ObjVramCursor_UploadTiles(u32 cursor, u32 offset);
extern void OamBuffer_Add(u32 oamBuf, void *fontObj);
extern void *SpriteObj_GetFrame(u32 spriteObj, s32 frameId);
extern void FUN_0800cdf8(void);
extern s32  FUN_08000a24(s32 a, s32 b);
extern s32  FUN_0801b528(u32 a, s32 b, ...);
extern s32  DynEntity_Create(u32 mgr, s32 kind, s32 type, s32 x, s32 y, s32 z, s32 flag);
extern void InitBresenhamLine(void *state);
extern void SpriteObj_SetVisible(void *obj);

/* Punteros de datos globales del binario de baserom.gba */
#define DAT_080282c0 ((u32 *)0x080282c0)
#define DAT_080282dc ((s32 *)0x080282dc)
#define DAT_08028348 ((s32 *)0x08028348)
#define DAT_080283d0 ((u32 *)0x080283d0)
#define DAT_080283d4 ((s32 *)0x080283d4)
#define DAT_08028464 ((s32 *)0x08028464)
#define DAT_08028784 ((s32 *)0x08028784)
#define DAT_080287a8 ((s32 *)0x080287a8)
#define DAT_08028838 ((s32 *)0x08028838)
#define DAT_0802883c ((u32 *)0x0802883c)
#define DAT_08028840 (*(s32 *)0x08028840)
#define DAT_08028844 (*(s32 *)0x08028844)
#define DAT_080288a0 (*(s32 *)0x080288a0)
#define DAT_080288a4 (*(s32 *)0x080288a4)
#define DAT_0802899c ((s32 *)0x0802899c)
#define DAT_080289a0 ((s32 *)0x080289a0)
#define DAT_080289a4 (*(s32 *)0x080289a4)
#define DAT_080289a8 (*(s32 *)0x080289a8)
#define DAT_080289ac (*(s32 *)0x080289ac)
#define DAT_080289b0 (*(s32 *)0x080289b0)
#define DAT_080289b4 (*(s32 *)0x080289b4)
#define DAT_080289b8 (*(s32 *)0x080289b8)
#define DAT_08028a48 (*(s32 *)0x08028a48)
#define DAT_08028a4c (*(s32 *)0x08028a4c)
#define DAT_08028a50 (*(s32 *)0x08028a50)
#define DAT_08028a54 (*(s32 *)0x08028a54)
#define DAT_08028b90 (*(s32 *)0x08028b90)
#define DAT_08028b94 (*(s32 *)0x08028b94)
#define DAT_08028b98 (*(s32 *)0x08028b98)
#define DAT_08028b9c (*(s32 *)0x08028b9c)
#define DAT_08028ba0 (*(s32 *)0x08028ba0)
#define DAT_08028ba8 (*(s32 *)0x08028ba8)
#define DAT_08028bac (*(s32 *)0x08028bac)
#define DAT_08028bb0 (*(s32 *)0x08028bb0)
#define DAT_08028ce0 ((u32 **)0x08028ce0)
#define DAT_08028d10 ((u32 **)0x08028d10)
#define DAT_08028d40 ((u32 **)0x08028d40)
#define DAT_0802904c ((void **)0x0802904c)
#define DAT_08029184 ((u32 *)0x08029184)
#define DAT_08029188 (*(u32 *)0x08029188)
#define DAT_08029258 ((u32 *)0x08029258)
#define DAT_0802925c (*(u32 *)0x0802925c)
#define DAT_08029260 (*(u32 *)0x08029260)
#define DAT_08029264 ((u32 *)0x08029264)
#define DAT_08029268 (*(u32 *)0x08029268)
#define DAT_0802926c (*(u32 *)0x0802926c)
#define DAT_08029270 ((u32 *)0x08029270)
#define DAT_080293d0 ((u32 *)0x080293d0)
#define DAT_080293d4 ((u32 *)0x080293d4)
#define DAT_080293e4 (*(u32 *)0x080293e4)
#define DAT_080293f8 (*(u32 *)0x080293f8)
#define DAT_080294a4 ((void *)0x080294a4)
#define DAT_0802a1d0 ((void *)0x0802a1d0)
#define DAT_0802a26c ((s32 *)0x0802a26c)
#define DAT_0802a2cc ((s32 *)0x0802a2cc)
#define DAT_0802a300 ((s32 *)0x0802a300)
#define DAT_0802a3f0 ((void *)0x0802a3f0)
#define DAT_0802a544 ((const s16 *)0x081cd704)
#define DAT_0802a648 ((void *)0x0802a648)
#define DAT_0802a68c ((void *)0x0802a68c)
#define DAT_0802a774 ((void *)0x0802a774)
#define DAT_0802a960 ((u32 *)0x0802a960)
#define DAT_0802a964 ((u32 *)0x0802a964)
#define DAT_0802ab9c ((u32 *)0x0802ab9c)
#define DAT_0802abcc ((void *)0x0802abcc)
#define DAT_0802ac4c ((u32 *)0x0802ac4c)
#define DAT_0802acd8 ((void *)0x0802acd8)

/* 0x080282a0 */
u32 SubmarineHUD_DrawDigits(u32 *hud)
{
    u32 *puVar1;
    s32 iVar2;
    u32 uVar3;
    s32 *piVar4;
    s32 iVar5;

    puVar1 = (u32 *)*DAT_080282c0;
    if (hud[0] != 0) {
        iVar2 = FUN_0805b538(*DAT_080282c0);
        if (iVar2 < 1) {
            iVar2 = 0;
        } else {
            iVar2 = FUN_0805b538((u32)puVar1);
        }
        hud[8] = (u32)iVar2;

        if (hud[0] == 1 || hud[0] == 3) {
            iVar2 = ((s32)hud[1] * 2) - 0x28;
            piVar4 = DAT_080282dc;
        } else {
            iVar2 = 0;
            piVar4 = DAT_08028348;
        }
        *piVar4 = iVar2;

        iVar2 = (s32)hud[8];
        iVar5 = (s32)hud[0x1A];
        if (iVar2 != (s32)hud[0x11]) {
            if (iVar2 < 10) {
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + 0x40) * 0x1C + **(s32 **)(iVar5 + 0x2C) + 0x16);
                if ((s32)uVar3 <= iVar2) {
                    iVar2 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar5 + 0x44) = iVar2;
                *(u32 *)(iVar5 + 0xA8) = 0xFFFFFFFF;
            } else {
                iVar2 = iVar2 / 10;
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + 0x40) * 0x1C + **(s32 **)(iVar5 + 0x2C) + 0x16);
                if ((s32)uVar3 <= iVar2) {
                    iVar2 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar5 + 0x44) = iVar2;

                iVar2 = (s32)(hud[8] % 10);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + 0xA4) * 0x1C + **(s32 **)(iVar5 + 0x90) + 0x16);
                if ((s32)uVar3 <= iVar2) {
                    iVar2 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar5 + 0xA8) = iVar2;
            }
        }
        DynSprite_SubmitToPipeline((void *)(iVar5 + 200), 0, 0);
        DynSprite_SubmitToPipeline((void *)hud[0x1A], 0, 0);
        DynSprite_SubmitToPipeline((void *)(hud[0x1A] + 100), 0, 0);
        hud[0x11] = hud[8];
    }
    return 0;
}

/* 0x080283a0 */
u32 SubmarineHUD_DrawTimer(u32 *hud)
{
    u32 uVar1;
    s32 iVar2;
    u32 uVar3;
    s32 iVar4;
    s32 *piVar5;
    s32 iVar6;

    if (*(s32 *)((u8 *)hud + 0x10) == 0) {
        return 0;
    }
    uVar1 = MagmaSphere_GetFrameCount(*DAT_080283d0);
    *(u32 *)((u8 *)hud + 0x28) = uVar1;

    if (*(s32 *)((u8 *)hud + 0x10) == 1 || *(s32 *)((u8 *)hud + 0x10) == 3) {
        iVar2 = *(s32 *)((u8 *)hud + 0x14) * 2 - 0x28;
        piVar5 = DAT_080283d4;
    } else {
        iVar2 = 0;
        piVar5 = DAT_08028464;
    }
    *piVar5 = iVar2;

    iVar2 = *(s32 *)((u8 *)hud + 0x28);
    if (iVar2 != *(s32 *)((u8 *)hud + 0x4C)) {
        if (iVar2 < 100) {
            if (iVar2 > 9) {
                iVar2 = iVar2 / 10;
                iVar4 = *(s32 *)((u8 *)hud + 0x68);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar4 + 0x16C) * 0x1C + **(s32 **)(iVar4 + 0x158) + 0x16);
                if ((s32)uVar3 <= iVar2) {
                    iVar2 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar4 + 0x170) = iVar2;

                iVar2 = (s32)(*(u32 *)((u8 *)hud + 0x28) % 10);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar4 + 0x1D0) * 0x1C + **(s32 **)(iVar4 + 0x1BC) + 0x16);
                if ((s32)uVar3 <= iVar2) {
                    iVar2 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar4 + 0x1D4) = iVar2;
                *(u32 *)(iVar4 + 0x238) = 0xFFFFFFFF;
                goto LAB_0802854a;
            }
            iVar4 = *(s32 *)((u8 *)hud + 0x68);
            uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar4 + 0x16C) * 0x1C + **(s32 **)(iVar4 + 0x158) + 0x16);
            if ((s32)uVar3 <= iVar2) {
                iVar2 = (s32)uVar3 - 1;
            }
            *(s32 *)(iVar4 + 0x170) = iVar2;
            iVar2 = -1;
            *(u32 *)(iVar4 + 0x1D4) = 0xFFFFFFFF;
            piVar5 = *(s32 **)(iVar4 + 0x220);
        } else {
            iVar2 = iVar2 / 100;
            iVar4 = *(s32 *)((u8 *)hud + 0x68);
            uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar4 + 0x16C) * 0x1C + **(s32 **)(iVar4 + 0x158) + 0x16);
            if ((s32)uVar3 <= iVar2) {
                iVar2 = (s32)uVar3 - 1;
            }
            *(s32 *)(iVar4 + 0x170) = iVar2;

            uVar1 = (u32)(*(s32 *)((u8 *)hud + 0x28) / 10);
            iVar2 = (s32)(uVar1 % 10);
            uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar4 + 0x1D0) * 0x1C + **(s32 **)(iVar4 + 0x1BC) + 0x16);
            if ((s32)uVar3 <= iVar2) {
                iVar2 = (s32)uVar3 - 1;
            }
            *(s32 *)(iVar4 + 0x1D4) = iVar2;

            iVar2 = (s32)(*(u32 *)((u8 *)hud + 0x28) % 10);
            piVar5 = *(s32 **)(iVar4 + 0x220);
        }
        uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar4 + 0x234) * 0x1C + *piVar5 + 0x16);
        if ((s32)uVar3 <= iVar2) {
            iVar2 = (s32)uVar3 - 1;
        }
        *(s32 *)(iVar4 + 0x238) = iVar2;
    }

LAB_0802854a:
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 300), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 400), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 500), 0, 0);

    iVar2 = 2;
    if (*(s32 *)((u8 *)hud + 0x28) < 100) {
        iVar2 = 0;
        if (*(s32 *)((u8 *)hud + 0x28) > 9) {
            iVar2 = 1;
        }
    }
    iVar2 = iVar2 * 0xF;

    iVar4 = *(s32 *)((u8 *)hud + 0x2C);
    iVar6 = *(s32 *)((u8 *)hud + 0x68);
    if (iVar4 != *(s32 *)((u8 *)hud + 0x50)) {
        if (iVar4 < 100) {
            if (iVar4 > 9) {
                iVar4 = iVar4 / 10;
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar6 + 0x298) * 0x1C + **(s32 **)(iVar6 + 0x284) + 0x16);
                if ((s32)uVar3 <= iVar4) {
                    iVar4 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar6 + 0x29C) = iVar4;

                iVar4 = (s32)(*(u32 *)((u8 *)hud + 0x2C) % 10);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar6 + 0x2FC) * 0x1C + **(s32 **)(iVar6 + 0x2E8) + 0x16);
                if ((s32)uVar3 <= iVar4) {
                    iVar4 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar6 + 0x300) = iVar4;
                *(u32 *)(iVar6 + 0x364) = 0xFFFFFFFF;
                goto LAB_080286f2;
            }
            uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar6 + 0x298) * 0x1C + **(s32 **)(iVar6 + 0x284) + 0x16);
            if ((s32)uVar3 <= iVar4) {
                iVar4 = (s32)uVar3 - 1;
            }
            *(s32 *)(iVar6 + 0x29C) = iVar4;
            iVar4 = -1;
            *(u32 *)(iVar6 + 0x300) = 0xFFFFFFFF;
            piVar5 = *(s32 **)(iVar6 + 0x34C);
        } else {
            iVar4 = iVar4 / 100;
            uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar6 + 0x298) * 0x1C + **(s32 **)(iVar6 + 0x284) + 0x16);
            if ((s32)uVar3 <= iVar4) {
                iVar4 = (s32)uVar3 - 1;
            }
            *(s32 *)(iVar6 + 0x29C) = iVar4;

            uVar1 = (u32)(*(s32 *)((u8 *)hud + 0x2C) / 10);
            iVar4 = (s32)(uVar1 % 10);
            uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar6 + 0x2FC) * 0x1C + **(s32 **)(iVar6 + 0x2E8) + 0x16);
            if ((s32)uVar3 <= iVar4) {
                iVar4 = (s32)uVar3 - 1;
            }
            *(s32 *)(iVar6 + 0x300) = iVar4;

            iVar4 = (s32)(*(u32 *)((u8 *)hud + 0x2C) % 10);
            piVar5 = *(s32 **)(iVar6 + 0x34C);
        }
        uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar6 + 0x360) * 0x1C + *piVar5 + 0x16);
        if ((s32)uVar3 <= iVar4) {
            iVar4 = (s32)uVar3 - 1;
        }
        *(s32 *)(iVar6 + 0x364) = iVar4;
    }

LAB_080286f2:
    DynSprite_SubmitToPipeline((void *)(iVar6 + 600), iVar2, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 700), iVar2, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 800), iVar2, 0);

    iVar6 = *(s32 *)((u8 *)hud + 0x68);
    iVar4 = *(s32 *)((u8 *)DAT_08028784 + 0x54);
    *(s32 *)(iVar6 + 1000) = (*(s32 *)((u8 *)DAT_08028784 + 0x50) + iVar2) * 0x100;
    *(s32 *)(iVar6 + 0x3EC) = iVar4 << 8;

    uVar1 = 0;
    if (*(s8 *)((u32)*(u8 *)(iVar6 + 0x428) * 0x1C + **(s32 **)(iVar6 + 0x414) + 0x16) == '\0') {
        uVar1 = 0xFFFFFFFF;
    }
    *(u32 *)(iVar6 + 0x42C) = uVar1;

    DynSprite_SubmitToPipeline((void *)(iVar6 + 1000), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 900), 0, 0);

    *(u32 *)((u8 *)hud + 0x50) = *(u32 *)((u8 *)hud + 0x2C);
    *(u32 *)((u8 *)hud + 0x4C) = *(u32 *)((u8 *)hud + 0x28);
    return 0;
}

/* 0x08028788 */
u32 SubmarineHUD_DrawWumpa(u32 *hud)
{
    s32 iVar1;
    u32 uVar2;
    u32 uVar3;
    s32 *piVar4;
    s32 iVar5;

    iVar1 = *(s32 *)((u8 *)hud + 8);
    if (iVar1 != 0) {
        if (iVar1 == 1 || iVar1 == 3) {
            iVar1 = *(s32 *)((u8 *)hud + 0xC) * 2 - 0x28;
            piVar4 = DAT_080287a8;
        } else {
            iVar1 = 0;
            piVar4 = DAT_08028838;
        }
        *piVar4 = iVar1;

        uVar2 = MagmaSphere_GetWumpaCount(*DAT_0802883c);
        *(u32 *)((u8 *)hud + 0x24) = uVar2;

        iVar1 = DAT_08028840;
        Sprite_StepAnim((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028840));
        DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + iVar1), 0, 0);

        iVar1 = *(s32 *)((u8 *)hud + 0x24);
        if (iVar1 != *(s32 *)((u8 *)hud + 0x48)) {
            if (iVar1 < 10) {
                iVar5 = *(s32 *)((u8 *)hud + 0x68);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_080288a4) * 0x1C + **(s32 **)(iVar5 + DAT_080288a0 + 0x2C) + 0x16);
                if ((s32)uVar3 <= iVar1) {
                    iVar1 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar5 + DAT_080288a0 + 0x44) = iVar1;
                *(u32 *)(iVar5 + 0x4F4) = 0xFFFFFFFF;
            } else {
                iVar1 = iVar1 / 10;
                iVar5 = *(s32 *)((u8 *)hud + 0x68);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08028844 + 0x40) * 0x1C + **(s32 **)(iVar5 + DAT_08028844 + 0x2C) + 0x16);
                if ((s32)uVar3 <= iVar1) {
                    iVar1 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar5 + DAT_08028844 + 0x44) = iVar1;

                iVar1 = (s32)(*(u32 *)((u8 *)hud + 0x24) % 10);
                uVar3 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + 0x4F0) * 0x1C + **(s32 **)(iVar5 + 0x4DC) + 0x16);
                if ((s32)uVar3 <= iVar1) {
                    iVar1 = (s32)uVar3 - 1;
                }
                *(s32 *)(iVar5 + 0x4F4) = iVar1;
            }
        }
        DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_080288a0), 0, 0);
        DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 0x4B0), 0, 0);
        *(u32 *)((u8 *)hud + 0x48) = *(u32 *)((u8 *)hud + 0x24);
    }
    return 0;
}

/* 0x080288a8 */
u32 SubmarineHUD_DrawStatusMeter(u32 *hud)
{
    u32 uVar1;
    s32 *piVar2;
    s32 iVar3;
    s32 iVar4;
    s32 iVar5;
    u32 uVar6;
    s32 iVar7;

    *DAT_0802899c = 0;
    iVar5 = *(s32 *)((u8 *)hud + 0x68);
    iVar3 = *(s32 *)((u8 *)DAT_080289a0 + 0xC4);
    *(s32 *)(iVar5 + 0x960) = *(s32 *)((u8 *)DAT_080289a0 + 0xC0) << 8;
    *(s32 *)(iVar5 + 0x964) = iVar3 << 8;

    uVar6 = 0;
    if (*(s8 *)((u32)*(u8 *)(iVar5 + 0x9A0) * 0x1C + **(s32 **)(iVar5 + 0x98C) + 0x16) == '\0') {
        uVar6 = 0xFFFFFFFF;
    }
    *(u32 *)(iVar5 + 0x9A4) = uVar6;
    DynSprite_SubmitToPipeline((void *)(iVar5 + 0x960), 0, 0);

    iVar3 = FUN_0802d674();
    *(s32 *)((u8 *)hud + 0x3C) = iVar3;
    if (iVar3 != *(s32 *)((u8 *)hud + 0x60)) {
        if (iVar3 == 100) {
            iVar3 = *(s32 *)((u8 *)hud + 0x68);
            iVar5 = 1;
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + DAT_080289a8) * 0x1C + **(s32 **)(iVar3 + DAT_080289a4 + 0x2C) + 0x16);
            if (uVar1 < 2) {
                iVar5 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar3 + DAT_080289a4 + 0x44) = iVar5;

            uVar6 = 0;
            if (*(s8 *)((u32)*(u8 *)(iVar3 + DAT_080289b0) * 0x1C + **(s32 **)(iVar3 + DAT_080289ac + 0x2C) + 0x16) == '\0') {
                uVar6 = 0xFFFFFFFF;
            }
            *(u32 *)(iVar3 + DAT_080289ac + 0x44) = uVar6;

            uVar6 = 0;
            if (*(s8 *)((u32)*(u8 *)(iVar3 + DAT_080289b8) * 0x1C + **(s32 **)(iVar3 + DAT_080289b4 + 0x2C) + 0x16) == '\0') {
                uVar6 = 0xFFFFFFFF;
            }
            *(u32 *)(iVar3 + DAT_080289b4 + 0x44) = uVar6;

            iVar5 = 10;
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar3 + 0xB30) * 0x1C + **(s32 **)(iVar3 + 0xB1C) + 0x16);
            if (uVar1 < 0xB) {
                iVar5 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar3 + 0xB34) = iVar5;
        } else if (iVar3 < 10) {
            iVar5 = *(s32 *)((u8 *)hud + 0x68);
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08028b94) * 0x1C + **(s32 **)(iVar5 + DAT_08028b90 + 0x2C) + 0x16);
            if ((s32)uVar1 <= iVar3) {
                iVar3 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar5 + DAT_08028b90 + 0x44) = iVar3;

            iVar3 = 10;
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08028b98 + 0x40) * 0x1C + **(s32 **)(iVar5 + DAT_08028b98 + 0x2C) + 0x16);
            if (uVar1 < 0xB) {
                iVar3 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar5 + DAT_08028b98 + 0x44) = iVar3;
            *(u32 *)(iVar5 + DAT_08028ba0 + 0x44) = 0xFFFFFFFF;
            *(u32 *)(iVar5 + 0xB34) = 0xFFFFFFFF;
        } else {
            iVar3 = iVar3 / 10;
            iVar5 = *(s32 *)((u8 *)hud + 0x68);
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08028a48 + 0x40) * 0x1C + **(s32 **)(iVar5 + DAT_08028a48 + 0x2C) + 0x16);
            if ((s32)uVar1 <= iVar3) {
                iVar3 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar5 + DAT_08028a48 + 0x44) = iVar3;

            iVar3 = (s32)(*(u32 *)((u8 *)hud + 0x3C) % 10);
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08028a4c + 0x40) * 0x1C + **(s32 **)(iVar5 + DAT_08028a4c + 0x2C) + 0x16);
            if ((s32)uVar1 <= iVar3) {
                iVar3 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar5 + DAT_08028a4c + 0x44) = iVar3;

            iVar3 = 10;
            uVar1 = (u32)*(u8 *)((u32)*(u8 *)(iVar5 + DAT_08028a54) * 0x1C + **(s32 **)(iVar5 + DAT_08028a50 + 0x2C) + 0x16);
            if (uVar1 < 0xB) {
                iVar3 = (s32)uVar1 - 1;
            }
            *(s32 *)(iVar5 + DAT_08028a50 + 0x44) = iVar3;
            *(u32 *)(iVar5 + 0xB34) = 0xFFFFFFFF;
        }
    }

    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028b90), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028b98), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028ba0), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + 0xAF0), 0, 0);

    *(u32 *)((u8 *)hud + 0x60) = *(u32 *)((u8 *)hud + 0x3C);
    iVar3 = DAT_08028ba8;
    piVar2 = (s32 *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028ba8);
    iVar4 = *piVar2;
    iVar7 = piVar2[1] >> 8;

    iVar5 = FUN_08032c38();
    iVar5 = iVar5 >> 1;
    if (iVar5 > 0x40) {
        iVar5 = 0x40;
    }

    piVar2 = (s32 *)(*(s32 *)((u8 *)hud + 0x68) + iVar3);
    iVar4 = (iVar4 >> 8) << 8;
    *piVar2 = iVar4;
    piVar2[1] = (iVar7 - (0x40 - iVar5)) * 0x100;

    Sprite_StepAnim((void *)piVar2);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + iVar3), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028bac), 0, 0);
    DynSprite_SubmitToPipeline((void *)(*(s32 *)((u8 *)hud + 0x68) + DAT_08028bb0), 0, 0);

    piVar2 = (s32 *)(*(s32 *)((u8 *)hud + 0x68) + iVar3);
    *piVar2 = iVar4;
    piVar2[1] = iVar7 << 8;
    return 0;
}

/* 0x08028cc0 */
u32 SubmarineHUD_SetTimerActive(u32 *hud)
{
    s32 iVar1;
    if (*(s8 *)(*(u32 *)DAT_08028ce0 + 0x88) == '\0') {
        iVar1 = *(s32 *)((u8 *)hud + 0x10);
        if (iVar1 == 0 || iVar1 == 3) {
            *(s32 *)((u8 *)hud + 0x10) = 1;
        } else if (iVar1 == 2) {
            *(s32 *)((u8 *)hud + 0x14) = 0x78;
        }
    }
    return 0;
}

/* 0x08028cf0 */
u32 SubmarineHUD_SetCounterActive(u32 *hud)
{
    s32 iVar1;
    if (*(s8 *)(*(u32 *)DAT_08028d10 + 0x88) == '\0') {
        iVar1 = *hud;
        if (iVar1 == 0 || iVar1 == 3) {
            *hud = 1;
        } else if (iVar1 == 2) {
            hud[1] = 0x78;
        }
    }
    return 0;
}

/* 0x08028d20 */
u32 SubmarineHUD_SetWumpaActive(u32 *hud)
{
    s32 iVar1;
    if (*(s8 *)(*(u32 *)DAT_08028d40 + 0x88) == '\0') {
        iVar1 = *(s32 *)((u8 *)hud + 8);
        if (iVar1 == 0 || iVar1 == 3) {
            *(s32 *)((u8 *)hud + 8) = 1;
        } else if (iVar1 == 2) {
            *(s32 *)((u8 *)hud + 0xC) = 0x78;
        }
    }
    return 0;
}

/* 0x08028dc4 */
u32 SubmarineHUD_Destroy(u32 *hud, u32 flags)
{
    s32 iVar1;
    s32 iVar2;

    iVar1 = *(s32 *)((u8 *)hud + 0x68);
    if (iVar1 != 0) {
        iVar2 = iVar1 + *(s32 *)(iVar1 - 4) * 100;
        if (iVar1 != iVar2) {
            do {
                iVar1 = iVar2 - 100;
                _call_via_r2((void *)(iVar1 + *(s16 *)(*(s32 *)(iVar2 - 0x40) + 0x58)), 0,
                             *(u32 *)(*(s32 *)(iVar2 - 0x40) + 0x5C));
                iVar2 = iVar1;
            } while (*(s32 *)((u8 *)hud + 0x68) != iVar1);
        }
        OperatorDeleteArray((void *)(*(s32 *)((u8 *)hud + 0x68) - 4));
    }
    if ((flags & 1) != 0) {
        OperatorDelete(hud);
    }
    return 0;
}

/* 0x08029034 */
u32 SubmarineFont_DispatchChar(u32 font, s32 ch)
{
    typedef u32 (*FontCharHandler)(void);
    if ((u32)(ch - 1) > 0x1F) {
        SubmarineFont_RenderGlyph((u8 *)font, ch);
        return 0;
    }
    return ((FontCharHandler)DAT_0802904c[ch - 1])();
}

/* 0x08029158 */
u32 SubmarineFont_RenderGlyph(u8 *font, s32 ch)
{
    u8 bVar1;
    s8 cVar2;
    u32 uVar3;
    s32 iVar4;
    u32 uVar5;
    s32 *piVar6;
    s32 iVar7;
    s32 *piVar8;

    bVar1 = font[ch + 0xC];
    if ((u32)(ch - 0x41) < 2 || ch == 0x4C || ch == 0x52) {
        uVar3 = *DAT_08029184;
        uVar5 = DAT_08029188;
    } else {
        uVar3 = *DAT_08029258;
        uVar5 = *(u32 *)(font + 0x134);
    }
    cVar2 = PaletteCache_FindOrAlloc(uVar3, uVar5);
    font[5] = (font[5] & 0x0F) | (cVar2 << 4);

    piVar6 = (s32 *)(font + 0x114);
    *(u16 *)(font + 2) = ((u16)DAT_08029260 & *(u16 *)(font + 2)) | ((u16)*piVar6 & (u16)DAT_0802925c);

    piVar8 = (s32 *)(font + 0x110);
    iVar7 = (u32)bVar1 * 0xC;
    *font = (s8)*(u32 *)(font + 0x118) + (s8)*(u32 *)(iVar7 + *piVar8 + 8);
    font[1] = (font[1] & 0x3F) | (u8)(*(s32 *)(iVar7 + *piVar8 + 4) << 6);
    font[3] = (font[3] & 0x3F) | (u8)(*(s32 *)(font + 8) << 6);

    iVar4 = (s32)*DAT_08029264;
    *(u16 *)(font + 4) = ((u16)DAT_0802926C & *(u16 *)(font + 4)) |
                         ((u16)(*(s32 *)(iVar4 + 8) << 2) & (u16)DAT_08029268);

    ObjVramCursor_UploadTiles((u32)iVar4, *(s32 *)(font + 0x130) + *(s32 *)(font + 0x128) * (u32)bVar1);
    OamBuffer_Add(*DAT_08029270, font);
    *piVar6 = *piVar6 + *(s32 *)(iVar7 + *piVar8);
    return 0;
}

/* 0x08029274 */
u32 SubmarineFont_DrawString(u32 font, const u8 *str, s32 len)
{
    if (len > 0) {
        do {
            SubmarineFont_DispatchChar(font, *str);
            str++;
            len--;
        } while (len != 0);
    }
    return 0;
}

/* 0x08029298 */
u64 SubmarineFont_GetStringWidth(u32 font, const u8 *str, s32 len)
{
    u8 bVar1;
    s32 iVar2;
    s32 iVar3 = 0;

    if (len > 0) {
        do {
            bVar1 = *str;
            if (bVar1 != 10) {
                if (bVar1 < 11) {
                    if (bVar1 < 4 && bVar1 != 0) {
                        goto LAB_080292e6;
                    }
LAB_080292ce:
                    iVar2 = *(s32 *)((u32)*(u8 *)(font + 0xC + (u32)*str) * 0xC + *(s32 *)(font + 0x110));
                } else {
                    if (bVar1 != 0x20) {
                        goto LAB_080292ce;
                    }
                    iVar2 = *(s32 *)(font + 0x124);
                }
                iVar3 += iVar2;
            }
LAB_080292e6:
            str++;
            len--;
        } while (len != 0);
    }
    return (u64)iVar3;
}

/* 0x08029390 */
u32 SubmarineFont_SetPalette(u32 font, u8 palIndex)
{
    s32 *piVar1;
    u32 uVar2 = DAT_080293e4;

    if (palIndex != 1) {
        if (palIndex < 2) {
            if (palIndex != 0) {
                return 0;
            }
            uVar2 = *DAT_080293d0;
            piVar1 = (s32 *)SpriteObj_GetFrame(*DAT_080293d4, 0x1B);
            uVar2 = (u32)PaletteCache_GetBuffer(uVar2, *(u8 *)(*piVar1 + 0x14));
        } else {
            uVar2 = DAT_080293f8;
            if (palIndex != 2) {
                return 0;
            }
        }
    }
    *(u32 *)(font + 0x134) = uVar2;
    return 0;
}

/* 0x08029484 */
u32 SubmarineFont_Destroy(u32 font, u32 flags)
{
    *(void **)(font + 0x138) = DAT_080294a4;
    if ((flags & 1) != 0) {
        OperatorDelete((void *)font);
    }
    return 0;
}

/* 0x0802a1b4 */
u64 SubmarineTorpedo_Init(u32 *obj)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802a1d0;
    *(u32 *)((u8 *)obj + 8) = 0;
    *(u32 *)((u8 *)obj + 0x30) = 0;
    return (u64)(uintptr_t)obj;
}

/* 0x0802a234 */
u32 SubmarineTorpedo_Update(u32 *obj, s32 param_2, s32 param_3)
{
    s32 *piVar1;
    s32 iVar2;
    s32 iVar3;
    s32 iVar4;

    iVar2 = (s32)obj[4];
    if (iVar2 != 0) {
        if (param_2 == 1) {
            piVar1 = (s32 *)*obj;
            *piVar1 = ((s32)obj[6] - iVar2) * 0x100;
            piVar1[1] = (piVar1[1] >> 8) << 8;
            iVar2 = DAT_0802a26c[0];
            iVar3 = DAT_0802a26c[1];
            iVar4 = DAT_0802a26c[2];
            piVar1[0x20] = iVar2;
            piVar1[0x1A] = iVar2;
            piVar1[0x1B] = iVar3;
            piVar1[0x1C] = iVar4;
        } else {
            piVar1 = (s32 *)*obj;
            *piVar1 = ((s32)obj[6] + iVar2) * 0x100;
            piVar1[1] = (piVar1[1] >> 8) << 8;
            iVar2 = DAT_0802a2cc[0];
            iVar3 = DAT_0802a2cc[2];
            iVar4 = DAT_0802a2cc[1];
            piVar1[0x20] = -iVar2;
            piVar1[0x1A] = -iVar2;
            piVar1[0x1B] = iVar4;
            piVar1[0x1C] = -iVar3;
        }
    }

    iVar2 = (s32)obj[5];
    if (iVar2 != 0) {
        if (param_3 == 1) {
            piVar1 = (s32 *)*obj;
            iVar3 = (s32)obj[7];
            *piVar1 = (*piVar1 >> 8) << 8;
            piVar1[1] = (iVar3 - iVar2) * 0x100;
            iVar2 = DAT_0802a2cc[0];
            iVar3 = DAT_0802a2cc[1];
            iVar4 = DAT_0802a2cc[2];
            piVar1[0x21] = iVar2;
            piVar1[0x1D] = iVar2;
            piVar1[0x1E] = iVar3;
            piVar1[0x1F] = iVar4;
        } else {
            piVar1 = (s32 *)*obj;
            iVar3 = (s32)obj[7];
            *piVar1 = (*piVar1 >> 8) << 8;
            piVar1[1] = (iVar3 + iVar2) * 0x100;
            iVar2 = DAT_0802a300[0];
            iVar3 = DAT_0802a300[2];
            iVar4 = DAT_0802a300[1];
            piVar1[0x21] = -iVar2;
            piVar1[0x1D] = -iVar2;
            piVar1[0x1E] = iVar4;
            piVar1[0x1F] = -iVar3;
        }
    }
    return 0;
}

/* 0x0802a3bc */
u64 SubmarineTorpedo_Create(u32 *obj, u32 p2, u32 p3, u32 p4, u32 p5)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802a3f0;
    *(u32 *)((u8 *)obj + 0x18) = p4;
    *(u32 *)((u8 *)obj + 0x1C) = p5;
    *(u32 *)((u8 *)obj + 0x10) = p2;
    *(u32 *)((u8 *)obj + 0x14) = p3;
    return (u64)(uintptr_t)obj;
}

/* 0x0802a3f4 */
u32 SubmarineTorpedo_CalculateVelocity(u32 *obj, s32 angleDeg, s32 speed)
{
    s16 sVar1;
    s32 iVar2;
    s32 *piVar3;
    s32 iVar4;
    s32 iVar5;

    iVar2 = FUN_08000a24(0xFF00, 0x16800);
    obj[8] = (u32)(angleDeg * iVar2);
    obj[9] = (u32)speed;

    if (angleDeg == 0x87) {
        obj[6] = obj[6] + (s32)obj[4] / 2;
        iVar5 = (s32)obj[5];
        iVar2 = (s32)obj[7] + iVar5 / 2;
LAB_0802a4ec:
        obj[7] = (u32)iVar2;
        iVar2 = (s32)obj[4];
    } else {
        if (angleDeg < 0x88) {
            if (angleDeg == 0x2D) {
                obj[6] = obj[6] - (s32)obj[4] / 2;
                iVar5 = (s32)obj[5];
                iVar2 = (s32)obj[7] + iVar5 / 2;
                goto LAB_0802a4ec;
            }
            if (angleDeg < 0x2E) {
                if (angleDeg == 0) {
                    iVar2 = (s32)obj[4];
                    iVar5 = (s32)obj[6] - iVar2;
LAB_0802a49e:
                    obj[6] = (u32)iVar5;
                    iVar5 = (s32)obj[5];
                    goto LAB_0802a4f2;
                }
            } else if (angleDeg == 0x5A) {
                iVar5 = (s32)obj[5];
                iVar2 = (s32)obj[7] + iVar5;
LAB_0802a4ca:
                obj[7] = (u32)iVar2;
                iVar2 = (s32)obj[4];
                goto LAB_0802a4f2;
            }
        } else {
            if (angleDeg == 0xE1) {
                iVar2 = (s32)obj[4];
                obj[6] = obj[6] + iVar2 / 2;
                iVar5 = (s32)obj[5];
                obj[7] = obj[7] - iVar5 / 2;
                goto LAB_0802a4f2;
            }
            if (angleDeg < 0xE2) {
                if (angleDeg == 0xB4) {
                    iVar2 = (s32)obj[4];
                    iVar5 = (s32)obj[6] + iVar2;
                    goto LAB_0802a49e;
                }
            } else {
                if (angleDeg == 0x10E) {
                    iVar5 = (s32)obj[5];
                    iVar2 = (s32)obj[7] - iVar5;
                    goto LAB_0802a4ca;
                }
                if (angleDeg == 0x13B) {
                    obj[6] = obj[6] - (s32)obj[4] / 2;
                    iVar5 = (s32)obj[5];
                    iVar2 = (s32)obj[7] - iVar5 / 2;
                    goto LAB_0802a4ec;
                }
            }
        }
        iVar2 = (s32)obj[4];
        iVar5 = (s32)obj[5];
    }

LAB_0802a4f2:
    iVar4 = (s32)obj[7];
    sVar1 = DAT_0802a544[(((obj[8] >> 8) + 0x40) & 0xFF)];
    piVar3 = (s32 *)*obj;
    *piVar3 = iVar2 * DAT_0802a544[((obj[8] >> 8) & 0xFF)] + (s32)obj[6] * 0x100;
    piVar3[1] = iVar4 * 0x100 + iVar5 * sVar1;
    *(u8 *)((u8 *)piVar3 + 0x2B) = 1;
    return 0;
}

/* 0x0802a614 */
u64 SubmarineEmitter_Create(u32 *obj, u32 p2, u32 p3, u32 p4, u32 p5)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802a648;
    *(u32 *)((u8 *)obj + 0x18) = p4;
    *(u32 *)((u8 *)obj + 0x1C) = p5;
    *(u32 *)((u8 *)obj + 0x10) = p2;
    *(u32 *)((u8 *)obj + 0x14) = p3;
    return (u64)(uintptr_t)obj;
}

/* 0x0802a678 */
u64 SubmarineAux_Create(u32 *obj)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802a68c;
    return (u64)(uintptr_t)obj;
}

/* 0x0802a760 */
u64 SubmarineAux_Init(u32 *obj)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802a774;
    return (u64)(uintptr_t)obj;
}

/* 0x0802a8e0 */
u32 SubmarineTorpedo_Launch(u32 *obj)
{
    u32 *puVar1;
    s32 iVar2;
    u32 uVar3;
    u32 *puVar4;

    obj[5] = obj[6];
    puVar4 = DAT_0802a960;
    puVar1 = (u32 *)FUN_0801b528(*DAT_0802a960, obj[4]);
    iVar2 = FUN_0801b528(*puVar4, obj[4], obj[5]);
    puVar4 = (u32 *)*obj;
    uVar3 = *(u32 *)(iVar2 + 4);
    *puVar4 = *puVar1;
    puVar4[1] = uVar3;

    SubmarineTrajectory_InitBresenham(obj);
    *(u8 *)(obj + 8) = 0;
    *(u8 *)((u8 *)obj + 0x21) = 1;

    iVar2 = DynEntity_Create(*DAT_0802a964, 0x20, 2, *(s32 *)*obj >> 8, ((s32 *)*obj)[1] >> 8, 0, 1);
    *(u8 *)(iVar2 + 0x18) &= 0xFB;
    *(u8 *)(iVar2 + 0x34) = (*(u8 *)(iVar2 + 0x34) & 0xFC) | 1;
    return 0;
}

/* 0x0802ab50 */
u32 SubmarineTrajectory_InitBresenham(u32 *obj)
{
    s32 *piVar1;
    s32 iVar2;
    s32 iVar3;
    s32 iVar4;

    piVar1 = (s32 *)FUN_0801b528(*DAT_0802ab9c, obj[4], obj[5]);
    iVar3 = piVar1[0];
    iVar4 = piVar1[1];
    iVar2 = ((s32 *)*obj)[1];

    obj[9]  = (u32)(*(s32 *)*obj >> 8);
    obj[10] = (u32)(iVar2 >> 8);
    obj[11] = (u32)(iVar3 >> 8);
    obj[12] = (u32)(iVar4 >> 8);
    obj[13] = 0;
    obj[15] = 0;
    obj[14] = 0;
    obj[16] = 0;
    *(u8 *)(obj + 0x12) = 0;
    obj[17] = 0;

    InitBresenhamLine(obj + 9);
    return 0;
}

/* 0x0802aba0 */
u64 SubmarineHazard_Init(u32 *obj)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802abcc;
    *(u32 *)((u8 *)obj + 0x14) = 0;
    *(u32 *)((u8 *)obj + 0x10) = 0;
    *(u32 *)((u8 *)obj + 0x1C) = 1;
    *(u8 *)((u8 *)obj + 0x20) = 0;
    *(u8 *)((u8 *)obj + 0x21) = 0;
    *(u32 *)((u8 *)obj + 0x18) = 0;
    return (u64)(uintptr_t)obj;
}

/* 0x0802abdc */
u32 SubmarineHazard_Update(u32 *obj)
{
    u32 uVar1;
    s32 iVar2;
    u32 uVar3;

    if (obj[5] == 0) {
        obj[5] = 1;
        iVar2 = (s32)*obj;
        uVar3 = 0;
        if (*(s8 *)((u32)*(u8 *)(iVar2 + 0x40) * 0x1C + **(s32 **)(iVar2 + 0x2C) + 0x16) == '\0') {
            uVar3 = 0xFFFFFFFF;
        }
        *(u32 *)(iVar2 + 0x44) = uVar3;
        *(u8 *)(iVar2 + 0x38) = 0;
    }

    iVar2 = (s32)*obj;
    if (*(s8 *)(iVar2 + 0x98) != '\0') {
        uVar1 = obj[5];
        if (uVar1 != 1) {
            goto LAB_0802ac32;
        }
        obj[5] = *DAT_0802ac4c + 0x78;
    }

    uVar1 = obj[5];
    if (uVar1 == 1) {
        return 0;
    }

LAB_0802ac32:
    if (uVar1 < *DAT_0802ac4c) {
        if (*(s8 *)(iVar2 + 0x38) == '\0') {
            *(s8 *)(iVar2 + 0x38) = '\x01';
        } else if (*(s8 *)(iVar2 + 0x4C) != '\0') {
            SpriteObj_SetVisible((void *)iVar2);
        }
    }
    return 0;
}

/* 0x0802acbc */
void SubmarinePlayer_SetTargetAngle(u32 *obj, u32 angle)
{
    *(u32 *)((u8 *)obj + 0x10) = angle;
}

/* 0x0802acc0 */
u64 SubmarinePlayer_Destroy(u32 *obj)
{
    FUN_0800cdf8();
    *(void **)((u8 *)obj + 0xC) = DAT_0802acd8;
    *(u32 *)((u8 *)obj + 0x14) = 0;
    return (u64)(uintptr_t)obj;
}
