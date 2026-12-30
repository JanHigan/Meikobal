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
    if (!entity_manager->slots) {
        free(entity_manager);
        return NULL;
    }

    entity_manager->free_indices = Vector_Create(sizeof(uint32_t));
    if (!entity_manager->free_indices) {
        Vector_Destroy(entity_manager->slots);
        free(entity_manager);
        return NULL;
    }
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
        return 0;

    if (entity_manager->free_indices->length > 0) {
        size_t last = entity_manager->free_indices->length - 1;

        const uint32_t *entity_index = Vector_Get(entity_manager->free_indices, last);

        if (!entity_index)
            return 0;

        uint32_t index = *entity_index;

        EntitySlot *entity_slot = Vector_GetMutable(entity_manager->slots, index);

        if (!entity_slot)
            return 0;

        out->index = index;
        out->generation = entity_slot->generation;

        entity_slot->alive = 1;

        Vector_SwapRemove(entity_manager->free_indices, last);

        return 1;
    }

    if (entity_manager->slots->length >= UINT32_MAX)
        return 0;

    EntitySlot new_entity_slot = {.generation = 0, .alive = 1};

    uint32_t index = (uint32_t)entity_manager->slots->length;

    if (!Vector_Push(entity_manager->slots, &new_entity_slot))
        return 0;

    out->index = index;
    out->generation = 0;

    return 1;
}

int Entity_Destroy(EntityManager *entity_manager, EntityID *entity_id) {
    if (!entity_manager || !entity_id)
        return 0;

    if (entity_id->index >= entity_manager->slots->length)
        return 0;

    EntitySlot *entity_slot = Vector_GetMutable(entity_manager->slots, entity_id->index);

    if (!entity_slot || !entity_slot->alive || entity_slot->generation != entity_id->generation)
        return 0;

    if (!Vector_Push(entity_manager->free_indices, &entity_id->index))
        return 0;

    entity_slot->alive = 0;
    entity_slot->generation++;
    return 1;
}

int Entity_IsValid(const EntityManager *entity_manager, EntityID entity_id) {
    if (!entity_manager)
        return 0;

    if (entity_id.index >= entity_manager->slots->length)
        return 0;

    EntitySlot *entity_slot = (EntitySlot *)Vector_Get(entity_manager->slots, entity_id.index);

    if (!entity_slot)
        return 0;

    if (!entity_slot->alive || entity_id.generation != entity_slot->generation)
        return 0;
    return 1;
}
