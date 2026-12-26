#ifndef CORE_ENTITY_H
#define CORE_ENTITY_H

#include "math/vector.h"
#include <stdint.h>

typedef struct {
    Vector *slots;
    Vector *free_indices;
} EntityManager;

typedef struct {
    uint32_t index;
    uint32_t generation;
} EntityID;

typedef struct {
    uint32_t generation;
    int alive;
} EntitySlot;

EntityManager *EntityManager_Init();
int EntityManager_Destroy(EntityManager *entity_manager);

/*
 * Returns:
 * - 0 - Success
 * - 1 - Invalid entity_manager
 * - 2 - Error while allocate memory
 */
int Entity_Create(EntityManager *entity_manager, EntityID *out);
int Entity_Destroy(EntityManager *entity_manager, EntityID *entity_id);
int Entity_IsValid(const EntityManager *entity_manager, EntityID *entity_id);

#endif
