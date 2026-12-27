#ifndef CORE_ECS_H
#define CORE_ECS_H

#include "math/vector.h"

typedef struct {
    Vector *dense_entities;
    Vector *dense_components;
    Vector *sparse;

    size_t component_size;
} SparseSet;

SparseSet *SparseSet_Init(size_t component_size);
int SparseSet_Destroy(SparseSet *sparse_set);

#endif
