/*
 * src/game/ui/intro_logos.c
 *
 * Secuencia de presentación de logos (Universal Interactive, Vicarious Visions),
 * temporizadores de fade y control de saltos de secuencia.
 * Crash Bandicoot 2: N-Tranced (GBA).
 *
 * Rango ROM: 0x08018360 - 0x0801b808 (25 funciones).
 */

#include "game/ui/intro.h"
#include "gba/io_reg.h"

/* Punteros de datos globales y literales en ROM / EWRAM */
extern void *gFade;
extern void *gLevelState;
extern void *gSoundContext;
extern void *gSpritePackage;
extern void *gPlayerEntity;
extern void *gEntityContext;
extern void *gBlend;

/* Funciones externas del motor */
extern void BrightnessFade_IsActive(void *fade, u32 effect, u32 amount);
extern void Psg_SetVoicePitch(void *ctx, s32 v1, s32 v2);
extern void MagmaSphere_DecrementLives(void *ctx);
extern void *SpriteObj_GetFrame(void *pkg, s32 frameId);
extern void SpriteObj_SetVisible(void *obj);
extern void BgMatrix_Destroy(void *self, u32 param_2);
extern void BgMatrix_Init(void);
extern void SpriteEntity_Construct_80(void);
extern void *OperatorNew(u32 size);
extern void OperatorDelete(void *ptr);
extern void DirectSound_FastClear(void *dst, u32 val, u32 size);
extern void Sprite_GetFrameBox0(void *box, void *src);
extern bool8 AabbOverlaps(const void *a, const void *b);
extern void DynEntity_DispatchCallbacks(void *ctx, u32 p2, void *p3, s32 p4, s32 p5);
extern void MemCopy32(void *dst, const void *src, u32 size);
extern void Wakeboard_HandleInput(void *ctx, s32 val);
extern void MagmaSphere_GetLevelState(void *ctx);
extern void MagmaSphere_InitDisplay(void);
extern void Display_CommitBlendRegs(void);
extern void IntroLogos_ProcessInputAndSequence(void *param_1);

/* 0x08018360 */
s32 IntroLogos_TriggerUniversalFade(struct intro_logos_state *self)
{
    if (self->isFading == 0) {
        BrightnessFade_IsActive(gFade, 0x13, 0x100);
        self->timer = 0;
        self->fadeCounter = 0x18;
        {
            s16 delta = *(s16 *)((u8 *)self->vtable + 0x60);
            void (*fn)(void *, void *, u32) = *(void **)((u8 *)self->vtable + 0x64);
            fn((u8 *)self + delta, self->actor, 0x10);
        }
        {
            s16 delta = *(s16 *)((u8 *)self->vtable + 0x28);
            void (*fn)(void *, u32) = *(void **)((u8 *)self->vtable + 0x2c);
            fn((u8 *)self + delta, 0xd);
        }
        self->flag21 = 0;
        self->flag20 = 0;
        self->flag22 = 0;
        self->flag23 = 0;
        self->flag24 = 0;
    }
    return 0;
}

/* 0x08018428 */
s32 IntroLogos_StepSequence(struct intro_logos_state *self)
{
    if (self->skipPending == 0) {
        s16 delta = *(s16 *)((u8 *)self->vtable + 0x60);
        void (*fn)(void *, void *, u32) = *(void **)((u8 *)self->vtable + 0x64);
        fn((u8 *)self + delta, self->actor, 0xd);

        self->timer = 0;

        delta = *(s16 *)((u8 *)self->vtable + 0x28);
        void (*fn2)(void *, u32) = *(void **)((u8 *)self->vtable + 0x2c);
        fn2((u8 *)self + delta, 3);

        self->skipped = 0;
        self->active = 1;
        self->phase = 1;

        if (((u8 *)self->actor)[0xdc] != 0) {
            self->skipped = 1;
        }
    } else {
        s16 delta;
        void (*fn)(void *, void *, u32);
        void (*fn2)(void *, u32);

        self->timer = 0;

        delta = *(s16 *)((u8 *)self->vtable + 0x60);
        fn = *(void **)((u8 *)self->vtable + 0x64);
        fn((u8 *)self + delta, self->actor, 0x18);

        delta = *(s16 *)((u8 *)self->vtable + 0x28);
        fn2 = *(void **)((u8 *)self->vtable + 0x2c);
        fn2((u8 *)self + delta, 4);

        self->skipped = 0;
        self->active = 1;
        self->phase = 0x1c;

        if (((u8 *)self->actor)[0xdc] != 0) {
            self->skipped = 1;
        }
    }
    return 0;
}

/* 0x0801955c */
s32 IntroLogos_CheckSkipAndAdvance(struct intro_logos_state *self)
{
    if (self->skipPending == 0) {
        IntroLogos_StepSequence(self);
    }
    IntroLogos_ProcessInputAndSequence(self);
    return 0;
}

/* 0x0801958c */
s32 IntroLogos_SetPhaseState(struct intro_logos_state *self, u32 p2, u32 p3, s32 timer, s32 fadeCounter)
{
    s16 delta = *(s16 *)((u8 *)self->vtable + 0x28);
    void (*fn2)(void *, u32) = *(void **)((u8 *)self->vtable + 0x2c);
    fn2((u8 *)self + delta, p2);

    delta = *(s16 *)((u8 *)self->vtable + 0x60);
    void (*fn)(void *, void *, u32) = *(void **)((u8 *)self->vtable + 0x64);
    fn((u8 *)self + delta, self->actor, p3);

    if (timer != 0x7fffffff) {
        self->timer = timer;
    }
    if (fadeCounter != 0x7fffffff) {
        self->fadeCounter = fadeCounter;
    }
    return 0;
}

/* 0x080196f8 */
s32 IntroLogos_ResetFadeAndAudio(struct intro_logos_state *self, u32 param_2)
{
    u8 *actor;
    s16 delta;
    void (*fn2)(void *, u32);
    void (*fn)(void *, void *, u32);

    BrightnessFade_IsActive(gFade, 0x14, 0x100);

    delta = *(s16 *)((u8 *)self->vtable + 0x28);
    fn2 = *(void **)((u8 *)self->vtable + 0x2c);
    fn2((u8 *)self + delta, 2);

    actor = (u8 *)self->actor;
    if (actor[0xdc] == 0) {
        *(u32 *)(actor + 0x80) = 0;
    }
    *(u32 *)(actor + 0x68) = 0;
    *(u32 *)(actor + 0x6c) = 0;
    *(u32 *)(actor + 0x70) = 0;

    *(u32 *)(actor + 0x84) = 0xffffff00;
    *(u32 *)(actor + 0x74) = 0xffffff00;
    *(u32 *)(actor + 0x78) = 0;
    *(u32 *)(actor + 0x7c) = 0xffffff00;

    *(u32 *)((u8 *)gSoundContext + 0x14) = 3;
    Psg_SetVoicePitch(gSoundContext, 0, 0);

    delta = *(s16 *)((u8 *)self->vtable + 0x60);
    fn = *(void **)((u8 *)self->vtable + 0x64);
    fn((u8 *)self + delta, self->actor, param_2);

    actor[0x18] &= 0x7f;
    actor[0x18] &= 0xbf;
    actor[0xe0] = 1;

    MagmaSphere_DecrementLives(gLevelState);
    return 0;
}

/* 0x08019c78 */
s32 IntroLogos_SetSpriteFramePhase(struct intro_logos_state *self, u32 p2, s32 frameIndex)
{
    if (frameIndex > 0 && frameIndex < 5) {
        void *frame = SpriteObj_GetFrame(gSpritePackage, 0);
        *(void **)((u8 *)self->actor + 0x2c) = frame;
        IntroLogos_ResetFadeAndAudio(self, 0x1b);
    }
    return 0;
}

/* 0x08019ca8 */
s32 IntroLogos_DestroyBgMatrix(struct intro_logos_state *self, u32 param_2)
{
    self->vtable = (void *)0x087f8f9c;
    if (self->fadeCounter != 0) {
        SpriteObj_SetVisible(self->actor);
        self->fadeCounter = 0;
    }
    BgMatrix_Destroy(self, param_2);
    return 0;
}

/* 0x08019d44 */
s32 IntroLogos_DispatchAction(u32 p1, u32 p2, s32 actionId)
{
    struct intro_logos_state *self = (struct intro_logos_state *)p1;
    if ((u32)(actionId - 1) > 0x20) {
        return 0;
    }
    switch (actionId) {
    case 1:
    case 2:
    case 3:
    case 4: {
        void *frame = SpriteObj_GetFrame(gSpritePackage, 0);
        *(void **)((u8 *)self->actor + 0x2c) = frame;
        IntroLogos_ResetFadeAndAudio(self, 0x1b);
        break;
    }
    case 14: {
        u8 *actor = (u8 *)self->actor;
        if (p2 == 2) {
            if (*(s32 *)(actor + 0x80) < 0) {
                if (actor[0xdc] == 0) {
                    *(u32 *)(actor + 0x80) = 0;
                }
                *(u32 *)(actor + 0x68) = 0;
                *(u32 *)(actor + 0x6c) = 0;
                *(u32 *)(actor + 0x70) = 0;
            }
        }
        if (p2 == 1) {
            if (*(s32 *)(actor + 0x80) > 0) {
                if (actor[0xdc] == 0) {
                    *(u32 *)(actor + 0x80) = 0;
                }
                *(u32 *)(actor + 0x68) = 0;
                *(u32 *)(actor + 0x6c) = 0;
                *(u32 *)(actor + 0x70) = 0;
            }
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

/* 0x0801a828 */
void *IntroLogos_ConstructActor(void *self)
{
    u8 *p = (u8 *)self;
    u8 val;
    SpriteEntity_Construct_80();
    *(void **)(p + 0x24) = (void *)0x087f908c;
    p[0x18] = (p[0x18] & 0x79) | 0x10;
    val = *(u8 *)((u8 *)gPlayerEntity + 0xa8);
    p[0x99] = val;
    p[0x9a] = val;
    *(u32 *)(p + 0x9c) = 0;
    *(s32 *)(p + 0xa0) = -1;
    p[0x98] = 0;
    return self;
}

/* 0x0801ad20 */
void IntroLogos_SpawnActor(u16 param_1, u32 x, u32 y)
{
    s32 *pi = (s32 *)OperatorNew(0xa4);
    pi = (s32 *)IntroLogos_ConstructActor(pi);
    *(u16 *)((u8 *)pi + 2) = param_1;
    pi[0] = (x & 0xffff) << 8;
    pi[1] = (y & 0xffff) << 8;
}

/* 0x0801b018 */
void *IntroLogos_InitMatrixContext(struct intro_matrix_ctx *self)
{
    BgMatrix_Init();
    self->vtable = (void *)0x087f9124;
    self->unk14 = 0;
    self->unk10 = 0;
    DirectSound_FastClear(self->vectors, 0, 0x40);
    return self;
}

/* 0x0801b050 */
void IntroLogos_FillMatrixVectors(void *ctx, u32 vecA, u32 vecB)
{
    u8 *p = (u8 *)ctx + 0x38;
    do {
        *(u32 *)(p + 0x18) = vecA;
        *(u32 *)(p + 0x1c) = vecB;
        p -= 8;
    } while (p >= (u8 *)ctx);
}

/* 0x0801b328 */
void *IntroLogos_InitSlotContext(struct intro_slot_ctx *self)
{
    BgMatrix_Init();
    self->vtable = (void *)0x087f919c;
    self->unk18 = 0;
    self->unk1C = 0;
    self->flag20 = 0;
    return self;
}

/* 0x0801b354 */
bool8 IntroLogos_CheckPieceOverlap(s32 **param_1)
{
    struct aabb box;
    u8 frameBox[16];
    s32 *p = *param_1;
    box.x = (p[0] >> 8) - 0x10;
    box.y = (p[1] >> 8) - 0x10;
    box.w = 0x20;
    box.h = 0x20;
    Sprite_GetFrameBox0(frameBox, gPlayerEntity);
    if (AabbOverlaps(&box, frameBox)) {
        DynEntity_DispatchCallbacks(gEntityContext, *(u32 *)((u8 *)*param_1 + 0x10), *param_1, 4, 0);
        return TRUE;
    }
    return FALSE;
}

/* 0x0801b3b0 */
void *IntroLogos_InitSimpleMatrix(void *self)
{
    BgMatrix_Init();
    *(void **)((u8 *)self + 0xc) = (void *)0x087f9214;
    return self;
}

/* 0x0801b460 */
void *IntroLogos_InitAuxMatrix(void *self)
{
    BgMatrix_Init();
    *(void **)((u8 *)self + 0xc) = (void *)0x087f928c;
    return self;
}

/* 0x0801b478 */
void IntroLogos_SetContextData(void *self, void *data)
{
    *(void **)((u8 *)self + 0x10) = data;
}

/* 0x0801b498 */
void *IntroLogos_InitDirectContext(void *self)
{
    u8 *p = (u8 *)self;
    BgMatrix_Init();
    *(void **)(p + 0xc) = (void *)0x087f9304;
    *(u32 *)(p + 0x10) = 0;
    *(u32 *)(p + 0x14) = 0;
    *(u32 *)(p + 0x18) = 0;
    return self;
}

/* 0x0801b4bc */
void IntroLogos_CopyTransformState(void *base, u32 p2, u32 p3, u8 p4, s32 p5, s32 p6)
{
    u32 *dst = (u32 *)((u8 *)base + p5 * 0xc0 + p6 * 0xc);
    u32 temp[3];
    DirectSound_FastClear(temp, 0, 0xc);
    temp[0] = p2;
    temp[1] = p3;
    *(u8 *)&temp[2] = p4;
    dst[0] = temp[0];
    dst[1] = temp[1];
    dst[2] = temp[2];
    *((u8 *)base + 0x3c0 + p5) += 1;
}

/* 0x0801b528 */
s32 IntroLogos_GetTableOffset(s32 base, s32 row, s32 col)
{
    return base + row * 0xc0 + col * 0xc;
}

/* 0x0801b53c */
void IntroLogos_DeleteContext(void *self, u32 flags)
{
    if ((flags & 1) != 0) {
        OperatorDelete(self);
    }
}

/* 0x0801b554 */
void *IntroLogos_ClearBuffers(void *buffer)
{
    DirectSound_FastClear(buffer, 0, 0x3c0);
    DirectSound_FastClear((u8 *)buffer + 0x3c0, 0, 5);
    return buffer;
}

/* 0x0801b66c */
void *IntroLogos_InitVvContext(void *self)
{
    u8 *p = (u8 *)self;
    BgMatrix_Init();
    *(void **)(p + 0xc) = (void *)0x087f937c;
    *(u32 *)(p + 0x10) = 0;
    *(u32 *)(p + 0x14) = 0;
    return self;
}

/* 0x0801b690 */
bool8 IntroLogos_UpdateVvMotion(void **param_1)
{
    u8 *paramActor = (u8 *)*param_1;
    s32 *coords = (s32 *)paramActor;
    struct aabb box;
    u8 frameBox[16];
    bool8 hit;

    if (*(char *)((u8 *)gLevelState + 0x88) != '\0') {
        SpriteObj_SetVisible(*param_1);
        return FALSE;
    }

    box.x = (coords[0] >> 8) - 0x40;
    box.y = (coords[1] >> 8) - 100;
    box.w = 0x80;
    box.h = 200;

    Sprite_GetFrameBox0(frameBox, gPlayerEntity);
    hit = AabbOverlaps(&box, frameBox);

    if (!hit) {
        if (*((u8 *)param_1 + 6) == 0) {
            return FALSE;
        }
        if ((*(s32 *)gPlayerEntity >> 8) < (coords[0] >> 8)) {
            *(u32 *)((u8 *)gSoundContext + 0x14) = 1;
            Psg_SetVoicePitch(gSoundContext, 0, 0);
            *((u8 *)param_1 + 6) = 0;
        }
    } else if (*((u8 *)param_1 + 4) == 0) {
        u32 bldA = *(u32 *)gBlend;
        u32 bldB = *((u32 *)gBlend + 1);
        BrightnessFade_IsActive(0, 1, 0);
        Wakeboard_HandleInput(param_1[5], 0);
        MagmaSphere_GetLevelState(gLevelState);
        MagmaSphere_InitDisplay();
        BrightnessFade_IsActive(0x80, 4, 0);
        *(u32 *)gBlend = bldA;
        *((u32 *)gBlend + 1) = bldB;
        Display_CommitBlendRegs();
        SpriteObj_SetVisible(*param_1);
    } else {
        if (*((u8 *)param_1 + 6) == 0) {
            *(u32 *)((u8 *)gSoundContext + 0x14) = 3;
            Psg_SetVoicePitch(gSoundContext, 0, 0);
            *((u8 *)param_1 + 6) = 1;
        }
    }

    if (*((u8 *)param_1 + 6) != 0) {
        u8 *pe = (u8 *)gPlayerEntity;
        void *vtab = *(void **)(pe + 0x24);
        s16 delta = *(s16 *)((u8 *)vtab + 0x30);
        bool8 (*checkFn)(void *) = *(void **)((u8 *)vtab + 0x34);
        if (!checkFn(pe + delta)) {
            u32 bldA;
            u32 bldB;
            *(u32 *)((u8 *)gSoundContext + 0x14) = 1;
            Psg_SetVoicePitch(gSoundContext, 0, 0);
            bldA = *(u32 *)gBlend;
            bldB = *((u32 *)gBlend + 1);
            BrightnessFade_IsActive(0, 1, 0);
            Wakeboard_HandleInput(param_1[5], 0);
            MagmaSphere_GetLevelState(gLevelState);
            MagmaSphere_InitDisplay();
            BrightnessFade_IsActive(0x80, 1, 1);
            *(u32 *)gBlend = bldA;
            *((u32 *)gBlend + 1) = bldB;
            Display_CommitBlendRegs();
            SpriteObj_SetVisible(*param_1);
        }
    }

    return FALSE;
}

/* 0x0801b808 */
void *IntroLogos_InitFinalContext(void *self)
{
    u8 *p = (u8 *)self;
    BgMatrix_Init();
    *(void **)(p + 0xc) = (void *)0x087f93f4;
    p[0x10] = 0;
    *(u32 *)(p + 0x14) = 0;
    p[0x18] = 0;
    return self;
}
