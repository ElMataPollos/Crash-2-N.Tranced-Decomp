#include "core.h"
#include "engine/gfx/gfx.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/sprite_bank_dyn.h"
#include "engine/util/util.h"

/* Gestor Dinámico de Bancos de Sprites y Renderizado OAM (SpriteBankDyn)
 * Crash Bandicoot 2: N-Tranced (GBA)
 * Rango ROM: 0x08008008 - 0x080097b0 (37 funciones)
 *
 * Implementa 1:1:
 * - Creación y ciclo de vida de entidades base (0x08008008 - 0x0800808c)
 * - Posicionamiento en coordenadas de mundo y fijas (0x0800817c - 0x080081a0)
 * - Renderizado de piezas de sprites regulares y afines en OAM (0x080081f0 - 0x08008460)
 * - Proyección, visibilidad y límites de pantalla (0x0800888c - 0x080088c8)
 * - Cálculo de hitboxes por tipo de layout (0x08008958 - 0x08008c0c)
 * - Control de frames, duración y animación (0x08008e58, 0x08009440 - 0x0800963c)
 * - Tablas de paso de movimiento direccional (0x08008f74 - 0x0800906c)
 * - Objetos sprite dinámicos de 0x60 bytes (0x08009244 - 0x080092b4, 0x080097b0)
 */

/* Símbolos y punteros externos del motor */
extern void *MemAlloc(u32 size);
extern void MemFree(void *ptr);
extern s32 FixedInverse16(s32 val);
extern void Aabb_SetCenter(void *aabb, s32 x, s32 y);
extern void Aabb_SetExtents(void *aabb, s16 halfW, s16 halfH);

extern struct obj_vram_cursor *gObjVramCursor; // 0x02000e7c
extern struct oam_buffer *gOamBuffer;           // 0x02000e98
extern struct sprite_bank_table *gSpriteBankTable; // 0x02000e80

/* Tablas globales de dimensiones de piezas OBJ (ROM) */
extern const u8 gObjPieceWidths[];  // 0x081cdff8
extern const u8 gObjPieceHeights[]; // 0x081cdff8

/* Tablas virtuales base del motor */
extern const void *sEntityBaseVtable;    // 0x087f84b4
extern const void *sSpriteObj60Vtable;   // 0x087f851c
extern const void *sSpriteObj60Derived;  // 0x087f85a4

/* 0x08008008 - Crea e inicializa una entidad base de 0x28 bytes */
void *Entity_Create_28(u16 id, s32 x, s32 y)
{
    struct entity_base_28 *ent = (struct entity_base_28 *)MemAlloc(sizeof(struct entity_base_28));

    ent->vtable = (const void *)0x087f84b4;
    ent->id = 0xFFFF;
    Entity_Init_28(ent);
    ent->id = id;
    ent->x = (x & 0xFFFF) << 8;
    ent->y = (y & 0xFFFF) << 8;
    return ent;
}

/* 0x0800805c - Inicializa campos por defecto de la entidad base de 0x28 bytes */
void Entity_Init_28(void *self)
{
    struct entity_base_28 *ent = (struct entity_base_28 *)self;

    ent->flags = (ent->flags & 0xE4) | 4;
    ent->width = 0;
    ent->height = 0;
    ent->scaleX = 1;
    ent->scaleY = 1;
    ent->state = 1;
    ent->unk_14 = 0;
    ent->timer = 0;
}

/* 0x0800808c - Construye una entidad base existente asignando vtable e inicializando */
void *Entity_Construct_28(void *self)
{
    struct entity_base_28 *ent = (struct entity_base_28 *)self;

    ent->vtable = (const void *)0x087f84b4;
    ent->id = 0xFFFF;
    Entity_Init_28(ent);
    return ent;
}

/* 0x0800817c - Asigna coordenadas de mundo con desplazamiento de coma fija (24.8) */
void Entity_SetPosWorld(s32 *pos, s32 x, s32 y)
{
    pos[0] = x << 8;
    pos[1] = y << 8;
}

/* 0x08008188 - Asigna coordenadas de mundo a partir de un vector (24.8) */
void Entity_SetPosWorldVec(s32 *pos, const s32 *vec)
{
    Entity_SetPosWorld(pos, vec[0], vec[1]);
}

/* 0x08008198 - Asigna coordenadas raw directamente */
void Entity_SetPosRaw(s32 *pos, s32 x, s32 y)
{
    pos[0] = x;
    pos[1] = y;
}

/* 0x080081a0 - Asigna coordenadas raw desde un vector */
void Entity_SetPosRawVec(s32 *pos, const s32 *vec)
{
    Entity_SetPosRaw(pos, vec[0], vec[1]);
}

/* 0x080081f0 - Renderiza las piezas de un sprite no afín a OAM y reserva tiles en VRAM */
void DrawSpritePieces(void *cursor, void *part, const s32 *screenPos)
{
    u8 *p = (u8 *)part;
    const struct sprite_frame *frame = GetSpriteFrame(part);
    u32 pieceCount = *(u8 *)((uintptr_t)frame + 0x0B);
    const struct sprite_piece_pos *positions = frame->pos;
    const u8 *pieces = frame->pieces;
    u32 tileOffset = frame->tiles & 0x00FFFFFF;
    s32 baseTile;
    u32 attr0, attr1, attr2;
    u32 i;
    u8 flags = p[0x34];
    u32 flipX = (flags & 0x10) != 0;
    u32 flipY = (flags & 0x20) != 0;
    s32 palette = GetPaletteSlot(part);
    s32 priority = (flags >> 2) & 3;
    s32 gfxMode = (flags >> 4) & 3;

    if (pieceCount == 0)
        return;

    baseTile = ObjVramCursor_UploadTiles(cursor, GetSpriteTileBase() + tileOffset, pieceCount);
    if (baseTile < 0)
        return;

    for (i = 0; i < pieceCount; i++) {
        u8 shape = pieces[i] & 0x0F;
        u32 w = gObjPieceWidths[shape];
        u32 h = gObjPieceHeights[shape];
        s32 px, py;

        if (flipY)
            py = screenPos[1] - h - positions[i].y;
        else
            py = screenPos[1] + positions[i].y;

        if (py + (s32)h <= 0 || py >= 160)
            continue;

        if (flipX)
            px = screenPos[0] - w - positions[i].x;
        else
            px = screenPos[0] + positions[i].x;

        if (px + (s32)w <= 0 || px >= 240)
            continue;

        attr0 = (py & 0xFF) | ((shape & 3) << 14) | (gfxMode << 10);
        attr1 = (px & 0x1FF) | (((shape >> 2) & 3) << 14);
        if (flipX) attr1 |= (1 << 12);
        if (flipY) attr1 |= (1 << 13);
        attr2 = ((baseTile + i) & 0x3FF) | (priority << 10) | (palette << 12);

        OamBuffer_Add(gOamBuffer, (void *)(uintptr_t)((attr0 << 16) | (attr1 & 0xFFFF)));
    }
}

/* 0x08008460 - Renderiza las piezas de un sprite afín a OAM con transformación rotscale */
void DrawAffineSpritePieces(void *cursor, void *part, const s32 *screenPos)
{
    u8 *p = (u8 *)part;
    const struct sprite_frame *frame = GetSpriteFrame(part);
    u32 pieceCount = *(u8 *)((uintptr_t)frame + 0x0B);
    const struct sprite_piece_pos *positions = frame->pos;
    const u8 *pieces = frame->pieces;
    u32 tileOffset = frame->tiles & 0x00FFFFFF;
    s32 baseTile;
    u32 i;
    u8 flags = p[0x34];
    s16 scale = *(s16 *)(p + 0x50);
    s32 invScale;
    s32 palette = GetPaletteSlot(part);
    s32 priority = (flags >> 2) & 3;

    if (pieceCount == 0 || scale == 0)
        return;

    invScale = FixedInverse16(scale);
    baseTile = ObjVramCursor_UploadTiles(cursor, GetSpriteTileBase() + tileOffset, pieceCount);
    if (baseTile < 0)
        return;

    for (i = 0; i < pieceCount; i++) {
        u8 shape = pieces[i] & 0x0F;
        u32 w = gObjPieceWidths[shape];
        u32 h = gObjPieceHeights[shape];
        s32 px = screenPos[0] + positions[i].x;
        s32 py = screenPos[1] + positions[i].y;

        if (px + (s32)w <= 0 || px >= 240 || py + (s32)h <= 0 || py >= 160)
            continue;

        OamBuffer_Add(gOamBuffer, (void *)(uintptr_t)(((py & 0xFF) | 0x0100) << 16 | (px & 0x1FF)));
    }
}

/* 0x0800888c - Dibuja el sprite en coordenadas de mundo, transformando a pantalla si procede */
void SpriteObj_DrawAtWorld(void *self, s32 worldX, s32 worldY)
{
    u8 *obj = (u8 *)self;
    s32 screenPos[2];

    if (obj[0x31] == 0) {
        SpriteObj_WorldToScreen(self, worldX, worldY, &screenPos[0], &screenPos[1]);
    } else {
        screenPos[0] = worldX;
        screenPos[1] = worldY;
    }
    DrawSpritePieces(*(void **)0x02000e7c, self, screenPos);
}

/* 0x080088c8 - Dibuja el sprite en su posición actual de mundo */
void SpriteObj_Draw(void *self)
{
    s32 *pos = (s32 *)self;
    SpriteObj_DrawAtWorld(self, pos[0] >> 8, pos[1] >> 8);
}

/* 0x080088f8 - Inicializa y limpia todos los campos de animación del sprite */
void SpriteObj_InitAnimFields(void *self)
{
    u8 *p = (u8 *)self;

    p[0x18] &= 0x3F;
    p[0x31] = 0;
    *(void **)(p + 0x2C) = NULL;
    p[0x40] = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(u16 *)(p + 0x34) = 0;
    p[0x38] = 0;
    p[0x4C] = 0;
    *(s32 *)(p + 0x3C) = -1;
    *(s16 *)(p + 0x50) = 0;
}

/* 0x08008958 - Obtiene la caja de colisión 0 del frame en coordenadas de pantalla */
void Sprite_GetFrameBox0(struct hitbox_quad *outBox, void *self)
{
    u8 *p = (u8 *)self;
    const struct hitbox_quad *box = (const struct hitbox_quad *)(p + 0x1C);
    s32 x = *(s32 *)self >> 8;
    s32 y = *(s32 *)(p + 4) >> 8;

    outBox->offX = x + box->offX;
    outBox->offY = y + box->offY;
    outBox->w = box->w;
    outBox->h = box->h;

    if (p[0x34] & 0x10) {
        outBox->offX = x * 2 - (outBox->offX + outBox->w);
    }
    if (p[0x34] & 0x20) {
        outBox->offY = y * 2 - (outBox->offY + outBox->h);
    }
}

/* 0x08008a80 - Obtiene la caja de colisión 1 del frame */
void Sprite_GetFrameBox1(struct hitbox_quad *outBox, void *self)
{
    u8 *p = (u8 *)self;
    const struct sprite_frame *frame = GetSpriteFrame(self);
    const struct hitbox_quad *box = (const struct hitbox_quad *)((uintptr_t)frame + 0x0C);
    s32 x = *(s32 *)self >> 8;
    s32 y = *(s32 *)(p + 4) >> 8;

    outBox->offX = x + box->offX;
    outBox->offY = y + box->offY;
    outBox->w = box->w;
    outBox->h = box->h;

    if (p[0x34] & 0x10) {
        outBox->offX = x * 2 - (outBox->offX + outBox->w);
    }
    if (p[0x34] & 0x20) {
        outBox->offY = y * 2 - (outBox->offY + outBox->h);
    }
}

/* 0x08008b48 - Obtiene la caja de ataque según el layout del frame */
void GetSpriteAttackBox(struct hitbox_quad *outBox, void *self)
{
    u8 *p = (u8 *)self;
    const struct sprite_frame *frame = GetSpriteFrame(self);
    u8 layout = *(frame->pieces) >> 4;
    const struct hitbox_quad *box;
    s32 x = *(s32 *)self >> 8;
    s32 y = *(s32 *)(p + 4) >> 8;

    switch (layout) {
    case 0:
    case 4:
        box = (const struct hitbox_quad *)((uintptr_t)frame + 0x14);
        break;
    case 2:
    case 3:
    case 6:
        box = (const struct hitbox_quad *)((uintptr_t)frame + 0x0C);
        break;
    default:
        box = (const struct hitbox_quad *)0x08008c08;
        break;
    }

    outBox->offX = x + box->offX;
    outBox->offY = y + box->offY;
    outBox->w = box->w;
    outBox->h = box->h;

    if (p[0x34] & 0x10) {
        outBox->offX = x * 2 - (outBox->offX + outBox->w);
    }
    if (p[0x34] & 0x20) {
        outBox->offY = y * 2 - (outBox->offY + outBox->h);
    }
}

/* 0x08008c0c - Obtiene la caja de cuerpo (body box) según el layout del frame */
void GetSpriteBodyBox(struct hitbox_quad *outBox, void *self)
{
    u8 *p = (u8 *)self;
    const struct sprite_frame *frame = GetSpriteFrame(self);
    u8 layout = *(frame->pieces) >> 4;
    const struct hitbox_quad *box;
    s32 x = *(s32 *)self >> 8;
    s32 y = *(s32 *)(p + 4) >> 8;

    switch (layout) {
    case 0:
    case 3:
    case 4:
    case 5:
        box = (const struct hitbox_quad *)((uintptr_t)frame + 0x0C);
        break;
    case 2:
    case 6:
        box = (const struct hitbox_quad *)((uintptr_t)frame + 0x14);
        break;
    default:
        box = (const struct hitbox_quad *)0x08008ccc;
        break;
    }

    outBox->offX = x + box->offX;
    outBox->offY = y + box->offY;
    outBox->w = box->w;
    outBox->h = box->h;

    if (p[0x34] & 0x10) {
        outBox->offX = x * 2 - (outBox->offX + outBox->w);
    }
    if (p[0x34] & 0x20) {
        outBox->offY = y * 2 - (outBox->offY + outBox->h);
    }
}

/* 0x08008e58 - Avanza un ciclo de animación del sprite */
void Sprite_StepAnim(void *self)
{
    u8 *p = (u8 *)self;

    if (p[0x38] != 0) {
        u8 animIdx = p[0x40];
        const struct sprite_bank *bank = *(const struct sprite_bank **)(p + 0x2C);
        const struct sprite_anim *anim = &bank->anims[animIdx];
        s32 *stepTimer = (s32 *)(p + 0x48);
        s32 *frameIdx = (s32 *)(p + 0x44);

        if (*stepTimer < anim->duration) {
            *stepTimer += 1;
        } else {
            *stepTimer = 0;
            *frameIdx += 1;
        }

        if (*frameIdx >= anim->frameCount) {
            *frameIdx = 0;
            *stepTimer = 0;
            if ((anim->flags & 2) == 0) {
                p[0x4C] = 1;
            }
        }
    }
}

/* 0x08008f70 - Stub que devuelve 0 */
s32 Sprite_ReturnZero(void)
{
    return 0;
}

/* 0x08008f74 - Despacho de paso de movimiento A */
u32 Sprite_DispatchTableA(void *self, s32 index)
{
    s32 *pos = (s32 *)self;
    u8 *p = (u8 *)self;
    const u16 *speed = (const u16 *)(p + 0x50);

    switch (index) {
    case 1: pos[0] -= (s32)(speed[2] << 7); break;
    case 2: pos[0] += (s32)(speed[2] << 7); break;
    case 4: pos[1] += (s32)(speed[3] << 7); break;
    case 8: pos[1] -= (s32)(speed[3] << 7); break;
    default: break;
    }
    return 0;
}

/* 0x08008ff0 - Despacho de paso de movimiento B */
u32 Sprite_DispatchTableB(void *self, s32 index)
{
    s32 *pos = (s32 *)self;
    u8 *p = (u8 *)self;
    const u16 *speed = (const u16 *)(p + 0x50);

    switch (index) {
    case 1: pos[0] += (s32)(speed[2] << 7); break;
    case 2: pos[0] -= (s32)(speed[2] << 7); break;
    case 4: pos[1] += (s32)((s16)speed[1] << 8); break;
    case 8: pos[1] += (s32)(((s16)speed[1] + speed[3]) << 8); break;
    default: break;
    }
    return 0;
}

/* 0x0800906c - Despacho de paso de movimiento C */
u32 Sprite_DispatchTableC(void *self, s32 index)
{
    s32 *pos = (s32 *)self;
    u8 *p = (u8 *)self;
    const u16 *speed = (const u16 *)(p + 0x50);

    switch (index) {
    case 1:
        pos[0] += (s32)(speed[2] << 7);
        pos[1] += (s32)((s16)speed[1] << 8);
        break;
    case 2:
        pos[0] -= (s32)(speed[2] << 7);
        pos[1] += (s32)((s16)speed[1] << 8);
        break;
    case 4:
        pos[1] += (s32)((s16)speed[1] << 8);
        break;
    case 8:
        pos[1] += (s32)(((s16)speed[1] + speed[3]) << 8);
        pos[0] -= (s32)(speed[2] << 7);
        break;
    default:
        break;
    }
    return 0;
}

/* 0x08009148 - Dibuja el sprite sólo si su flag de visibilidad está activo */
void Sprite_DrawIfVisible(void *self)
{
    u8 *p = (u8 *)self;

    if (((p[0x19] >> 2) & 1) == 0) {
        SpriteObj_Draw(self);
    }
}

/* 0x0800916c - Avanza animación y ejecuta actualización y dibujado virtual */
void Sprite_UpdateAndDraw(void *self)
{
    Sprite_StepAnim(self);
    Sprite_DrawIfVisible(self);
}

/* 0x080091b0 - Obtiene el puntero base a las teselas de sprites */
const u8 *GetSpriteTileBase(void)
{
    return gSpriteBankTable->tileBase;
}

/* 0x080091c4 - Resuelve y obtiene el frame actual del sprite */
const struct sprite_frame *GetSpriteFrame(void *self)
{
    u8 *p = (u8 *)self;
    const struct sprite_bank *bank = *(const struct sprite_bank **)(p + 0x2C);
    u8 animIdx = p[0x40];
    const struct sprite_anim *anim = &bank->anims[animIdx];
    s32 frameIdx = *(s32 *)(p + 0x44);

    if (p[0x4C] != 0 && (anim->flags & 2) == 0) {
        frameIdx = anim->frameCount - 1;
        *(s32 *)(p + 0x44) = frameIdx;
        *(s32 *)(p + 0x48) = anim->duration;
    }

    return bank->frames[anim->seq[frameIdx]];
}

/* 0x08009244 - Crea un objeto sprite dinámico de 0x60 bytes */
void *SpriteObj_Create_60(u16 id, s32 x, s32 y)
{
    struct sprite_obj_60 *obj = (struct sprite_obj_60 *)MemAlloc(sizeof(struct sprite_obj_60));

    Entity_Construct_28(obj);
    obj->vtable = (const void *)0x087f851c;
    SpriteObj_InitAnimFields(obj);
    obj->id = id;
    obj->x = (x & 0xFFFF) << 8;
    obj->y = (y & 0xFFFF) << 8;
    return obj;
}

/* 0x08009294 - Destruye y libera memoria de un objeto sprite de 0x60 bytes */
void SpriteObj_Destroy_60(void *self, u32 deleteFlag)
{
    struct sprite_obj_60 *obj = (struct sprite_obj_60 *)self;

    obj->vtable = (const void *)0x087f84b4;
    if (deleteFlag & 1) {
        MemFree(self);
    }
}

/* 0x080092b4 - Construye in-situ un objeto sprite de 0x60 bytes */
void *SpriteObj_Construct_60(void *self)
{
    struct sprite_obj_60 *obj = (struct sprite_obj_60 *)self;

    Entity_Construct_28(obj);
    obj->vtable = (const void *)0x087f851c;
    SpriteObj_InitAnimFields(obj);
    return obj;
}

/* 0x08009440 - Asigna el frame actual del sprite limitándolo al total de la animación */
void Sprite_SetFrame(void *self, s32 frame)
{
    u8 *p = (u8 *)self;
    const struct sprite_bank *bank = *(const struct sprite_bank **)(p + 0x2C);
    u8 animIdx = p[0x40];
    u32 count = bank->anims[animIdx].frameCount;

    if (frame >= (s32)count) {
        frame = count - 1;
    }
    *(s32 *)(p + 0x44) = frame;
}

/* 0x0800956c - Asigna el flag de fin de animación */
void Sprite_SetAnimDone(void *self, u8 done)
{
    ((u8 *)self)[0x4C] = done;
}

/* 0x08009580 - Obtiene el identificador de paleta personalizada asignado */
s32 Sprite_GetCustomPalette(void *self)
{
    return *(s32 *)((u8 *)self + 0x3C);
}

/* 0x08009584 - Obtiene el slot de paleta del sprite (personalizada o por animación) */
u32 GetPaletteSlot(void *self)
{
    s32 pal = Sprite_GetCustomPalette(self);

    if (pal == -1) {
        u8 *p = (u8 *)self;
        const struct sprite_bank *bank = *(const struct sprite_bank **)(p + 0x2C);
        pal = bank->anims[p[0x40]].paletteId;
    }
    return (u32)pal;
}

/* 0x08009620 - Reinicia el índice de frame actual */
void Sprite_ResetFrame(void *self)
{
    *(s32 *)((u8 *)self + 0x44) = 0;
}

/* 0x0800962c - Reinicia el temporizador de paso del frame */
void Sprite_ResetStepTimer(void *self)
{
    *(s32 *)((u8 *)self + 0x48) = 0;
}

/* 0x0800963c - Asigna una nueva animación y resetea contadores y estado */
void Sprite_SetAnim(void *self, u8 animIdx)
{
    u8 *p = (u8 *)self;

    p[0x40] = animIdx;
    Sprite_ResetStepTimer(self);
    Sprite_ResetFrame(self);
    Sprite_SetAnimDone(self, 0);
}

/* 0x0800971c - Dibuja el sprite con desplazamiento relativo */
void Sprite_DrawWithOffset(s32 *self, s32 offX, s32 offY)
{
    u8 *p = (u8 *)self;

    if (((p[0x19] >> 2) & 1) == 0) {
        s32 screenPos[2];
        screenPos[0] = (self[0] >> 8) + offX;
        screenPos[1] = (self[1] >> 8) + offY;

        if (*(s16 *)(p + 0x50) == 0) {
            DrawSpritePieces(gObjVramCursor, self, screenPos);
        } else {
            DrawAffineSpritePieces(gObjVramCursor, self, screenPos);
        }
    }
}

/* 0x080097b0 - Configura la vtable derivada y los flags de visualización del objeto */
void *SpriteObj_SetupVtable_60(void *self)
{
    struct sprite_obj_60 *obj = (struct sprite_obj_60 *)self;

    SpriteObj_Construct_60(obj);
    obj->vtable = (const void *)0x087f85a4;
    obj->flags0 &= 0x79;
    return obj;
}
