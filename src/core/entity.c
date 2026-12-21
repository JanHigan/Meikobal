#include "core/entity.h"
#include "math/vector.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

EntityManager *EntityManager_Init() {
    EntityManager *entity_manager = malloc(sizeof(EntityManager));
    if (!entity_manager)
        return NULL;

    entity_manager->slots = Vector_Create(sizeof(EntitySlot));
    if (!entity_manager->slots)
        return NULL;
    entity_manager->free_indices = Vector_Create(sizeof(EntitySlot));
    if (!entity_manager->free_indices)
        return NULL;
    return entity_manager;
}

int EntityManager_Destroy(EntityManager *entity_manager) {
    if (!entity_manager)
        return 0;

    Vector_Destroy(entity_manager->slots);
    Vector_Destroy(entity_manager->free_indices);
    free(entity_manager);
    return 1;
}

int Entity_Create(EntityManager *entity_manager, EntityID *out) {
    if (!entity_manager || !out)
        return 1;

    if (entity_manager->free_indices->length > 0) {
        size_t last_index = entity_manager->free_indices->length - 1;
        EntitySlot *last_slot = (EntitySlot *)Vector_Get(entity_manager->free_indices, last_index);
        out->index = last_slot->entity_id.index;
        out->generation = last_slot->entity_id.generation + 1;
        Vector_SwapRemove(entity_manager->free_indices, last_index);
    } else if (entity_manager->slots->length == 0) {
        out->index = 0;
        out->generation = 0;
    } else {
        EntitySlot *last_slot = (EntitySlot *)Vector_Get(entity_manager->slots, entity_manager->slots->length - 1);
        out->index = last_slot->entity_id.index + 1;
        out->generation = 0;
    }

    EntitySlot new_entity_slot = {.entity_id = *out, .alive = 1};

    if (!Vector_Push(entity_manager->slots, &new_entity_slot))
        return 2;
    return 0;
}

int Entity_Destroy(EntityManager *entity_manager, EntityID *entity_id) {
    if (!entity_manager || !entity_id)
        return 0;

    for (size_t i = 0; i < entity_manager->slots->length; i++) {
        EntitySlot *entity_slot = (EntitySlot *)Vector_Get(entity_manager->slots, i);
        if (!entity_slot)
            continue;

        if (entity_slot->entity_id.index == entity_id->index &&
            entity_slot->entity_id.generation == entity_id->generation) {
            EntitySlot new_free_slot = (EntitySlot){0};
            new_free_slot.entity_id = entity_slot->entity_id;
            Vector_SwapRemove(entity_manager->slots, i);
            Vector_Push(entity_manager->free_indices, &new_free_slot);
            return 1;
        }
    }
    return 0;
}
