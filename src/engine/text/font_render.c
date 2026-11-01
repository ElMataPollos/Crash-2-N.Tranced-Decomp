/*
 * src/engine/text/font_render.c
 *
 * Motor de Renderizado de Fuentes, OAM y Presentación de Textos y Diálogos
 * Crash Bandicoot 2: N-Tranced (GBA)
 *
 * Reconstrucción exacta 1 a 1 de baserom.gba según desensamblado Thumb de Ghidra.
 * Rango ROM: 0x080050d8 - 0x080057b8 (7 funciones).
 */

#include "engine/dialogue.h"

/* Declaraciones de funciones del motor y subsistemas gráficos */
extern void *FUN_080273ec(u32 size);
extern u32   FUN_080097b0(void);
extern void *SpriteObj_GetFrame(u32 bankSet, u32 frameId);
extern void  FUN_0800962c(u32 obj);
extern void  FUN_08009620(u32 obj);
extern void  FUN_0800956c(u32 obj, u32 param);
extern void  OamBuffer_Reset(u32 buf);
extern void  OamBuffer_HideUnused(u32 buf);
extern void  OamBuffer_Commit(u32 buf);
extern void  FrameLimiter_WaitForVBlank(void);
extern void  PaletteCache_Reset(u32 cache);
extern void  PaletteCache_Tick(u32 cache);
extern void  PaletteCache_CommitDma(u32 cache);
extern void  VramDmaQueue_Process(void);
extern void  FUN_08029390(u32 font, u32 tileBase);
extern void  ObjVramCursor_ResetBuffer(u32 cursor, u32 offset);
extern void  ObjVramCursor_Rewind(u32 cursor);
extern u32   FlashStorage_OpenStream(void);
extern void  FlashStorage_InitStreamBuffer(u32 stream, void *src, void *dst, u32 size);
extern u8    FlashStorage_CheckTimeout(u32 stream);
extern void  FlashStorage_DmaWriteChannel(u32 stream, void *src, u32 dst, u32 size);
extern void  FlashStorage_StepStreamBuffer(u32 stream);
extern s32   BrightnessFade_IsActive(u32 p1, u32 p2, u32 p3);

/* Funciones estadísticas de guardado y progreso */
extern u32 LevelStats_CountClearGems(const void *data);
extern u32 LevelStats_CountAllRelics(const void *data);
extern u32 LevelStats_GetGemFlags(const void *data);
extern u32 LevelStats_CountCrystals(const void *data);
extern u32 LevelStats_CalcCompletionPercent(const void *data);

/* Variables globales y literales de baserom.gba */
extern u32 *DAT_08005274;
extern u32 *DAT_08005278;
extern u32 *DAT_0800527c;
extern u32 *DAT_08005280;
extern u32 *DAT_08005284;
extern u32 *DAT_08005288;
extern void *DAT_080052f0;
extern void *DAT_080052f4;
extern u16 *DAT_080052f8;
extern u32 *DAT_080056ac;
extern u32 *DAT_080056b0;
extern void *DAT_080056b4[];
extern u32 *DAT_08005748;
extern u32 *DAT_08005828;
extern u32 *DAT_0800582c;

/* 0x080050d8: Inicializa las posiciones y los objetos OAM para los sprites de diálogo */
void FontRender_InitDialogueOam(void *ctx)
{
    int iVar1;
    void *uVar2;
    u32 *puVar3 = DAT_08005274;
    int *piVar4;
    int iVar5;
    int iVar6;
    u32 **coords;

    OamBuffer_Reset(*DAT_08005274);
    OamBuffer_HideUnused(*puVar3);
    FrameLimiter_WaitForVBlank();
    OamBuffer_Commit(*puVar3);
    PaletteCache_Reset(*DAT_08005278);
    FUN_08029390(*DAT_0800527c, 0);
    FUN_08029390(*DAT_08005280, 0);
    ObjVramCursor_ResetBuffer(*DAT_08005284, 0);
    puVar3 = DAT_08005288;
    iVar6 = 0;
    do {
        iVar5 = iVar6 * 4;
        piVar4 = (int *)((u8 *)ctx + 0xe4 + iVar5);
        FUN_080273ec(0x60);
        iVar1 = FUN_080097b0();
        *piVar4 = iVar1;
        uVar2 = SpriteObj_GetFrame(*puVar3, 0x18);
        iVar1 = *piVar4;
        *(void **)(iVar1 + 0x2c) = uVar2;
        *(u8 *)(iVar1 + 0x40) = 0;
        FUN_0800962c(iVar1);
        FUN_08009620(iVar1);
        FUN_0800956c(iVar1, 0);
        *(u16 *)(*piVar4 + 0x50) = 0x80;

        piVar4 = (int *)((u8 *)ctx + 0xf8 + iVar5);
        FUN_080273ec(0x60);
        iVar1 = FUN_080097b0();
        *piVar4 = iVar1;
        uVar2 = SpriteObj_GetFrame(*puVar3, 0x19);
        iVar1 = *piVar4;
        *(void **)(iVar1 + 0x2c) = uVar2;
        *(u8 *)(iVar1 + 0x40) = 2;
        FUN_0800962c(iVar1);
        FUN_08009620(iVar1);
        FUN_0800956c(iVar1, 0);
        *(u16 *)(*piVar4 + 0x50) = 0x80;

        piVar4 = (int *)((u8 *)ctx + 0x10c + iVar5);
        FUN_080273ec(0x60);
        iVar1 = FUN_080097b0();
        *piVar4 = iVar1;
        uVar2 = SpriteObj_GetFrame(*puVar3, 0x1d);
        iVar1 = *piVar4;
        *(void **)(iVar1 + 0x2c) = uVar2;
        *(u8 *)(iVar1 + 0x40) = 0;
        FUN_0800962c(iVar1);
        FUN_08009620(iVar1);
        FUN_0800956c(iVar1, 0);
        *(u16 *)(*piVar4 + 0x50) = 0x80;
        iVar6++;
    } while (iVar6 < DIALOGUE_MAX_SPRITE_OBJS);

    coords = *(u32 ***)((u8 *)ctx + 0xe4);
    ((u32 *)coords)[0] = 0x1400;
    ((u32 *)coords)[1] = 0x2800;

    coords = *(u32 ***)((u8 *)ctx + 0xf8);
    ((u32 *)coords)[0] = 0x1400;
    ((u32 *)coords)[1] = 0x5000;

    coords = *(u32 ***)((u8 *)ctx + 0xfc);
    ((u32 *)coords)[0] = 0x1400;
    ((u32 *)coords)[1] = 0x3c00;

    coords = *(u32 ***)((u8 *)ctx + 0x100);
    ((u32 *)coords)[0] = 0x1400;
    ((u32 *)coords)[1] = 0x4b00;

    coords = *(u32 ***)((u8 *)ctx + 0x10c);
    ((u32 *)coords)[0] = 0x7800;
    ((u32 *)coords)[1] = 0x5000;
}

/* 0x0800528c: Configura el modo de fondo BG, inicializa stream de Flash y registros */
void FontRender_SetupBgMode(void *ctx)
{
    u16 *puVar1;
    u32 uVar2;
    u8 *pbVar3 = (u8 *)((u32 *)ctx + 0x16);

    pbVar3[0] = 0;
    pbVar3[1] = 0;
    *pbVar3 = (*pbVar3 & 0xf8) | 0x44;
    *(u8 *)((int)ctx + 0x59) |= 0x14;
    *(u32 *)ctx = 0;

    FUN_080273ec(0x2c0);
    uVar2 = FlashStorage_OpenStream();
    ((u32 *)ctx)[200] = uVar2;
    FlashStorage_InitStreamBuffer(uVar2, DAT_080052f0, DAT_080052f4, 0xf0);

    puVar1 = DAT_080052f8;
    *DAT_080052f8 = 0xff;
    puVar1[2] = 0x10;
    *(u8 *)((u8 *)ctx + 0xc9) = 1;
}

/* 0x080052fc: Renderiza el texto de diálogo multilingüe y estadísticas de progreso */
void FontRender_DrawDialogueText(void *ctx, void *src)
{
    char cVar1;
    u32 uVar2;
    u32 *puVar3;
    int iVar4 = 0;
    u8 slotBuffer[DIALOGUE_SLOT_SIZE];

    puVar3 = (u32 *)((u8 *)ctx + 0x78);
    do {
        cVar1 = (char)Dialogue_GetTextSeenFlag(src, iVar4);
        if (cVar1 == '\0') {
            Dialogue_CopyTextEntry(src, iVar4, slotBuffer);
            uVar2 = LevelStats_CountClearGems(slotBuffer);
            puVar3[1] = uVar2;
            uVar2 = LevelStats_CountAllRelics(slotBuffer);
            puVar3[2] = uVar2;
            uVar2 = LevelStats_GetGemFlags(slotBuffer);
            puVar3[3] = uVar2;
            uVar2 = LevelStats_CountCrystals(slotBuffer);
            puVar3[4] = uVar2;
            uVar2 = LevelStats_CalcCompletionPercent(slotBuffer);
            *puVar3 = uVar2;
        }
        puVar3 += 5;
        iVar4++;
    } while (iVar4 < DIALOGUE_MAX_SLOTS);
}

/* 0x08005358: Actualiza la caja de texto y refresca la secuencia de stream si es necesario */
void FontRender_UpdateTextBox(void *ctx)
{
    int iVar1;
    u32 *puVar2 = (u32 *)((u8 *)ctx + 200);

    iVar1 = Dialogue_UpdateAudioStream((void *)*puVar2);
    if ((u32)(iVar1 - 1) < 4) {
        Dialogue_SetupDmaTransfer((void *)*puVar2);
        Dialogue_UpdateAudioStream((void *)*puVar2);
    }
}

/* 0x0800537c: Extrae y desglosa las estadísticas de nivel (gemas, reliquias, cristales, %) */
void FontRender_LoadLevelStats(void *ctx, void *stats, void *saveData)
{
    u32 *out = (u32 *)stats;
    u32 uVar1;

    uVar1 = LevelStats_CountClearGems(saveData);
    out[1] = uVar1;
    uVar1 = LevelStats_CountAllRelics(saveData);
    out[2] = uVar1;
    uVar1 = LevelStats_GetGemFlags(saveData);
    out[3] = uVar1;
    uVar1 = LevelStats_CountCrystals(saveData);
    out[4] = uVar1;
    uVar1 = LevelStats_CalcCompletionPercent(saveData);
    *out = uVar1;
}

/* 0x0800567c: Despacha el fotograma de diálogo actual mediante la tabla de 13 estados */
void FontRender_RenderFrame(void *ctx)
{
    u32 *puVar1;
    struct dialogue_context *dctx = (struct dialogue_context *)ctx;

    OamBuffer_Reset(*DAT_080056ac);
    puVar1 = DAT_080056b0;
    ObjVramCursor_Rewind(*DAT_080056b0);
    ObjVramCursor_ResetBuffer(*puVar1, 0x200);

    if (dctx->state < 0xd) {
        typedef void (*RenderStateHandler)(void *);
        RenderStateHandler *renderTable = (RenderStateHandler *)DAT_080056b4;
        renderTable[dctx->state](ctx);
        return;
    }
    OamBuffer_HideUnused(*DAT_08005748);
}

/* 0x080057b8: Sincroniza y vuelca el framebuffer OAM y transferencias VRAM DMA */
void FontRender_CommitVramDma(void *ctx)
{
    char cVar1;
    u32 *puVar2 = DAT_08005828;
    struct dialogue_context *dctx = (struct dialogue_context *)ctx;

    *(vu16 *)0x04000000 = dctx->dispcnt;
    PaletteCache_Tick(*DAT_08005828);
    OamBuffer_Commit(*DAT_0800582c);
    PaletteCache_CommitDma(*puVar2);
    VramDmaQueue_Process();

    puVar2 = (u32 *)((u8 *)ctx + 800);
    cVar1 = (char)FlashStorage_CheckTimeout(*puVar2);
    if (cVar1 == '\0') {
        FlashStorage_DmaWriteChannel(*puVar2, (void *)0x05000000, 0x6000000, 0xf0);
        FlashStorage_StepStreamBuffer(*puVar2);
    }
    if (dctx->fadePending != 0) {
        dctx->fadePending = 0;
        BrightnessFade_IsActive(0x80, 1, 0);
    }
}
