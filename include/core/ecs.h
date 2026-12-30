#ifndef CORE_ECS_H
#define CORE_ECS_H

#include "core/entity.h"
#include "math/vector.h"

typedef struct {
    Vector *dense_entities;
    Vector *dense_components;
    Vector *sparse;

    size_t component_size;
} SparseSet;

SparseSet *SparseSet_Init(size_t component_size);
int SparseSet_Destroy(SparseSet *sparse_set);

int SparseSet_Add(SparseSet *sparse_set, EntityManager *entity_manager, EntityID entity_id, const void *component);
int SparseSet_Remove(SparseSet *set, EntityID entity);
int SparseSet_Has(const SparseSet *sparse_set, EntityID entity_id);
void *SparseSet_Get(SparseSet *sparse_set, EntityID entity);

size_t SparseSet_Count(const SparseSet *sparse_set);

int SparseSet_EntityAt(const SparseSet *sparse_set, size_t index, EntityID *out_entity);

#endif
