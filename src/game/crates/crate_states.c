#include "core.h"
#include "game/crates/crate.h"

/* Sub-Máquinas de Estado de Cajas: Rotura Final, Cuenta Regresiva TNT, Slot y Caída por Gravedad
 * Controla el desacoplamiento de pilas de cajas al romperse, el temporizador de 3 segundos del TNT,
 * la ruleta de opciones de las cajas Slot y la caída física hasta el suelo o caja inferior.
 */

extern void *gLevelLayers;
extern void *gLevelState;
extern struct crate_list *gCrateList;
extern const u8 gCrateSlotChoices[][3];
extern const u8 gCrateSlotMorphAnims[];

extern void *LevelState_GetEntityFlags(void *state);
extern void LevelEntityFlags_SetFlag0(void *flags, s32 index);
extern void Crate_Break(struct crate *self);
extern void Crate_ResetByKind(struct crate *self);
extern s32 LevelLayers_Probe(void *layers, s32 mode, struct vec2 *pos, s32 span, s32 *outValue);
extern void PlaySfx(u32 sfxId);

void Crate_FinishBroken(struct crate *self)
{
    if (!self->sprite.animDone)
        return;

    if ((self->kind != CRATE_KIND_CHECKPOINT && self->kind != CRATE_KIND_IRON_CHECKPOINT) ||
        self->sprite.tag != 0x0E) {
        self->sprite.base.f.b.gone = 1;
        self->sprite.base.f.b.collides = 0;
    }

    if (self->entityIndex != 0xFFFF) {
        LevelEntityFlags_SetFlag0(LevelState_GetEntityFlags(gLevelState), self->entityIndex);
    }

    if (self->below != NULL) {
        self->below->above = self->above;
    }
    if (self->above != NULL) {
        self->above->below = self->below;
    }
}

void Crate_UpdateTntCountdown(struct crate *self)
{
    u8 newAnim;

    self->tntTimer++;
    if (self->tntTimer > 180) {
        Crate_Break(self);
        return;
    }

    if (self->tntTimer > 120) {
        newAnim = 0x15;
    } else if (self->tntTimer > 60) {
        newAnim = 0x14;
    } else {
        return;
    }

    if (self->sprite.tag != newAnim) {
        self->sprite.tag = newAnim;
        self->sprite.stepTimer = 0;
        self->sprite.frame = 0;
        self->sprite.animDone = 0;
        self->sprite.base.f.b.bit3 = 0;
    }
}

void Crate_UpdateSlot(struct crate *self)
{
    u8 anim;

    switch (self->slotSubState) {
    case SLOT_CRATE_CYCLE_1:
    case SLOT_CRATE_CYCLE_2:
    case SLOT_CRATE_CYCLE_3:
        self->slotTimer--;
        if (self->slotTimer != 0)
            break;

        PlaySfx(0x30);
        self->slotChoiceIdx++;
        if (self->slotChoiceIdx > 2)
            self->slotChoiceIdx = 0;

        self->kind = gCrateSlotChoices[self->slotKind][self->slotChoiceIdx];
        if (self->kind == CRATE_KIND_PROXIMITY)
            self->kind = CRATE_KIND_IRON;

        Crate_ResetByKind(self);
        anim = gCrateSlotMorphAnims[self->kind];
        if (self->sprite.tag != anim) {
            self->sprite.tag = anim;
            self->sprite.stepTimer = 0;
            self->sprite.frame = 0;
            self->sprite.animDone = 0;
            self->sprite.base.f.b.bit3 = 0;
        }

        if (self->slotSubState == SLOT_CRATE_CYCLE_1) {
            self->slotTimer = 30;
        } else if (self->slotSubState == SLOT_CRATE_CYCLE_2) {
            self->slotTimer = 15;
        } else if (self->slotSubState == SLOT_CRATE_CYCLE_3) {
            self->slotTimer = 5;
        } else {
            break;
        }

        self->slotCycleCount++;
        if (self->slotCycleCount > 5) {
            self->slotCycleCount = 0;
            self->slotSubState++;
            if (self->slotSubState == SLOT_CRATE_LOCKED) {
                self->kind = CRATE_KIND_IRON;
                Crate_ResetByKind(self);
            }
        }
        break;
    }
}

void Crate_UpdateFall(struct crate *self)
{
    struct crate *below = self->below;
    s32 prevY = self->sprite.base.y;

    if (below != NULL && below->state != CRATE_STATE_BROKEN &&
        self->sprite.base.y >= below->sprite.base.y - INT_TO_Q8(CRATE_HEIGHT_PX)) {
        self->isFalling = 0;
        self->fallOffset = 0;
        self->fallSpeed = 0;
        self->fallAccel = 0;
        self->fallTarget = 0;
        return;
    }

    if (self->fallSpeed < self->fallTarget) {
        self->fallSpeed += self->fallAccel;
        if (self->fallSpeed > self->fallTarget)
            self->fallSpeed = self->fallTarget;
    } else if (self->fallSpeed > self->fallTarget) {
        self->fallSpeed -= self->fallAccel;
        if (self->fallSpeed < self->fallTarget)
            self->fallSpeed = self->fallTarget;
    }

    self->sprite.base.y += self->fallSpeed;
    self->fallOffset += self->sprite.base.y - prevY;

    if (below != NULL && below->state != CRATE_STATE_BROKEN) {
        if (self->sprite.base.y >= below->sprite.base.y - INT_TO_Q8(CRATE_HEIGHT_PX)) {
            self->isFalling = 0;
            self->fallOffset = 0;
            self->fallSpeed = 0;
            self->fallAccel = 0;
            self->fallTarget = 0;
            self->sprite.base.y = below->sprite.base.y - INT_TO_Q8(CRATE_HEIGHT_PX);
            PlaySfx(0x27);
            if (below->kind == CRATE_KIND_TNT || below->kind == CRATE_KIND_NITRO)
                ((const struct crate_vtable *)below->sprite.base.vtable)->Hit(below, 1);
        }
    } else {
        struct vec2 probePos;
        s32 hitY = self->sprite.base.y;
        const struct hitbox_quad *bounds = self->sprite.base.vtable->GetBounds(self);

        probePos.x = Q8_TO_INT(self->sprite.base.x) + bounds->x1;
        probePos.y = Q8_TO_INT(self->sprite.base.y) + bounds->y2;
        if (LevelLayers_Probe(gLevelLayers, PART_DIR_DOWN, &probePos, bounds->w, &hitY)) {
            self->sprite.base.y = hitY;
            self->isFalling = 0;
            self->fallOffset = 0;
            self->fallSpeed = 0;
            self->fallAccel = 0;
            self->fallTarget = 0;
            PlaySfx(0x27);
        }
    }

    if (!self->isFalling) {
        CrateList_Unlink(gCrateList, self, 255);
        CrateList_Link(gCrateList, self, Q8_TO_INT(self->sprite.base.x) >> 5);
    }
}
