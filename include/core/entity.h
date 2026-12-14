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
    EntityID *entity_id;
    int alive;
} EntitySlot;

typedef EntityID Entity;

EntityManager *EntityManager_Init();
int EntityManager_Destroy(EntityManager *entity_manager);

EntityID *Entity_Create(EntityManager *entity_manager);
int Entity_Destroy(EntityManager *entity_manager, EntityID *entity_id);

#endif
