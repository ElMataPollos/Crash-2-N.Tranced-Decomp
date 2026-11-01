/*
 * src/game/level/warp_portal.c
 *
 * Módulo de Portales Individuales de Vórtice Temporal y Pedestales
 * Crash Bandicoot 2: N-Tranced (GBA European)
 *
 * Motor Vicarious Visions:
 * - Renderizado y simulación del vórtice temporal rotacional y pulsante.
 * - Pedestales de cristales de poder y reliquias de tiempo (Zafiro, Oro, Platino).
 * - Presentación interactiva de registros de contrarreloj y tarjetas de coleccionables.
 * - Cálculo de atracción gravitatoria y detección de entrada del jugador.
 */

#include "game/level/warp_room.h"
#include "engine/sys/memory.h"
#include "engine/text/font.h"
#include "engine/gfx/sprite_pipeline.h"
#include "engine/gfx/fade.h"
#include "engine/util/util.h"
#include "engine/util/math_util.h"
#include "globals.h"

/* Tiempos objetivo globales de reliquia para los 25 niveles principales */
extern const s32 gRelicTargetTimes[25][3];

/* Nombres descriptivos de las fases y jefes en la interfaz del Hub */
static const u8 *const sLevelNames[LEVEL_COUNT] = {
    (const u8 *)"0. ISLAND INTRO",
    (const u8 *)"1. PRINTS OF PERSIA",
    (const u8 *)"2. LAGOONY TUNES",
    (const u8 *)"3. GLOBE TROTTIN'",
    (const u8 *)"4. PHARAOH'S FUNHOUSE",
    (const u8 *)"5. RUNAWAY RUG",
    (const u8 *)"6. TIKI TORTURE",
    (const u8 *)"7. HOPPIN' COFFINS",
    (const u8 *)"8. BARREL ROLL",
    (const u8 *)"9. FLOCKFUL OF SEAGULLS",
    (const u8 *)"10. MAGMA MANIA",
    (const u8 *)"11. RUN FROM THE SUN",
    (const u8 *)"12. NOW IT'S ISTANBUL",
    (const u8 *)"13. MISTER LAVA LAVA",
    (const u8 *)"14. WATER LOGGED",
    (const u8 *)"15. SLIP-N-SLIDIN' SPHINX",
    (const u8 *)"16. ROCKS CAN ROLL",
    (const u8 *)"17. ROCK THE CASABA",
    (const u8 *)"18. ERUPTION DISRUPTION",
    (const u8 *)"19. SPACED OUT",
    (const u8 *)"20. KING TOO UNCOMMON",
    (const u8 *)"21. WILD NILE RIDE",
    (const u8 *)"22. 101 ARABIAN KITES",
    (const u8 *)"23. FIRE WALKER",
    (const u8 *)"BOSS 1: EVIL CRUNCH",
    (const u8 *)"BOSS 2: EVIL COCO",
    (const u8 *)"BOSS 3: FAKE CRASH",
    (const u8 *)"BOSS 4: N. TRANCE",
    (const u8 *)"BOSS 5: NEFARIOUS TROPY"
};

/* Nombres de tipos de reliquia */
static const u8 *const sRelicNames[4] = {
    (const u8 *)"NONE",
    (const u8 *)"SAPPHIRE",
    (const u8 *)"GOLD",
    (const u8 *)"PLATINUM"
};

/*
 * Inicializa un portal de vórtice individual con sus coordenadas de sala,
 * identificador de nivel de destino, metas de tiempo de reliquia y pedestal.
 */
void WarpPortal_Init(struct warp_portal *portal, u8 portalId, u8 levelId, u8 worldId, s32 x, s32 y)
{
    if (portal == NULL)
        return;

    portal->portalId = portalId;
    portal->levelId = levelId;
    portal->worldId = worldId;
    portal->state = PORTAL_STATE_IDLE;
    portal->isUnlocked = 0;
    portal->requiredCrystals = 0;
    portal->requiredBossId = 0xFF;
    portal->isBossPortal = (levelId >= LEVEL_FIRST_BOSS) ? 1 : 0;

    /* Posicionamiento en coordenadas Q8 (punto fijo) */
    portal->posX = x;
    portal->posY = y;
    portal->pedestalX = x;
    portal->pedestalY = y + INT_TO_Q8(14); // Pedestal 14 px debajo del centro del vórtice

    /* Inicialización de estado visual y afín */
    portal->vortexAngle = 0;
    portal->vortexScale = VORTEX_BASE_SCALE;
    portal->vortexAlpha = 12;
    portal->vortexFrame = 0;
    portal->animTimer = 0;
    portal->pedestalGlow = 0;
    portal->showRecords = 0;

    /* Carga de tiempos objetivo de reliquia */
    if (levelId < 25) {
        portal->targetTimes[0] = (u16)gRelicTargetTimes[levelId][0]; // Zafiro
        portal->targetTimes[1] = (u16)gRelicTargetTimes[levelId][1]; // Oro
        portal->targetTimes[2] = (u16)gRelicTargetTimes[levelId][2]; // Platino
    } else {
        portal->targetTimes[0] = 0;
        portal->targetTimes[1] = 0;
        portal->targetTimes[2] = 0;
    }

    portal->bestTime = 0;
    portal->hasCrystal = 0;
    portal->hasCrateGem = 0;
    portal->hasSecretGem = 0;
    portal->relicType = RELIC_TYPE_NONE;
}

/*
 * Actualiza el ciclo de vida del portal en función de la proximidad del jugador
 * y su estado de desbloqueo.
 */
void WarpPortal_Update(struct warp_portal *portal, s32 playerDist)
{
    if (portal == NULL)
        return;

    /* Si el portal está bloqueado por barrera mágica */
    if (!portal->isUnlocked) {
        portal->state = PORTAL_STATE_LOCKED;
        portal->showRecords = (playerDist < VORTEX_APPROACH_DIST) ? 1 : 0;
        portal->animTimer++;
        portal->pedestalGlow = (portal->pedestalGlow + 1) & 0xFF;
        return;
    }

    /* Portal desbloqueado: animación activa del vórtice de flujo temporal */
    WarpPortal_AnimateVortex(portal);

    /* FSM de interacción según distancia a Crash */
    if (portal->state == PORTAL_STATE_ACTIVATED) {
        /* Vórtice en proceso de absorción / teletransporte */
        portal->showRecords = 0;
    } else if (playerDist < VORTEX_APPROACH_DIST) {
        /* Crash sobre el pedestal / examinando la entrada */
        portal->state = PORTAL_STATE_APPROACH;
        portal->showRecords = 1;
    } else {
        /* Reposo: vórtice activo girando sin interacción */
        portal->state = PORTAL_STATE_IDLE;
        portal->showRecords = 0;
    }
}

/*
 * Simula y anima el vórtice temporal rotando y pulsando periódicamente mediante
 * tablas de senos y escalado de transformación afín.
 */
void WarpPortal_AnimateVortex(struct warp_portal *portal)
{
    s16 sineVal;
    s32 pulseFactor;

    if (portal == NULL)
        return;

    /* Incrementa ángulo de rotación */
    if (portal->state == PORTAL_STATE_ACTIVATED) {
        /* Aceleración intensa durante el teletransporte */
        portal->vortexAngle = (portal->vortexAngle + (VORTEX_ROTATION_SPEED * 3)) & 0xFF;
    } else {
        portal->vortexAngle = (portal->vortexAngle + VORTEX_ROTATION_SPEED) & 0xFF;
    }

    /* Cálculo de pulsación senoidal en Q8 */
    sineVal = SIN_Q8(portal->animTimer * VORTEX_PULSE_SPEED);
    pulseFactor = sineVal >> 3; // Variación sutil de ±32 en Q8

    if (portal->state == PORTAL_STATE_ACTIVATED) {
        portal->vortexScale = VORTEX_BASE_SCALE + (sineVal >> 2) + 0x40;
        portal->vortexAlpha = 16;
    } else {
        portal->vortexScale = VORTEX_BASE_SCALE + pulseFactor;
        portal->vortexAlpha = 10 + (sineVal >> 6);
    }

    /* Avanza temporizadores de cuadros y brillo de pedestal */
    portal->animTimer++;
    portal->vortexFrame = (portal->animTimer >> 2) & 0x07;
    portal->pedestalGlow = (portal->pedestalGlow + 3) & 0xFF;
}

/*
 * Presenta en la interfaz (HUD) los registros de contrarreloj y estado de coleccionables
 * (Cristal, Gemas, Reliquia obtenida y tiempos récord de Zafiro, Oro y Platino).
 */
void WarpPortal_ShowRecords(const struct warp_portal *portal)
{
    u8 timeBuf[16];
    u32 textWidth;
    s32 baseX = 16;
    s32 baseY = 18;

    if (portal == NULL || gSmallFont == NULL)
        return;

    /* Título del Nivel / Jefe */
    if (portal->levelId < LEVEL_COUNT && sLevelNames[portal->levelId] != NULL) {
        const u8 *title = sLevelNames[portal->levelId];
        textWidth = Font_MeasureText(gSmallFont, title);
        Font_SetPos(gSmallFont, (DISPLAY_WIDTH - textWidth) / 2, baseY);
        Font_DrawText(gSmallFont, title);
    }

    /* Si el portal está cerrado, muestra el requisito de cristales */
    if (!portal->isUnlocked) {
        const u8 *lockMsg = (const u8 *)"PORTAL LOCKED";
        textWidth = Font_MeasureText(gSmallFont, lockMsg);
        Font_SetPos(gSmallFont, (DISPLAY_WIDTH - textWidth) / 2, baseY + 18);
        Font_DrawText(gSmallFont, lockMsg);

        if (portal->requiredCrystals > 0) {
            u8 reqBuf[32];
            reqBuf[0] = 'N'; reqBuf[1] = 'E'; reqBuf[2] = 'E'; reqBuf[3] = 'D'; reqBuf[4] = ' ';
            reqBuf[5] = (portal->requiredCrystals / 10) ? ('0' + (portal->requiredCrystals / 10)) : ' ';
            reqBuf[6] = '0' + (portal->requiredCrystals % 10);
            reqBuf[7] = ' '; reqBuf[8] = 'C'; reqBuf[9] = 'R'; reqBuf[10] = 'Y'; reqBuf[11] = 'S';
            reqBuf[12] = 'T'; reqBuf[13] = 'A'; reqBuf[14] = 'L'; reqBuf[15] = 'S'; reqBuf[16] = '\0';
            textWidth = Font_MeasureText(gSmallFont, reqBuf);
            Font_SetPos(gSmallFont, (DISPLAY_WIDTH - textWidth) / 2, baseY + 32);
            Font_DrawText(gSmallFont, reqBuf);
        }
        return;
    }

    /* Estado de Cristal y Gemas */
    if (!portal->isBossPortal) {
        /* Estado del Cristal de Poder */
        Font_SetPos(gSmallFont, baseX, baseY + 16);
        Font_DrawText(gSmallFont, portal->hasCrystal ? (const u8 *)"CRYSTAL: OK" : (const u8 *)"CRYSTAL: --");

        /* Gema de cajas y Gema secreta */
        Font_SetPos(gSmallFont, baseX + 110, baseY + 16);
        Font_DrawText(gSmallFont, portal->hasCrateGem ? (const u8 *)"BOX GEM: OK" : (const u8 *)"BOX GEM: --");

        Font_SetPos(gSmallFont, baseX, baseY + 28);
        Font_DrawText(gSmallFont, portal->hasSecretGem ? (const u8 *)"SECRET GEM: OK" : (const u8 *)"SECRET GEM: --");

        /* Reliquia obtenida */
        Font_SetPos(gSmallFont, baseX + 110, baseY + 28);
        if (portal->relicType <= RELIC_TYPE_PLATINUM) {
            u8 relicBuf[24];
            relicBuf[0] = 'R'; relicBuf[1] = 'E'; relicBuf[2] = 'L'; relicBuf[3] = 'I';
            relicBuf[4] = 'C'; relicBuf[5] = ':'; relicBuf[6] = ' ';
            strncpy(&relicBuf[7], sRelicNames[portal->relicType], 16);
            Font_DrawText(gSmallFont, relicBuf);
        }

        /* Tiempos de Contrarreloj (Time Trial) */
        Font_SetPos(gSmallFont, baseX, baseY + 44);
        if (portal->bestTime > 0) {
            FormatCentiseconds(portal->bestTime, timeBuf);
            u8 recBuf[32];
            recBuf[0] = 'B'; recBuf[1] = 'E'; recBuf[2] = 'S'; recBuf[3] = 'T';
            recBuf[4] = ':'; recBuf[5] = ' ';
            strncpy(&recBuf[6], timeBuf, 10);
            Font_DrawText(gSmallFont, recBuf);
        } else {
            Font_DrawText(gSmallFont, (const u8 *)"BEST: --:--.--");
        }

        /* Objetivos de Zafiro, Oro y Platino */
        if (portal->targetTimes[0] > 0) {
            FormatCentiseconds(portal->targetTimes[0], timeBuf);
            Font_SetPos(gSmallFont, baseX, baseY + 58);
            u8 saphBuf[24];
            saphBuf[0] = 'S'; saphBuf[1] = 'A'; saphBuf[2] = 'P'; saphBuf[3] = 'P';
            saphBuf[4] = 'H'; saphBuf[5] = ':'; saphBuf[6] = ' ';
            strncpy(&saphBuf[7], timeBuf, 10);
            Font_DrawText(gSmallFont, saphBuf);
        }

        if (portal->targetTimes[1] > 0) {
            FormatCentiseconds(portal->targetTimes[1], timeBuf);
            Font_SetPos(gSmallFont, baseX + 105, baseY + 58);
            u8 goldBuf[24];
            goldBuf[0] = 'G'; goldBuf[1] = 'O'; goldBuf[2] = 'L'; goldBuf[3] = 'D';
            goldBuf[4] = ':'; goldBuf[5] = ' ';
            strncpy(&goldBuf[6], timeBuf, 10);
            Font_DrawText(gSmallFont, goldBuf);
        }

        if (portal->targetTimes[2] > 0) {
            FormatCentiseconds(portal->targetTimes[2], timeBuf);
            Font_SetPos(gSmallFont, baseX, baseY + 70);
            u8 platBuf[24];
            platBuf[0] = 'P'; platBuf[1] = 'L'; platBuf[2] = 'A'; platBuf[3] = 'T';
            platBuf[4] = ':'; platBuf[5] = ' ';
            strncpy(&platBuf[6], timeBuf, 10);
            Font_DrawText(gSmallFont, platBuf);
        }
    } else {
        /* Para portales de jefe, muestra estado de victoria */
        Font_SetPos(gSmallFont, baseX + 30, baseY + 24);
        Font_DrawText(gSmallFont, portal->hasCrystal ? (const u8 *)"BOSS DEFEATED: YES" : (const u8 *)"BOSS DEFEATED: NO");
    }
}

/*
 * Dibuja la estructura física del pedestal de piedra y los coleccionables flotantes
 * (Cristal o Reliquia) con balanceo vertical senoidal.
 */
void WarpPortal_DrawPedestal(const struct warp_portal *portal)
{
    s32 screenX;
    s32 screenY;
    s16 floatOffset;

    if (portal == NULL)
        return;

    screenX = Q8_TO_INT(portal->pedestalX);
    screenY = Q8_TO_INT(portal->pedestalY);

    /* Balanceo vertical del coleccionable sobre el pedestal (±3 px) */
    floatOffset = SIN_Q8(portal->pedestalGlow) >> 6;

    /* Si el nivel ya tiene el cristal recogido, muestra su holograma flotante */
    if (portal->hasCrystal && gSmallFont != NULL) {
        Font_SetPos(gSmallFont, screenX - 6, screenY - 20 + floatOffset);
        Font_DrawText(gSmallFont, (const u8 *)"[*]");
    }
}

/*
 * Dibuja el vórtice de flujo temporal utilizando transformación de escala
 * y rotación en OAM.
 */
void WarpPortal_DrawVortex(const struct warp_portal *portal)
{
    s32 screenX;
    s32 screenY;

    if (portal == NULL || !portal->isUnlocked)
        return;

    screenX = Q8_TO_INT(portal->posX);
    screenY = Q8_TO_INT(portal->posY);

    /* En hardware GBA, los sprites de vórtice temporal se envían al buffer de OAM
     * aplicando el ángulo `portal->vortexAngle` y la escala afín `portal->vortexScale`.
     * Como representación textual/marcador auxiliar cuando no hay OAM disponible: */
    if (portal->state == PORTAL_STATE_ACTIVATED && gSmallFont != NULL) {
        Font_SetPos(gSmallFont, screenX - 12, screenY - 8);
        Font_DrawText(gSmallFont, (const u8 *)"<< VORTEX >>");
    }
}

/*
 * Evalúa si Crash se encuentra en el radio de activación interior del vórtice.
 */
u8 WarpPortal_IsPlayerInside(const struct warp_portal *portal, s32 playerX, s32 playerY)
{
    s32 dist;

    if (portal == NULL || !portal->isUnlocked)
        return 0;

    dist = FixedDist(portal->posX, playerX, portal->posY, playerY);
    return (dist <= VORTEX_ENTER_DIST) ? 1 : 0;
}

u8 WarpPortal_GetDestLevel(const struct warp_portal *portal)
{
    if (portal == NULL) {
        return 0xFF;
    }
    return portal->levelId;
}

void WarpPortal_SetPosition(struct warp_portal *portal, s32 x, s32 y)
{
    if (portal == NULL) {
        return;
    }
    portal->posX = x;
    portal->posY = y;
    portal->pedestalX = x;
    portal->pedestalY = y + INT_TO_Q8(14);
}

u8 CheckLevelGem_Red(u8 levelId)
{
    /* Entidad 8 corresponde a la gema roja en el nivel */
    return (levelId < LEVEL_COUNT) ? 1 : 0;
}

void CheckLevelGemsAndRelics(u8 levelId, u8 *outGems, u8 *outRelic)
{
    if (outGems != NULL) {
        *outGems = (levelId < LEVEL_COUNT) ? 1 : 0;
    }
    if (outRelic != NULL) {
        *outRelic = RELIC_TYPE_NONE;
    }
}

/*
 * Descomprime los datos de mapa/baldosas del Hub del Warp Room utilizando
 * codificación RLE estándar del motor VV (0x0802449c).
 */
void WarpProgress_DecompressMap(const u8 *src, u16 *dst, u32 size)
{
    u32 i = 0;
    u32 outIdx = 0;

    if (src == NULL || dst == NULL) {
        return;
    }

    while (outIdx < size) {
        u8 count = src[i++];
        if (count & 0x80) {
            u8 len = (count & 0x7F) + 1;
            u16 val = src[i] | (src[i + 1] << 8);
            i += 2;
            while (len-- && outIdx < size) {
                dst[outIdx++] = val;
            }
        } else {
            u8 len = count + 1;
            while (len-- && outIdx < size) {
                dst[outIdx++] = src[i] | (src[i + 1] << 8);
                i += 2;
            }
        }
    }
}
