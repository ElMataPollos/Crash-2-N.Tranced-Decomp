#include "core.h"
#include "game/crates/crate.h"
#include "game/level/level_state.h"
#include "game/objects/pickups.h"

/* Instanciación de Entidades de Sala y Enlazado de Pilas de Cajas (`LevelEntityFlags_SpawnRoomEntities`)
 * Recorre los grupos de entidades de la sala omitiendo aquellas con el bit `gone` activo,
 * y construye los enlaces verticales `above`/`below` entre cajas apiladas.
 */

struct level_entity_rec {
    u16 type;
    u16 x;
    u16 y;
    u16 param;
};

struct level_entity_group {
    u16 pad;
    u16 count;
    const struct level_entity_rec *entities;
};

struct level_entity_list {
    u16 pad;
    u16 groupCount;
    const struct level_entity_group *groups;
};

struct level_link {
    u16 from;
    u16 to;
};

struct level_link_list {
    u16 count;
    u16 pad;
    const struct level_link *links;
};

extern struct entity_spawner *gEntitySpawner;
extern struct crate_list *gCrateList;

void LevelEntityFlags_SpawnRoomEntities(struct level_entity_flags *self,
                                        const struct level_entity_list *list,
                                        const struct level_link_list *links,
                                        s32 posArg, s32 unused)
{
    s32 counter = 0;
    s32 g, k, i, j;
    (void)posArg;
    (void)unused;

    LevelEntityFlags_Save(self);

    if (list != NULL) {
        for (g = list->groupCount - 1; g >= 0; g--) {
            const struct level_entity_group *group = &list->groups[g];
            for (k = 0; k < group->count; k++) {
                if (!LevelEntityFlags_TestFlag0(self, counter)) {
                    EntitySpawner_Spawn(gEntitySpawner, (u32)counter, &group->entities[k].type);
                }
                counter++;
            }
        }
    }

    if (links == NULL || gCrateList == NULL)
        return;

    for (i = gCrateList->count - 1; i >= 0; i--) {
        struct crate *actor = gCrateList->crates[i];
        u16 id;

        if (actor == NULL)
            continue;
        id = actor->entityIndex;

        for (j = 0; j < links->count; j++) {
            if (id == links->links[j].from) {
                u16 to = links->links[j].to;
                for (k = gCrateList->count - 1; k >= 0; k--) {
                    struct crate *other = gCrateList->crates[k];
                    if (other != NULL && other->entityIndex == to) {
                        actor->above = other;
                        other->below = actor;
                        break;
                    }
                }
                break;
            }
        }
    }
}
