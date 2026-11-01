/*
 * src/game/level/warp_room.c
 *
 * Sala Central de Portales / Hub de Teletransporte (Nivel 0: "Island Intro" y Vórtices Temporales)
 * Crash Bandicoot 2: N-Tranced (GBA European)
 *
 * Motor Vicarious Visions:
 * - FSM del Hub interdimensional y selección de mundos/islas flotantes.
 * - Coordinación de portales de vórtice, comprobación de requisitos de cristales y jefes.
 * - Despacho de teletransporte temporal y absorción gravitatoria hacia los niveles.
 * - Cálculo dinámico de completitud global (101%).
 */

#include "game/level/warp_room.h"
#include "engine/sys/memory.h"
#include "engine/gfx/fade.h"
#include "engine/util/math_util.h"
#include "globals.h"

extern struct level_state *gLevelState;
extern struct moving_sprite *gPlayer;
extern void PlaySfx(u32 sfxId);

/* Tabla de niveles por mundo: 4-5 fases regulares + 1 portal de jefe */
static const u8 sWorldLevelMap[WARP_WORLD_COUNT][WARP_ROOM_MAX_PORTALS] = {
    { LEVEL_PRINTS_OF_PERSIA, LEVEL_RUNAWAY_RUG, LEVEL_NOW_ITS_ISTANBUL, LEVEL_ROCK_THE_CASABA, LEVEL_101_ARABIAN_KITES, LEVEL_EVIL_CRUNCH },
    { LEVEL_LAGOONY_TUNES, LEVEL_TIKI_TORTURE, LEVEL_WATER_LOGGED, LEVEL_WILD_NILE_RIDE, LEVEL_BARREL_ROLL, LEVEL_EVIL_COCO },
    { LEVEL_PHARAOHS_FUNHOUSE, LEVEL_HOPPIN_COFFINS, LEVEL_SLIP_N_SLIDIN_SPHINX, LEVEL_KING_TOO_UNCOMMON, LEVEL_RUN_FROM_THE_SUN, LEVEL_FAKE_CRASH },
    { LEVEL_MAGMA_MANIA, LEVEL_MISTER_LAVA_LAVA, LEVEL_ERUPTION_DISRUPTION, LEVEL_FIRE_WALKER, LEVEL_ROCKS_CAN_ROLL, LEVEL_N_TRANCE },
    { LEVEL_GLOBE_TROTTIN, LEVEL_FLOCKFUL_OF_SEAGULLS, LEVEL_SPACED_OUT, 0xFF, 0xFF, LEVEL_N_TROPY }
};

/* Posiciones espaciales Q8 de los pedestales en el semicírculo del Hub */
static const struct vec2 sPedestalPositions[WARP_ROOM_MAX_PORTALS] = {
    { INT_TO_Q8(40),  INT_TO_Q8(100) },
    { INT_TO_Q8(80),  INT_TO_Q8(70)  },
    { INT_TO_Q8(120), INT_TO_Q8(60)  },
    { INT_TO_Q8(160), INT_TO_Q8(70)  },
    { INT_TO_Q8(200), INT_TO_Q8(100) },
    { INT_TO_Q8(120), INT_TO_Q8(130) }  // Portal de Jefe en el centro elevado
};

void WarpRoom_Init(struct warp_room *self, u8 worldId)
{
    u8 i;

    if (self == NULL) {
        return;
    }

    if (worldId >= WARP_WORLD_COUNT) {
        worldId = 0;
    }

    self->state = WARP_ROOM_STATE_INIT;
    self->prevState = WARP_ROOM_STATE_INIT;
    self->currentWorld = worldId;
    self->selectedPortalIndex = 0xFF;
    self->teleportTimer = 0;
    self->fadeTimer = 0;
    self->targetLevelId = 0;
    self->allowInput = 1;
    self->roomTimer = 0;
    self->cameraX = 0;
    self->cameraY = 0;
    self->levelState = gLevelState;

    WarpRoom_SwitchWorld(self, worldId);
    WarpRoom_RefreshProgress(self);
    self->state = WARP_ROOM_STATE_WALK;
}

void WarpRoom_SwitchWorld(struct warp_room *self, u8 newWorld)
{
    u8 i;
    u8 count = 0;

    if (self == NULL || newWorld >= WARP_WORLD_COUNT) {
        return;
    }

    self->currentWorld = newWorld;
    self->selectedPortalIndex = 0xFF;

    for (i = 0; i < WARP_ROOM_MAX_PORTALS; i++) {
        u8 lvl = sWorldLevelMap[newWorld][i];
        if (lvl != 0xFF) {
            s32 px = sPedestalPositions[i].x;
            s32 py = sPedestalPositions[i].y;
            WarpPortal_Init(&self->portals[i], i, lvl, newWorld, px, py);
            count++;
        } else {
            self->portals[i].state = PORTAL_STATE_LOCKED;
            self->portals[i].isUnlocked = 0;
            self->portals[i].levelId = 0xFF;
        }
    }
    self->portalCount = count;
}

void WarpRoom_RefreshProgress(struct warp_room *self)
{
    u8 crystals = 0;
    u8 relics = 0;
    u8 gems = 0;
    u8 i;

    if (self == NULL) {
        return;
    }

    /* Calcular totales de coleccionables en base a las 29 fases */
    for (i = 0; i < self->portalCount; i++) {
        if (self->portals[i].hasCrystal) crystals++;
        if (self->portals[i].relicType != RELIC_TYPE_NONE) relics++;
        if (self->portals[i].hasCrateGem) gems++;
        if (self->portals[i].hasSecretGem) gems++;
    }

    self->totalCrystals = crystals;
    self->totalRelics = relics;
    self->totalGems = gems;

    /* Cálculo de completitud de juego hacia el 101% */
    self->completionPercent = (u8)(((crystals + relics + gems) * 101) / COMPLETION_TOTAL);
    if (self->completionPercent > 101) {
        self->completionPercent = 101;
    }
}

u8 WarpRoom_CheckPortalUnlock(const struct warp_room *self, u8 portalIdx)
{
    const struct warp_portal *portal;

    if (self == NULL || portalIdx >= self->portalCount) {
        return 0;
    }

    portal = &self->portals[portalIdx];

    if (!portal->isBossPortal) {
        return 1;
    }

    /* El portal del jefe requiere los 4-5 cristales del mundo */
    return (self->totalCrystals >= portal->requiredCrystals) ? 1 : 0;
}

void WarpRoom_SelectLevel(struct warp_room *self, u8 portalIdx)
{
    if (self == NULL || portalIdx >= self->portalCount) {
        return;
    }

    if (!WarpRoom_CheckPortalUnlock(self, portalIdx)) {
        PlaySfx(SFX_PORTAL_LOCKED);
        return;
    }

    self->selectedPortalIndex = portalIdx;
    self->targetLevelId = self->portals[portalIdx].levelId;
    self->state = WARP_ROOM_STATE_TELEPORT_START;
    self->teleportTimer = 60;
    self->allowInput = 0;
    self->portals[portalIdx].state = PORTAL_STATE_ACTIVATED;

    PlaySfx(SFX_TELEPORT);
}

void WarpRoom_Update(struct warp_room *self)
{
    s32 playerX = 0;
    s32 playerY = 0;
    u8 i;

    if (self == NULL) {
        return;
    }

    self->roomTimer++;

    if (gPlayer != NULL) {
        playerX = gPlayer->sprite.base.x;
        playerY = gPlayer->sprite.base.y;
    }

    /* Actualizar portales de vórtice */
    for (i = 0; i < self->portalCount; i++) {
        struct warp_portal *portal = &self->portals[i];
        s32 dx = playerX - portal->posX;
        s32 dy = playerY - portal->posY;
        s32 dist = FixedDist(dx, dy);

        WarpPortal_Update(portal, dist);

        /* Si el jugador está sobre el pedestal en modo caminar */
        if (self->state == WARP_ROOM_STATE_WALK && dist < VORTEX_ENTER_DIST) {
            WarpRoom_SelectLevel(self, i);
            break;
        }
    }

    /* FSM de la Sala de Portales */
    switch (self->state) {
    case WARP_ROOM_STATE_WALK:
        break;

    case WARP_ROOM_STATE_TELEPORT_START:
        if (self->teleportTimer > 0) {
            self->teleportTimer--;
        } else {
            self->state = WARP_ROOM_STATE_TELEPORTING;
            self->teleportTimer = 45;
        }
        break;

    case WARP_ROOM_STATE_TELEPORTING:
        if (self->teleportTimer > 0) {
            self->teleportTimer--;
        } else {
            self->state = WARP_ROOM_STATE_FADE_OUT;
            self->fadeTimer = 30;
        }
        break;

    case WARP_ROOM_STATE_FADE_OUT:
        if (self->fadeTimer > 0) {
            self->fadeTimer--;
        } else {
            /* Ejecutar cambio de fase en el gestor de niveles */
            if (self->levelState != NULL) {
                LevelState_ResetForLevel(self->levelState, self->targetLevelId);
            }
        }
        break;

    case WARP_ROOM_STATE_RETURN:
        self->state = WARP_ROOM_STATE_WALK;
        self->allowInput = 1;
        break;

    default:
        break;
    }
}

void WarpRoom_Draw(struct warp_room *self)
{
    u8 i;

    if (self == NULL) {
        return;
    }

    /* Dibujar pedestales y vórtices temporales */
    for (i = 0; i < self->portalCount; i++) {
        WarpPortal_DrawPedestal(&self->portals[i]);
        WarpPortal_DrawVortex(&self->portals[i]);
        if (self->portals[i].showRecords) {
            WarpPortal_ShowRecords(&self->portals[i]);
        }
    }
}

void WarpRoom_HandleInput(struct warp_room *self, u32 keys)
{
    if (self == NULL || !self->allowInput) {
        return;
    }

    /* Cambio rápido de mundo con gatillos L/R */
    if (keys & L_BUTTON) {
        u8 prevWorld = (self->currentWorld == 0) ? (WARP_WORLD_COUNT - 1) : (self->currentWorld - 1);
        WarpRoom_SwitchWorld(self, prevWorld);
        PlaySfx(SFX_MENU_MOVE);
    } else if (keys & R_BUTTON) {
        u8 nextWorld = (self->currentWorld + 1) % WARP_WORLD_COUNT;
        WarpRoom_SwitchWorld(self, nextWorld);
        PlaySfx(SFX_MENU_MOVE);
    }
}

u8 WarpRoom_IsWorldUnlocked(const struct warp_room *self, u8 worldId)
{
    if (self == NULL || worldId >= WARP_WORLD_COUNT) {
        return 0;
    }

    /* Mundo 0 (Persia) siempre desbloqueado desde el inicio */
    if (worldId == WARP_WORLD_PERSIA) {
        return 1;
    }

    /* Cada mundo sucesivo requiere derrotar al jefe anterior */
    return (self->totalCrystals >= (worldId * 4)) ? 1 : 0;
}

void WarpRoom_PrevPortal(struct warp_room *self)
{
    s8 idx;

    if (self == NULL || self->portalCount == 0) {
        return;
    }

    idx = (self->selectedPortalIndex == 0xFF) ? 0 : (s8)self->selectedPortalIndex;
    do {
        if (idx <= 0) {
            idx = (s8)(self->portalCount - 1);
        } else {
            idx--;
        }
    } while (!self->portals[idx].isUnlocked && idx != self->selectedPortalIndex);

    self->selectedPortalIndex = (u8)idx;
}

void WarpRoom_NextPortal(struct warp_room *self)
{
    u8 idx;

    if (self == NULL || self->portalCount == 0) {
        return;
    }

    idx = (self->selectedPortalIndex == 0xFF) ? 0 : self->selectedPortalIndex;
    do {
        idx++;
        if (idx >= self->portalCount) {
            idx = 0;
        }
    } while (!self->portals[idx].isUnlocked && idx != self->selectedPortalIndex);

    self->selectedPortalIndex = idx;
}

s32 WarpRoom_GetCameraCenterX(const struct warp_room *self)
{
    if (self == NULL) {
        return 0;
    }
    return self->cameraX - (INT_TO_Q8(DISPLAY_WIDTH) / 2);
}

s32 WarpRoom_GetCameraCenterY(const struct warp_room *self)
{
    if (self == NULL) {
        return 0;
    }
    return self->cameraY - (INT_TO_Q8(DISPLAY_HEIGHT) / 2);
}

void WarpRoom_ClampCamera(struct warp_room *self, s32 minX, s32 maxX, s32 minY, s32 maxY)
{
    if (self == NULL) {
        return;
    }

    if (self->cameraX < minX) {
        self->cameraX = minX;
    } else if (self->cameraX > maxX) {
        self->cameraX = maxX;
    }

    if (self->cameraY < minY) {
        self->cameraY = minY;
    } else if (self->cameraY > maxY) {
        self->cameraY = maxY;
    }
}

void WarpRoom_Destroy(struct warp_room *self)
{
    (void)self;
}
