#include "core.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"

/* Actualización del Juego por Fotograma (`UpdateGameFrame`)
 * Orden exacto de actualización del motor de Vicarious Visions:
 * 1. Jugador -> 2. Cámara -> 3. Capas de fondo -> 4. Cajas -> 5. Entidades (`PartList`)
 * -> 6. Resolución de colisiones -> 7. Reloj Contrarreloj y HUD.
 */

extern void *gPlayer;
extern void *gLevelLayers;
extern struct part_list *gPartList;
extern struct level_state *gLevelState;
extern struct vec2 gCameraPos;

extern void Player_Update(void *player);
extern void Player_Draw(void *player);
extern void Camera_Update(void);
extern void LevelLayers_Scroll(void *layers, s32 targetX, s32 targetY);
extern void Hud_Update(void *hud);
extern void Hud_Draw(void *hud);
extern void LevelState_UpdateTimeTrial(struct level_state *self);

void UpdateGameFrame(void)
{
    Player_Update(gPlayer);
    Camera_Update();
    LevelLayers_Scroll(gLevelLayers, Q8_TO_INT(gCameraPos.x), Q8_TO_INT(gCameraPos.y));
    Crate_UpdateAll();
    PartList_Update(gPartList);
    ResolvePlayerCollisions();
    PartList_Draw(gPartList);
    Player_Draw(gPlayer);
    LevelState_UpdateTimeTrial(gLevelState);
    Hud_Update(gLevelState->hud);
    Hud_Draw(gLevelState->hud);
}
