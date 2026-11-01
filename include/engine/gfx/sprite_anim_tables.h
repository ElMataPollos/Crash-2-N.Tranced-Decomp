#ifndef GUARD_ENGINE_GFX_SPRITE_ANIM_TABLES_H
#define GUARD_ENGINE_GFX_SPRITE_ANIM_TABLES_H

#include "core.h"
#include "engine/gfx/hitbox_quad.h"
#include "engine/gfx/sprite_bank.h"

/* Tablas de Animación y Descriptores de Fotogramas (SpriteAnimTables)
 * Crash Bandicoot 2: N-Tranced (GBA)
 * Rango ROM: 0x084916fa - 0x08494000 (52 funciones/descriptores)
 *
 * Descriptores de fotogramas, secuencias de animación, flags de visualización
 * y punteros a bancos de OAM para entidades y sprites del motor gráfico.
 */

/* Descriptor de fotograma y coordenadas de visualización */
struct sprite_frame_desc {
    const s16 *coords;
    u16 count;
    u16 flags;
};

/* Secuencia de animación y temporización */
struct sprite_anim_sequence {
    const u16 *frameIndices;
    u8 frameCount;
    u8 duration;
    u8 flags;
    u8 paletteId;
};

/* Descriptor y puntero a banco de OAM */
struct sprite_oam_bank_descriptor {
    const void *oamData;
    u32 displayFlags;
    u16 baseTile;
    u16 pieceCount;
};

/* Total de funciones y descriptores en baserom.gba */
#define SPRITE_ANIM_DESC_COUNT 52

/* Prototipos formales de las 52 funciones (0x084916fa - 0x0849279a) */
const s16 *SpriteAnim_GetFrameDesc00(void); /* 0x084916fa */
const s16 *SpriteAnim_GetFrameDesc01(void); /* 0x08491864 */
const s16 *SpriteAnim_GetFrameDesc02(void); /* 0x08491878 */
const s16 *SpriteAnim_GetFrameDesc03(void); /* 0x0849189c */
const s16 *SpriteAnim_GetFrameDesc04(void); /* 0x084918a4 */
const s16 *SpriteAnim_GetFrameDesc05(void); /* 0x084918be */
const s16 *SpriteAnim_GetFrameDesc06(void); /* 0x084926b4 */
const s16 *SpriteAnim_GetFrameDesc07(void); /* 0x084926c0 */
const s16 *SpriteAnim_GetFrameDesc08(void); /* 0x084926d6 */
const s16 *SpriteAnim_GetFrameDesc09(void); /* 0x084926d8 */
const s16 *SpriteAnim_GetFrameDesc10(void); /* 0x084926da */
const s16 *SpriteAnim_GetFrameDesc11(void); /* 0x084926dc */
const s16 *SpriteAnim_GetFrameDesc12(void); /* 0x084926de */
const s16 *SpriteAnim_GetFrameDesc13(void); /* 0x084926e2 */
const s16 *SpriteAnim_GetFrameDesc14(void); /* 0x084926e4 */
const s16 *SpriteAnim_GetFrameDesc15(void); /* 0x084926ec */
const s16 *SpriteAnim_GetFrameDesc16(void); /* 0x084926f2 */
const s16 *SpriteAnim_GetFrameDesc17(void); /* 0x084926f4 */
const s16 *SpriteAnim_GetFrameDesc18(void); /* 0x084926fe */
const s16 *SpriteAnim_GetFrameDesc19(void); /* 0x08492702 */
const s16 *SpriteAnim_GetFrameDesc20(void); /* 0x08492706 */
const s16 *SpriteAnim_GetFrameDesc21(void); /* 0x08492708 */
const s16 *SpriteAnim_GetFrameDesc22(void); /* 0x0849270c */
const s16 *SpriteAnim_GetFrameDesc23(void); /* 0x0849270e */
const s16 *SpriteAnim_GetFrameDesc24(void); /* 0x08492710 */
const s16 *SpriteAnim_GetFrameDesc25(void); /* 0x08492716 */
const s16 *SpriteAnim_GetFrameDesc26(void); /* 0x0849271e */
const s16 *SpriteAnim_GetFrameDesc27(void); /* 0x08492720 */
const s16 *SpriteAnim_GetFrameDesc28(void); /* 0x08492724 */
const s16 *SpriteAnim_GetFrameDesc29(void); /* 0x08492730 */
const s16 *SpriteAnim_GetFrameDesc30(void); /* 0x08492732 */
const s16 *SpriteAnim_GetFrameDesc31(void); /* 0x08492736 */
const s16 *SpriteAnim_GetFrameDesc32(void); /* 0x0849273a */
const s16 *SpriteAnim_GetFrameDesc33(void); /* 0x08492740 */
const s16 *SpriteAnim_GetFrameDesc34(void); /* 0x08492744 */
const s16 *SpriteAnim_GetFrameDesc35(void); /* 0x08492748 */
const s16 *SpriteAnim_GetFrameDesc36(void); /* 0x08492758 */
const s16 *SpriteAnim_GetFrameDesc37(void); /* 0x0849275a */
const s16 *SpriteAnim_GetFrameDesc38(void); /* 0x0849275c */
const s16 *SpriteAnim_GetFrameDesc39(void); /* 0x08492760 */
const s16 *SpriteAnim_GetFrameDesc40(void); /* 0x08492766 */
const s16 *SpriteAnim_GetFrameDesc41(void); /* 0x0849276c */
const s16 *SpriteAnim_GetFrameDesc42(void); /* 0x0849276e */
const s16 *SpriteAnim_GetFrameDesc43(void); /* 0x08492770 */
const s16 *SpriteAnim_GetFrameDesc44(void); /* 0x08492778 */
const s16 *SpriteAnim_GetFrameDesc45(void); /* 0x08492782 */
const s16 *SpriteAnim_GetFrameDesc46(void); /* 0x08492784 */
const s16 *SpriteAnim_GetFrameDesc47(void); /* 0x08492786 */
const s16 *SpriteAnim_GetFrameDesc48(void); /* 0x08492788 */
const s16 *SpriteAnim_GetFrameDesc49(void); /* 0x0849278a */
const s16 *SpriteAnim_GetFrameDesc50(void); /* 0x08492794 */
const s16 *SpriteAnim_GetFrameDesc51(void); /* 0x0849279a */

/* Función de acceso indexado a los 52 descriptores de animación */
const s16 *SpriteAnim_GetFrameDesc(u32 index);
const struct sprite_frame_desc *SpriteAnim_GetDescriptorTable(u32 index);

#endif /* GUARD_ENGINE_GFX_SPRITE_ANIM_TABLES_H */
