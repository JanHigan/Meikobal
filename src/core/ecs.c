#include "core/ecs.h"
#include "core/entity.h"
#include "math/vector.h"
#include <stdint.h>
#include <stdlib.h>

SparseSet *SparseSet_Init(size_t component_size) {
    if (component_size == 0)
        return NULL;

    SparseSet *sparse_set = malloc(sizeof(SparseSet));
    if (!sparse_set)
        return NULL;

    sparse_set->component_size = component_size;

    sparse_set->dense_entities = Vector_Create(sizeof(EntityID));
    sparse_set->dense_components = Vector_Create(sparse_set->component_size);
    sparse_set->sparse = Vector_Create(sizeof(uint32_t));

    if (!sparse_set->dense_entities || !sparse_set->dense_components || !sparse_set->sparse) {
        Vector_Destroy(sparse_set->sparse);
        Vector_Destroy(sparse_set->dense_components);
        Vector_Destroy(sparse_set->dense_entities);
        free(sparse_set);
        return NULL;
    }
    return sparse_set;
}

int SparseSet_Destroy(SparseSet *sparse_set) {
    if (!sparse_set)
        return 0;

    Vector_Destroy(sparse_set->sparse);
    Vector_Destroy(sparse_set->dense_components);
    Vector_Destroy(sparse_set->dense_entities);
    free(sparse_set);
    return 1;
}
