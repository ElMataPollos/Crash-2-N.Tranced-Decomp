#include "core.h"
#include "engine/sys/memory.h"
#include "engine/sys/key_input.h"
#include "engine/gfx/palette_cache.h"
#include "game/entities/part_list.h"
#include "game/level/bg_layer.h"
#include "game/level/level_state.h"
#include "game/crash/player.h"

/* Controlador de Entrada para Vehículo Hover en Salas Tipo 2 (InputCtrl) */

extern const struct speed_ramp gInputCtrlMotionRecords[];
extern void (*const gInputCtrlStateFuncs[4])(struct input_ctrl *self);
extern struct level_layers *gLevelLayers;
extern struct palette_cache *gPaletteCache;

static inline void QueueNowX(struct input_ctrl *self, u8 entry)
{
    self->motionXPending = 1;
    self->motionX = entry;
}

static inline void QueueNowY(struct input_ctrl *self, u8 entry)
{
    self->motionYPending = 1;
    self->motionY = entry;
}

void InputCtrl_KillPlayer(struct input_ctrl *self, s32 anim)
{
    struct sprite *s = &self->target->base.base.base;
    Audio_PlaySfx(gAudioContext, 0x14, 0x100);
    Ctrl_SetMode(&self->base, INPUT_CTRL_STATE_DEAD);
    Ctrl_SetTargetAnim(&self->base, &self->target->base.base, anim);
    s->base.flags &= ~((1 << ENTITY_BIT_COLLIDES) | (1 << ENTITY_BIT_VULNERABLE));
    self->target->dead = 1;
    LevelState_LoseLife(gLevelState);
    PaletteCache_LoadSlot(gPaletteCache, s->palette, s->bank->anims[s->tag].paletteId);
}

void InputCtrl_StateStart(struct input_ctrl *self)
{
    InputCtrl_SetModeAnim(self, INPUT_CTRL_STATE_RIDE, 0, 0, 0);
    self->motionXPending = 1;
    self->motionX = 1;
    self->motionYPending = 1;
    self->motionY = 0;
    self->dirState = INPUT_CTRL_DIR_STATE_NONE;
    if (self->cameraLead == NULL) {
        self->cameraLead = (struct camera_lead *)mem_alloc(sizeof(struct camera_lead));
        CameraLead_Init(self->cameraLead);
        PartList_Add(CollidableList(), &self->cameraLead->base.base.base);
    }
    CameraLead_Reset(self->cameraLead);
}

void InputCtrl_Update(struct input_ctrl *self, struct moving_sprite *part)
{
    (void)part;
    if (self->base.state != INPUT_CTRL_STATE_DEAD) {
        u16 keys = gKeys.held;
        s32 x = self->target->base.base.base.base.x;

        if (x > INT_TO_Q8(gLevelLayers->layer0->base.widthPx) - INT_TO_Q8(10)) {
            Entity_MarkGone(&self->cameraLead->base.base.base);
            self->cameraLead = NULL;
            RequestRoomExit();
        }

        if ((keys & DPAD_UP) && self->dirState != INPUT_CTRL_DIR_STATE_UP) {
            QueueNowY(self, 3);
            self->dirState = INPUT_CTRL_DIR_STATE_UP;
        } else if ((keys & DPAD_DOWN) && self->dirState != INPUT_CTRL_DIR_STATE_DOWN) {
            QueueNowY(self, 5);
            self->dirState = INPUT_CTRL_DIR_STATE_DOWN;
        } else if (!(keys & (DPAD_UP | DPAD_DOWN))) {
            QueueNowY(self, 0);
            self->dirState = INPUT_CTRL_DIR_STATE_NONE;
        }

        if ((keys & DPAD_LEFT) && self->flag20) {
            QueueNowX(self, 7);
            self->cameraLead->targetOffset = INT_TO_Q8(50);
            if (++self->timer > 30) {
                self->flag20 = 0;
                self->timer = 10;
            }
        } else if (keys & DPAD_RIGHT) {
            QueueNowX(self, 8);
            self->cameraLead->targetOffset = INT_TO_Q8(10);
        } else if (!(keys & (DPAD_LEFT | DPAD_RIGHT)) || ((keys & DPAD_LEFT) && !self->flag20)) {
            self->cameraLead->targetOffset = INT_TO_Q8(30);
            QueueNowX(self, 1);
        }

        if (!self->flag20 && --self->timer < 0) {
            self->timer = 0;
            if (!(keys & DPAD_LEFT))
                self->flag20 = 1;
        }
    }

    gInputCtrlStateFuncs[self->base.state](self);
    InputCtrl_ApplyMotion(self);
}

void InputCtrl_ApplyMotion(struct input_ctrl *self)
{
    if (self->motionXPending == 1) {
        const struct speed_ramp *rec = &gInputCtrlMotionRecords[self->base.animSet->entries[self->motionX][0]];
        if (self->motionXKeepSpeed)
            Ctrl_SetTargetMotionX(&self->target->base.base, &rec->start);
        else
            Ctrl_StartTargetMotionX(&self->target->base.base, &rec->start);
        self->motionXPending = 0;
        self->motionXKeepSpeed = 0;
    }
    if (self->motionYPending == 1) {
        const struct speed_ramp *rec = &gInputCtrlMotionRecords[self->base.animSet->entries[self->motionY][1]];
        if (self->motionYKeepSpeed)
            Ctrl_SetTargetMotionY(&self->target->base.base, rec);
        else
            Ctrl_StartTargetMotionY(&self->target->base.base, rec);
        self->motionYPending = 0;
        self->motionYKeepSpeed = 0;
    }
}

void InputCtrl_SetModeAnim(struct input_ctrl *self, s32 mode, s32 anim, s32 unused3, s32 unused4)
{
    (void)unused3;
    (void)unused4;
    Ctrl_SetMode(&self->base, mode);
    Ctrl_SetTargetAnim(&self->base, &self->target->base.base, anim);
}

void InputCtrl_StateDead(struct input_ctrl *self)
{
    if (self->target->base.base.base.animDone)
        Entity_MarkGone(&self->target->base.base.base.base);
}

void InputCtrl_StateUnusedRide(struct input_ctrl *self)
{
    if (self->target->base.base.base.animDone) {
        InputCtrl_SetModeAnim(self, INPUT_CTRL_STATE_RIDE, 0, 0, 0);
        QueueNowX(self, 2);
    }
}

void InputCtrl_StateRide(struct input_ctrl *self)
{
    if (self->target->base.base.base.animDone)
        InputCtrl_SetModeAnim(self, INPUT_CTRL_STATE_UNUSED_RIDE, 0, 0, 0);
}

void InputCtrl_Restart(struct input_ctrl *self)
{
    InputCtrl_SetModeAnim(self, INPUT_CTRL_STATE_START, 0, 0, 0);
    self->motionXPending = 1;
    self->motionX = 0;
    self->motionYPending = 1;
    self->motionY = 0;
}

void InputCtrl_Reset(struct input_ctrl *self)
{
    self->base.state = INPUT_CTRL_STATE_RIDE;
    self->motionX = 0;
    self->motionY = 0;
    self->motionXPending = 1;
    self->motionYPending = 1;
    self->target = NULL;
    self->cameraLead = NULL;
    self->flag20 = 0;
}

void InputCtrl_HandleEvent(struct input_ctrl *self, s32 from, s32 event, s32 arg)
{
    (void)from;
    (void)arg;
    if (event >= EVENT_HIT && event <= EVENT_HIT_EXPLOSION)
        InputCtrl_KillPlayer(self, 1);
}

void InputCtrl_Attach(struct input_ctrl *self, struct moving_sprite *owner)
{
    self->target = (struct player *)owner;
}

void InputCtrl_Destroy(struct input_ctrl *self) { Ctrl_Destroy(&self->base); }
void InputCtrl_Init(struct input_ctrl *self) { Ctrl_Init(&self->base); InputCtrl_Reset(self); }
void InputCtrl_SetMotionYPending(struct input_ctrl *self) { self->motionYPending = 1; }
void InputCtrl_SetMotionXPending(struct input_ctrl *self) { self->motionXPending = 1; }
void InputCtrl_CancelMotionY(struct input_ctrl *self) { self->motionYPending = 0; self->motionYKeepSpeed = 0; }
void InputCtrl_CancelMotionX(struct input_ctrl *self) { self->motionXPending = 0; self->motionXKeepSpeed = 0; }
u8 InputCtrl_IsMotionYPending(struct input_ctrl *self) { return self->motionYPending; }
