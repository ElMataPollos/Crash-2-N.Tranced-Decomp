#include "core.h"
#include "game/crates/crate.h"

/* Máquina de Estados por Fotograma de Crate (`Crate_Update`)
 * Gestiona aparición, rebote de Nitro, proximidad, cuenta regresiva TNT, caja tragamonedas (Slot),
 * retardo de rotura en cadena y transición a estado roto o solidificado.
 */

extern void *gPlayer;
extern const u8 gCrateIdleAnims[];

extern void Crate_ResetByKind(struct crate *self);
extern void Crate_CheckProximity(struct crate *self);
extern void Crate_Break(struct crate *self);
extern s32 Player_GetState(void *player);
extern s32 RandRange(s32 min, s32 max);
extern void PlaySfx(u32 sfxId);

void Crate_Update(struct crate *self)
{
    Sprite_Update(&self->sprite);

    switch (self->state) {
    case CRATE_STATE_SPAWNING:
        if (!self->sprite.animDone)
            break;
        Crate_ResetByKind(self);
        break;

    case CRATE_STATE_ACTIVE:
        if (self->kind == CRATE_KIND_NITRO) {
            if (!self->sprite.animDone)
                break;
            if ((u8)RandRange(0, 60) != 23)
                break;
            if (Sprite_IsOnScreen(&self->sprite) && Player_GetState(gPlayer) != 24) {
                PlaySfx(0x2F);
                self->sprite.tag = 0x28;
                self->sprite.stepTimer = 0;
                self->sprite.frame = 0;
                self->sprite.animDone = 0;
                self->sprite.base.f.b.bit3 = 0;
            }
            break;
        }
        if (self->kind == CRATE_KIND_PROXIMITY)
            Crate_CheckProximity(self);
        else if (self->tntTimer != 0)
            Crate_UpdateTntCountdown(self);
        else if (self->kind == CRATE_KIND_SLOT && self->slotSubState != SLOT_CRATE_LOCKED)
            Crate_UpdateSlot(self);
        break;

    case CRATE_STATE_BOUNCED:
        if (self->tntTimer != 0)
            Crate_UpdateTntCountdown(self);
        else if (self->kind == CRATE_KIND_SLOT && self->slotSubState != SLOT_CRATE_LOCKED)
            Crate_UpdateSlot(self);

        if (!self->sprite.animDone)
            break;

        if (self->tntTimer == 0) {
            u8 nextAnim;
            self->state = CRATE_STATE_ACTIVE;
            nextAnim = gCrateIdleAnims[self->kind];
            if (self->sprite.tag != nextAnim) {
                self->sprite.tag = nextAnim;
                self->sprite.stepTimer = 0;
                self->sprite.frame = 0;
                self->sprite.animDone = 0;
                self->sprite.base.f.b.bit3 = 0;
            }
        }
        break;

    case CRATE_STATE_BREAKING:
        self->breakDelay--;
        if (self->breakDelay == 0)
            Crate_Break(self);
        break;

    case CRATE_STATE_BROKEN:
        Crate_FinishBroken(self);
        break;

    case CRATE_STATE_SOLIDIFIED:
        if (!self->sprite.animDone)
            break;
        Crate_ResetByKind(self);
        break;
    }

    if (self->isFalling)
        Crate_UpdateFall(self);
}
