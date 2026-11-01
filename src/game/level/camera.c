#include "core.h"
#include "game/level/bg_layer.h"

/* Seguimiento y Suavizado de Cámara del Nivel (Camera)
 * Calcula el desplazamiento look-ahead según la orientación (`StepFacing`) o dirección de movimiento
 * (`StepDirectional`) del objetivo y publica el scroll centrado en pantalla hacia `LevelLayers`.
 */

#define PART_DIR_X_MASK (PART_DIR_RIGHT | PART_DIR_LEFT)
#define PART_DIR_Y_MASK (PART_DIR_UP | PART_DIR_DOWN)

extern struct level_layers *gLevelLayers;
extern void LevelLayers_SetScroll(struct level_layers *self, s32 x, s32 y);

void Camera_StepDirectional(struct camera_follow *self)
{
    s32 goalX = self->target->base.x;
    s32 goalY = self->target->base.y;
    u8 dir = self->target->dir;

    if (dir != 0) {
        if ((dir & PART_DIR_UP) && self->vy > -CAMERA_LOOK_AHEAD_Y)
            self->vy -= CAMERA_LOOK_AHEAD_STEP;
        else if ((dir & PART_DIR_DOWN) && self->vy <= CAMERA_LOOK_AHEAD_Y - 1)
            self->vy += CAMERA_LOOK_AHEAD_STEP;

        if ((dir & PART_DIR_LEFT) && self->vx > -CAMERA_LOOK_AHEAD_X)
            self->vx -= CAMERA_LOOK_AHEAD_STEP;
        else if ((dir & PART_DIR_RIGHT) && self->vx <= CAMERA_LOOK_AHEAD_X - 1)
            self->vx += CAMERA_LOOK_AHEAD_STEP;

        if (!(dir & PART_DIR_X_MASK)) {
            if (self->vx > 0)
                self->vx -= CAMERA_LOOK_AHEAD_STEP;
            else if (self->vx < 0)
                self->vx += CAMERA_LOOK_AHEAD_STEP;
        }

        if (!(dir & PART_DIR_Y_MASK)) {
            if (self->vy > 0)
                self->vy -= CAMERA_LOOK_AHEAD_STEP;
            else if (self->vy < 0)
                self->vy += CAMERA_LOOK_AHEAD_STEP;
        }
    }

    goalX += self->vx - self->x;
    self->x += goalX / 4;
    goalY += self->vy - self->y;
    self->y += goalY / 4;
}

void Camera_StepFacing(struct camera_follow *self)
{
    s32 goalX = self->target->base.x;
    s32 goalY = self->target->base.y;

    if ((self->target->mirror << 27) < 0) {
        if (self->vx > -CAMERA_FACING_LOOK_AHEAD_X)
            self->vx -= CAMERA_LOOK_AHEAD_STEP;
    } else {
        if (self->vx <= CAMERA_FACING_LOOK_AHEAD_X - 1)
            self->vx += CAMERA_LOOK_AHEAD_STEP;
    }

    self->vy = CAMERA_FACING_OFFSET_Y;
    goalX += self->vx;
    goalY += self->vy;
    self->x += (goalX - self->x) / 4;
    self->y += (goalY - self->y) / 4;
}

void Camera_Snap(struct camera_follow *self)
{
    struct sprite_obj *followed = self->target;

    self->x = followed->base.x;
    self->y = followed->base.y;

    if (self->mode == CAMERA_MODE_FACING) {
        if ((followed->mirror << 27) < 0)
            self->vx = -CAMERA_FACING_LOOK_AHEAD_X;
        else
            self->vx = CAMERA_FACING_LOOK_AHEAD_X;
        self->vy = CAMERA_FACING_OFFSET_Y;
    } else {
        self->vx = 0;
        self->vy = 0;
    }

    self->x += self->vx;
    self->y += self->vy;
    LevelLayers_SetScroll(gLevelLayers, self->x - INT_TO_Q8(DISPLAY_CENTER_X),
                          self->y - INT_TO_Q8(DISPLAY_CENTER_Y));
}

void Camera_Update(struct camera_follow *self)
{
    switch (self->mode) {
    case CAMERA_MODE_FACING:
        Camera_StepFacing(self);
        break;
    case CAMERA_MODE_DIRECTIONAL:
        Camera_StepDirectional(self);
        break;
    case CAMERA_MODE_STILL:
        break;
    }

    LevelLayers_SetScroll(gLevelLayers, self->x - INT_TO_Q8(DISPLAY_CENTER_X),
                          self->y - INT_TO_Q8(DISPLAY_CENTER_Y));
}
