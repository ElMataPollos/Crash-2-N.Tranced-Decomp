/*
 * src/engine/text/dialogue.c
 *
 * Motor de Diálogos, Selección Multilingüe y Gestión de Estados
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x08002988 - 0x080037e8 (19 funciones).
 */

#include "engine/dialogue.h"

/* Declaraciones externas del motor y librerías GBA */
extern void *FUN_080273ec(u32 size);
extern void  FUN_080273e0(void *ptr);
extern void  Display_ShowBg0(void);
extern void  StepBresenhamLine(void *ctx);
extern void  IwramFree(void *ptr);
extern void *IwramAlloc(u32 size);
extern void  CinematicDirector_SetActive(u32 obj, u32 active);
extern void  CinematicDirector_Destroy(u32 obj, u32 mode);
extern s16   Sound_SelectDriverConfig(u32 cfg);
extern void  CpuSet(const void *src, void *dst, u32 control);
extern void  FUN_0805b064(u32 mode, const void *ptr);
extern s16   FUN_0805b3cc(u16 offset, void *dst);
extern s16   FUN_0805b1e8(u16 offset, void *dst);
extern u32   FUN_08001b84(u32 ctx);
extern void  FUN_08001bb0(u32 ctx, u32 val);
extern void  FUN_08001bc4(u32 ctx, u32 val);
extern void  FUN_08001c50(u32 ctx);
extern void  FUN_08001c74(u32 ctx);
extern s32   BrightnessFade_IsActive(void *ctx, ...);
extern void  MemCopy32(void *dst, const void *src, u32 size);
extern void  PaletteCache_Reset(u32 cache);
extern void  FrameLimiter_WaitForVBlank(void);
extern void  KeyInput_Update(u32 input);
extern void *MagmaSphere_SaveGameState(u32 ptr);
extern void  FlashStorage_FreeStreamBuffer(s32 stream);
extern void  FlashStorage_CloseStream(s32 stream, u32 mode);

/* Trampolines Thumb para llamadas a métodos virtuales */
extern void *_call_via_r1(void *arg0, void (*func)(void *));
extern void *_call_via_r2(void *arg0, void *arg1, void (*func)(void *, void *));

/* Punteros y literales de baserom.gba */
extern int   *DAT_08002bf4;
extern char  *DAT_08002cf0;
extern u16   *DAT_08002cf4;
extern void  *DAT_08002cf8;
extern u16   *DAT_08002d10;
extern char  *DAT_08002d88;
extern u16   *DAT_08002d8c;
extern u16   *DAT_08002dac;
extern int   *DAT_08002e38;
extern int   *DAT_08002ecc;
extern u32    DAT_08002ef0;
extern void  *DAT_080030d4;
extern u32    DAT_080030d8;
extern u32    DAT_080030dc;
extern u32   *DAT_0800347c;
extern int   *DAT_08003480;
extern u32   *DAT_08003484;
extern int   *DAT_08003490;
extern u32   *DAT_080034f4;
extern u8    *DAT_080034f8;
extern int   *DAT_080034fc;
extern u32   *DAT_08003500;
extern u32    DAT_08003668[];
extern u32   *DAT_08003708;
extern u32   *DAT_0800370c;
extern u32   *DAT_08003710;
extern u32   *DAT_080037e4;
extern void  *DAT_0800384c[];

/* 0x08002988: Cierra la visualización del fondo y limpia la interpolación */
void Dialogue_CloseAndReset(void *ctx)
{
    Display_ShowBg0();
    StepBresenhamLine(ctx);
}

/* 0x080029a0: Libera los buffers de diálogo y memoria dinámica IWRAM */
void Dialogue_Free(void *ctx, u32 flags)
{
    int iVar1;

    Dialogue_CloseAndReset(ctx);
    if ((u8 *)ctx != (u8 *)-0xd0) {
        for (iVar1 = (int)ctx + 0x3f0; (int)ctx + 0xd0 != iVar1; iVar1 -= 200) {
        }
    }
    if ((flags & 1) != 0) {
        IwramFree(ctx);
    }
}

/* 0x080029d8: Inicializa los registros y 4 buffers de texto de diálogo */
void *Dialogue_InitBuffers(void *ctx)
{
    u32 *puVar1;
    int iVar2;

    *(u32 *)((u8 *)ctx + 0xc4) = 0;
    *(u32 *)((u8 *)ctx + 200) = 0;
    *(u32 *)((u8 *)ctx + 0xcc) = 0x7f;
    iVar2 = 3;
    puVar1 = (u32 *)((u8 *)ctx + 0x18c);
    do {
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[2] = 0x7f;
        puVar1 += 0x32;
        iVar2--;
    } while (iVar2 != -1);
    Dialogue_CloseAndReset(ctx);
    *((u8 *)ctx + 5) = 0;
    return ctx;
}

/* 0x08002bc0: Destruye el director cinemático asociado al diálogo */
void Dialogue_CleanupCinematic(void *ctx, u32 flags)
{
    int *piVar1 = DAT_08002bf4;
    int iVar2;

    CinematicDirector_SetActive(*DAT_08002bf4, 0);
    iVar2 = *piVar1;
    if (iVar2 != 0) {
        CinematicDirector_Destroy(iVar2, 3);
    }
    *piVar1 = 0;
    if ((flags & 1) != 0) {
        FUN_080273e0(ctx);
    }
}

/* 0x08002c80: Transfiere un bloque a la memoria no volátil / Flash mediante DMA con sincronización */
s32 Dialogue_VBlankWaitDMA(const void *src, u32 size)
{
    u16 uVar1;
    char *pcVar3 = DAT_08002cf0;
    s16 sVar4;
    u32 uVar6;
    u8 *puVar7;
    u32 uVar8;
    u8 stack_buf[512];

    puVar7 = stack_buf;
    if (*DAT_08002cf0 != '\0') {
        sVar4 = Sound_SelectDriverConfig(4);
        if (sVar4 != 0) {
            return -1;
        }
        *pcVar3 = '\0';
    }
    CpuSet(src, stack_buf, (size & 0x3fffff) >> 1);
    uVar8 = (size + 7) >> 3;
    uVar1 = *DAT_08002cf4;
    *DAT_08002cf4 = 0;
    FUN_0805b064(2, DAT_08002cf8);
    uVar6 = 0;
    if (uVar8 != 0) {
        do {
            sVar4 = FUN_0805b3cc((u16)uVar6, puVar7);
            if (sVar4 != 0) {
                *DAT_08002d10 = uVar1;
                return -1;
            }
            puVar7 += 8;
            uVar6++;
        } while ((int)uVar6 < (int)uVar8);
    }
    *DAT_08002cf4 = uVar1;
    return 0;
}

/* 0x08002d14: Lee bloques de diálogo desde almacenamiento Flash */
s32 Dialogue_SetupVBlankWait(void *dst, u32 size)
{
    u16 uVar1;
    char *pcVar3 = DAT_08002d88;
    s16 sVar4;
    u32 uVar6;
    u8 *puVar7;
    u32 uVar8;
    u8 stack_buf[512];

    puVar7 = stack_buf;
    if (*DAT_08002d88 != '\0') {
        sVar4 = Sound_SelectDriverConfig(4);
        if (sVar4 != 0) {
            return -1;
        }
        *pcVar3 = '\0';
    }
    uVar8 = (size + 7) >> 3;
    uVar1 = *DAT_08002d8c;
    *DAT_08002d8c = 0;
    uVar6 = 0;
    if (uVar8 != 0) {
        do {
            sVar4 = FUN_0805b1e8((u16)uVar6, puVar7);
            if (sVar4 != 0) {
                *DAT_08002dac = uVar1;
                return -1;
            }
            puVar7 += 8;
            uVar6++;
        } while ((int)uVar6 < (int)uVar8);
    }
    *DAT_08002d8c = uVar1;
    CpuSet(stack_buf, dst, (size & 0x3fffff) >> 1);
    return 0;
}

/* 0x08002db0: Actualiza la sincronización del audio en diálogos */
s32 Dialogue_UpdateAudioStream(void *ctx)
{
    int *piVar1 = DAT_08002e38;
    u32 uVar2;
    int iVar3;
    bool bVar6 = (*(int *)(*DAT_08002e38 + 4) == 1);
    int iVar5;

    uVar2 = FUN_08001b84(*DAT_08002e38);
    BrightnessFade_IsActive(ctx);
    if (bVar6) {
        FUN_08001bb0(*piVar1, 0);
        while (*(char *)(*piVar1 + 0x50) != '\0' || *(char *)(*piVar1 + 0x51) != '\0') {
        }
        FUN_08001c74(*piVar1);
    }
    iVar5 = 0;
    do {
        iVar3 = BrightnessFade_IsActive(ctx, 0x200);
        piVar1 = DAT_08002e38;
        iVar5++;
        if (iVar5 > 4) break;
    } while (iVar3 != 0);
    if (bVar6) {
        FUN_08001c50(*DAT_08002e38);
        FUN_08001bc4(*piVar1, uVar2);
    }
    if (iVar3 == 0) {
        return 0;
    }
    return 4;
}

/* 0x08002e48: Avanza la pista de voz del diálogo y verifica cabeceras */
s32 Dialogue_StepVoiceAudio(void *ctx)
{
    int *piVar1 = DAT_08002ecc;
    char cVar2;
    u32 uVar3;
    int iVar4;
    int iVar6;
    bool bVar7 = (*(int *)(*DAT_08002ecc + 4) == 1);

    uVar3 = FUN_08001b84(*DAT_08002ecc);
    if (bVar7) {
        FUN_08001bb0(*piVar1, 0);
        while (*(char *)(*piVar1 + 0x50) != '\0' || *(char *)(*piVar1 + 0x51) != '\0') {
        }
        FUN_08001c74(*piVar1);
    }
    iVar6 = 0;
    do {
        iVar4 = BrightnessFade_IsActive(ctx, 0x200);
        piVar1 = DAT_08002ecc;
        iVar6++;
        if (iVar6 > 2) break;
    } while (iVar4 != 0);
    if (bVar7) {
        FUN_08001c50(*DAT_08002ecc);
        FUN_08001bc4(*piVar1, uVar3);
    }
    if (iVar4 == 0) {
        if (*(char *)((u8 *)ctx + 0x1f8) == 'C') {
            if (*(char *)((u8 *)ctx + DAT_08002ef0) == '!') {
                cVar2 = (char)BrightnessFade_IsActive(ctx);
                if (cVar2 == '\0') {
                    uVar3 = 3;
                } else {
                    uVar3 = 0;
                }
            } else {
                uVar3 = 1;
            }
        } else {
            uVar3 = 2;
        }
    } else {
        uVar3 = 4;
    }
    return (s32)uVar3;
}

/* 0x08002fb0: Verifica la suma de comprobación del buffer de texto */
s32 Dialogue_CheckTextState(const s32 *buf)
{
    s32 iVar1;
    s32 iVar2;
    s32 iVar3 = 0;
    const s32 *piVar4 = buf;

    for (iVar2 = 0x7e; iVar2 >= 0; iVar2--) {
        iVar1 = *piVar4++;
        iVar3 += iVar1;
    }
    return (iVar3 == buf[0x7f]);
}

/* 0x08002fdc: Calcula y graba la suma de comprobación en la posición 0x7F */
void Dialogue_CheckTextBuffer(s32 *buf)
{
    s32 iVar1;
    s32 iVar2;
    s32 iVar3 = 0;
    s32 *piVar4 = buf;

    for (iVar2 = 0x7e; iVar2 >= 0; iVar2--) {
        iVar1 = *piVar4++;
        iVar3 += iVar1;
    }
    buf[0x7f] = iVar3;
}

/* 0x08003010: Copia una ranura de texto (108 bytes) al destino */
void Dialogue_CopyTextEntry(void *ctx, s32 slot, void *dst)
{
    if (*(char *)((u8 *)ctx + 500 + slot) == '\0') {
        MemCopy32(dst, (u8 *)ctx + slot * DIALOGUE_SLOT_SIZE, DIALOGUE_SLOT_SIZE);
    }
}

/* 0x08003064: Marca una ranura de texto como leída y actualiza la suma de verificación */
void Dialogue_MarkTextSeen(void *ctx, s32 slot)
{
    *(u8 *)((u8 *)ctx + 500 + slot) = 1;
    Dialogue_CheckTextBuffer((s32 *)ctx);
}

/* 0x0800307c: Prepara la transferencia DMA para 4 ranuras de diálogo con marcas 'C' y '!' */
void Dialogue_SetupDmaTransfer(void *ctx)
{
    int iVar1 = (int)DAT_080030d4;
    u16 local_10[2];

    local_10[0] = 0;
    *(u16 **)DAT_080030d4 = local_10;
    *(int *)(iVar1 + 4) = (int)ctx;
    *(u32 *)(iVar1 + 8) = DAT_080030d8;
    for (iVar1 = 0; iVar1 < DIALOGUE_MAX_SLOTS; iVar1++) {
        Dialogue_MarkTextSeen(ctx, iVar1);
    }
    *(u8 *)((u8 *)ctx + 0x1f8) = 0x43;
    *(u8 *)((u8 *)ctx + DAT_080030dc) = 0x21;
    *(u8 *)((u8 *)ctx + 0x1fa) = 0;
    *(u8 *)((u8 *)ctx + 0x1fb) = 0;
    Dialogue_CheckTextBuffer((s32 *)ctx);
}

/* 0x080030e0: Comprueba si una ranura de texto ha sido vista */
u8 Dialogue_GetTextSeenFlag(void *ctx, s32 slot)
{
    return *(u8 *)((u8 *)ctx + 500 + slot);
}

/* 0x08003434: Bucle principal del motor de diálogo y escenas interactivas */
u32 Dialogue_RunMainLoop(void *param1, s32 param2, u32 param3)
{
    u8 bVar1;
    int *piVar2;
    int iVar3;

    PaletteCache_Reset(*DAT_0800347c);
    piVar2 = DAT_08003480;
    FUN_080273ec(sizeof(struct dialogue_context));
    iVar3 = (int)Dialogue_AllocateContext(param1);
    *piVar2 = iVar3;
    *(void **)(iVar3 + 0xc) = param1;
    *(u32 *)(iVar3 + 4) = 0;
    *(u8 *)(iVar3 + 8) = 0;
    *(u8 *)(*piVar2 + 0x5c) = 0;
    Dialogue_InitOptionFlags((void *)*piVar2, param3);
    if (param2 == -1) {
        *(u32 *)(*piVar2 + 0x10) = *DAT_08003484;
        piVar2 = DAT_08003490;
    } else {
        *(s32 *)(*piVar2 + 0x10) = param2;
        piVar2 = DAT_08003490;
    }
    while (true) {
        FontRender_RenderFrame((void *)*piVar2);
        FrameLimiter_WaitForVBlank();
        FontRender_CommitVramDma((void *)*piVar2);
        if (*(char *)(*piVar2 + 8) != '\0') break;
        KeyInput_Update(*DAT_080034f4);
        Dialogue_ProcessInputAndAnims((void *)*piVar2, *(u16 *)(DAT_080034f8 + 2));
    }
    BrightnessFade_IsActive(0, 1, 0);
    piVar2 = DAT_080034fc;
    iVar3 = *DAT_080034fc;
    bVar1 = *(u8 *)(iVar3 + 0x5c);
    if (iVar3 != 0) {
        Dialogue_FreeContext((void *)iVar3, 3);
    }
    *piVar2 = 0;
    PaletteCache_Reset(*DAT_08003500);
    return (u32)bVar1;
}

/* 0x080035ac: Configura las opciones seleccionables de diálogo según las banderas */
void Dialogue_InitOptionFlags(void *ctx, u32 flags)
{
    u32 *puVar1;
    int iVar2 = 0;

    *(u32 *)((u8 *)ctx + 0x18) = flags;
    puVar1 = DAT_08003668;
    if ((flags & 2) != 0) {
        *(u32 *)((u8 *)ctx + 0x24) = *DAT_08003668;
        *(u32 *)((u8 *)ctx + 0x28) = 0;
        *(u32 *)((u8 *)ctx + 0x2c) = puVar1[1];
        *(u32 *)((u8 *)ctx + 0x30) = 1;
        iVar2 = 2;
    }
    if ((*(u32 *)((u8 *)ctx + 0x18) & 1) != 0) {
        *(u32 *)((u8 *)ctx + 0x24 + iVar2 * 8) = DAT_08003668[2];
        *(u32 *)((u8 *)ctx + 0x28 + iVar2 * 8) = 2;
        iVar2++;
    }
    if ((*(u32 *)((u8 *)ctx + 0x18) & 4) != 0) {
        *(u32 *)((u8 *)ctx + 0x24 + iVar2 * 8) = DAT_08003668[3];
        *(u32 *)((u8 *)ctx + 0x28 + iVar2 * 8) = 3;
        iVar2++;
    }
    if ((*(u32 *)((u8 *)ctx + 0x18) & 0x10) != 0) {
        *(u32 *)((u8 *)ctx + 0x24 + iVar2 * 8) = DAT_08003668[4];
        *(u32 *)((u8 *)ctx + 0x28 + iVar2 * 8) = 4;
        iVar2++;
    }
    if ((*(u32 *)((u8 *)ctx + 0x18) & 0x20) != 0) {
        *(u32 *)((u8 *)ctx + 0x24 + iVar2 * 8) = DAT_08003668[5];
        *(u32 *)((u8 *)ctx + 0x28 + iVar2 * 8) = 5;
        iVar2++;
    }
    *(s32 *)((u8 *)ctx + 0x54) = iVar2;
    *(u32 *)((u8 *)ctx + 0x10) = 0;
    *(u32 *)((u8 *)ctx + 0x14) = 0;
}

/* 0x0800366c: Reserva e inicializa el contexto de visualización de diálogo */
void *Dialogue_AllocateContext(void *ctx)
{
    u32 *puVar1;
    void *uVar2;

    uVar2 = FUN_080273ec(0x200);
    Dialogue_SetupDmaTransfer(uVar2);
    *(void **)((u8 *)ctx + 200) = uVar2;
    uVar2 = FUN_080273ec(0x200);
    Dialogue_SetupDmaTransfer(uVar2);
    *(void **)((u8 *)ctx + 0xcc) = uVar2;
    PaletteCache_Reset(*DAT_08003708);
    FontRender_InitDialogueOam(ctx);
    FontRender_SetupBgMode(ctx);
    FontRender_UpdateTextBox(ctx);
    uVar2 = MagmaSphere_SaveGameState(*DAT_0800370c);
    FontRender_LoadLevelStats(ctx, (u8 *)ctx + 100, uVar2);
    FontRender_DrawDialogueText(ctx, *(void **)((u8 *)ctx + 200));
    puVar1 = DAT_08003710;
    IwramAlloc(0x408);
    *puVar1 = (u32)BrightnessFade_IsActive;
    *(u8 *)((u8 *)ctx + 0x5c) = 0;
    return ctx;
}

/* 0x08003714: Libera los sprites y buffers del contexto de diálogo */
void Dialogue_FreeContext(void *ctx, u32 flags)
{
    int iVar1;
    int *piVar2;
    int *piVar3;
    int iVar4;

    if (*DAT_080037e4 != 0) {
        Dialogue_Free((void *)*DAT_080037e4, 3);
    }
    FUN_080273e0(*(void **)((u8 *)ctx + 0xcc));
    FUN_080273e0(*(void **)((u8 *)ctx + 200));
    iVar4 = 0;
    piVar3 = (int *)((u8 *)ctx + 0xf8);
    piVar2 = (int *)((u8 *)ctx + 0xe4);
    do {
        iVar1 = *piVar2;
        if (iVar1 != 0) {
            _call_via_r2((void *)(iVar1 + *(s16 *)(*(int *)(iVar1 + 0x24) + 0x58)),
                         (void *)3,
                         *(void (**)(void *, void *))(*(int *)(iVar1 + 0x24) + 0x5c));
        }
        iVar1 = *piVar3;
        if (iVar1 != 0) {
            _call_via_r2((void *)(iVar1 + *(s16 *)(*(int *)(iVar1 + 0x24) + 0x58)),
                         (void *)3,
                         *(void (**)(void *, void *))(*(int *)(iVar1 + 0x24) + 0x5c));
        }
        iVar1 = *(int *)((u8 *)ctx + 0x10c + iVar4 * 4);
        if (iVar1 != 0) {
            _call_via_r2((void *)(iVar1 + *(s16 *)(*(int *)(iVar1 + 0x24) + 0x58)),
                         (void *)3,
                         *(void (**)(void *, void *))(*(int *)(iVar1 + 0x24) + 0x5c));
        }
        piVar3++;
        piVar2++;
        iVar4++;
    } while (iVar4 < 5);
    FlashStorage_FreeStreamBuffer(*(s32 *)((u8 *)ctx + 800));
    iVar4 = *(s32 *)((u8 *)ctx + 800);
    if (iVar4 != 0) {
        FlashStorage_CloseStream(iVar4, 3);
    }
    if ((flags & 1) != 0) {
        FUN_080273e0(ctx);
    }
}

/* 0x080037e8: Procesa la animación virtual y el estado actual del diálogo */
void Dialogue_ProcessInputAndAnims(void *ctx, u16 keys)
{
    int iVar2;
    int iVar3;
    struct dialogue_context *dctx = (struct dialogue_context *)ctx;

    for (iVar3 = 0; iVar3 < DIALOGUE_MAX_SPRITE_OBJS; iVar3++) {
        void *obj = dctx->spriteObjsA[iVar3];
        if (obj != NULL) {
            iVar2 = *(int *)((u8 *)obj + 0x24);
            _call_via_r1((void *)((u8 *)obj + *(s16 *)(iVar2 + 0x20)),
                         *(void (**)(void *))(iVar2 + 0x24));
        }
        obj = dctx->spriteObjsB[iVar3];
        if (obj != NULL) {
            iVar2 = *(int *)((u8 *)obj + 0x24);
            _call_via_r1((void *)((u8 *)obj + *(s16 *)(iVar2 + 0x20)),
                         *(void (**)(void *))(iVar2 + 0x24));
        }
        obj = dctx->spriteObjsC[iVar3];
        if (obj != NULL) {
            iVar2 = *(int *)((u8 *)obj + 0x24);
            _call_via_r1((void *)((u8 *)obj + *(s16 *)(iVar2 + 0x20)),
                         *(void (**)(void *))(iVar2 + 0x24));
        }
    }
    if (dctx->state < 0xd) {
        typedef void (*DialogueStateHandler)(void *, u16);
        DialogueStateHandler *handlerTable = (DialogueStateHandler *)DAT_0800384c;
        handlerTable[dctx->state](dctx, keys);
        return;
    }
    dctx->animTimer = (dctx->animTimer + 1) & 0xff;
    dctx->frameCount++;
}
