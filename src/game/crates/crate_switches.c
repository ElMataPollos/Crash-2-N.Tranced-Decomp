#include "core.h"
#include "game/crates/crate.h"

/* Cajas Interruptor (!), Detonación Global de Nitros y Solidificación de Cajas Contorno
 * Implementa la activación de interruptores de hierro y de Nitro, el inicio de caída en cascada
 * para pilas de cajas y la destrucción de cajas dentro de un área AABB.
 */

extern void *gLevelState;
extern struct crate_list *gCrateList;

extern void *LevelState_GetEntityFlags(void *state);
extern void LevelEntityFlags_SetFlag0(void *flags, s32 index);
extern void LevelEntityFlags_SetFlag1(void *flags, s32 index);
extern void Crate_Break(struct crate *self);
extern void PlaySfx(u32 sfxId);

void Crate_UpdateAll(void)
{
    CrateList_Update(gCrateList);
}

void Crate_DetonateNitros(struct crate *self)
{
    s32 i;

    for (i = 0; i < gCrateList->count; i++) {
        struct crate *other = gCrateList->crates[i];
        if (other != self && other->kind == CRATE_KIND_NITRO) {
            if (other->state != CRATE_STATE_BREAKING && other->state != CRATE_STATE_BROKEN) {
                Crate_Break(other);
                if (other->entityIndex != 0xFFFF) {
                    LevelEntityFlags_SetFlag0(LevelState_GetEntityFlags(gLevelState), other->entityIndex);
                }
            }
        }
    }
}

void Crate_ActivateNitroSwitch(struct crate *self)
{
    PlaySfx(0x29);
    if (self->sprite.tag != 0x35) {
        self->sprite.tag = 0x35;
        self->sprite.stepTimer = 0;
        self->sprite.frame = 0;
        self->sprite.animDone = 0;
        self->sprite.base.f.b.bit3 = 0;
    }
    self->kind = CRATE_KIND_IRON;
    self->state = CRATE_STATE_BOUNCED;

    if (self->entityIndex != 0xFFFF) {
        void *flags = LevelState_GetEntityFlags(gLevelState);
        LevelEntityFlags_SetFlag1(flags, self->entityIndex);
        LevelEntityFlags_SetFlag0(flags, self->entityIndex);
    }

    Crate_DetonateNitros(self);
}

void Crate_ActivateIronSwitch(struct crate *self)
{
    PlaySfx(0x29);
    if (self->sprite.tag != 0x26) {
        self->sprite.tag = 0x26;
        self->sprite.stepTimer = 0;
        self->sprite.frame = 0;
        self->sprite.animDone = 0;
        self->sprite.base.f.b.bit3 = 0;
    }
    self->kind = CRATE_KIND_IRON;
    self->state = CRATE_STATE_BOUNCED;

    if (self->entityIndex != 0xFFFF) {
        LevelEntityFlags_SetFlag1(LevelState_GetEntityFlags(gLevelState), self->entityIndex);
    }

    Crate_SolidifyOutlines();
}

void Crate_SolidifyOutlines(void)
{
    s32 i;

    for (i = 0; i < gCrateList->count; i++) {
        struct crate *other = gCrateList->crates[i];
        if (other->kind == CRATE_KIND_OUTLINE) {
            Crate_SolidifyOutline(other);
        }
    }
}

void Crate_SolidifyOutline(struct crate *self)
{
    struct crate *above;

    self->kind = self->slotKind;
    self->state = CRATE_STATE_SOLIDIFIED;
    self->sprite.gfxMode = 0;

    if (self->entityIndex != 0xFFFF) {
        LevelEntityFlags_SetFlag1(LevelState_GetEntityFlags(gLevelState), self->entityIndex);
    }

    above = self->above;
    if (above != NULL && above->kind != CRATE_KIND_OUTLINE &&
        above->state != CRATE_STATE_BROKEN && above->state != CRATE_STATE_BREAKING) {
        struct crate *cur = above;
        do {
            CrateList_Unlink(gCrateList, cur, Q8_TO_INT(cur->sprite.base.x) >> 5);
            CrateList_Link(gCrateList, cur, 255);
            cur->isFalling = 1;
            cur->fallSpeed = 0;
            cur->fallAccel = 0x100;
            cur->fallTarget = 0x800;
            cur = cur->above;
        } while (cur != NULL);
    }
}

void Crate_BreakInArea(struct aabb box)
{
    s32 i;

    for (i = 0; i < gCrateList->count; i++) {
        struct crate *crate = gCrateList->crates[i];
        if (!Crate_IsKindBreakable(crate->kind))
            continue;

        if (((const struct crate_vtable *)crate->sprite.base.vtable)->OverlapsRect(crate, &box)) {
            ((const struct crate_vtable *)crate->sprite.base.vtable)->Hit(crate, 1);
        }
    }
}
