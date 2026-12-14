#include "core/entity.h"
#include "math/vector.h"

#include <stdint.h>
#include <stdlib.h>

EntityManager *EntityManager_Init() {
    EntityManager *entity_manager = malloc(sizeof(EntityManager));
    if (!entity_manager)
        return NULL;

    entity_manager->slots = Vector_Create(sizeof(EntitySlot));
    if (!entity_manager->slots)
        return NULL;
    entity_manager->free_indices = Vector_Create(sizeof(uint32_t));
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

EntityID *Entity_Create(EntityManager *entity_manager) {
    if (!entity_manager)
        return NULL;

    // if (entity_manager->free_indices->length > 0)
    // to-do

    EntityID *new_entity_id = malloc(sizeof(EntityID));
    if (!new_entity_id)
        return NULL;

    EntitySlot *entity_slot = (EntitySlot *)Vector_Get(entity_manager->slots, entity_manager->slots->length - 1);

    if (!entity_slot) {
        new_entity_id->index = 0;
        new_entity_id->generation = 0;

        EntitySlot new_entity_slot = {0};
        new_entity_slot.entity_id = new_entity_id;
        new_entity_slot.alive = 1;
        Vector_Push(entity_manager->slots, &new_entity_slot);
        return NULL;
    }

    new_entity_id->index = entity_slot->entity_id->index + 1;
    new_entity_id->generation = 0;

    EntitySlot new_entity_slot = {0};
    new_entity_slot.entity_id = new_entity_id;
    new_entity_slot.alive = 1;
    Vector_Push(entity_manager->slots, &new_entity_slot);
    return NULL;
}
