#include "core/ecs.h"
#include "core/entity.h"
#include "math/vector.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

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

int SparseSet_Has(const SparseSet *sparse_set, EntityID entity) {
    if (!sparse_set || !sparse_set->sparse || !sparse_set->dense_entities || !sparse_set->dense_components)
        return 0;

    if (entity.index >= sparse_set->sparse->length)
        return 0;

    const uint32_t *encoded_index = Vector_Get(sparse_set->sparse, entity.index);

    if (!encoded_index || *encoded_index == 0)
        return 0;

    uint32_t dense_index = *encoded_index - 1;

    if (dense_index >= sparse_set->dense_entities->length || dense_index >= sparse_set->dense_components->length)
        return 0;

    const EntityID *dense_entity = Vector_Get(sparse_set->dense_entities, dense_index);

    return dense_entity && dense_entity->index == entity.index && dense_entity->generation == entity.generation;
}

void *SparseSet_Get(SparseSet *sparse_set, EntityID entity) {
    if (!sparse_set)
        return NULL;

    if (!SparseSet_Has(sparse_set, entity))
        return NULL;

    const uint32_t *encoded_index = Vector_Get(sparse_set->sparse, entity.index);

    if (!encoded_index || *encoded_index == 0)
        return NULL;

    uint32_t dense_index = *encoded_index - 1;

    return Vector_GetMutable(sparse_set->dense_components, dense_index);
}

int SparseSet_Add(SparseSet *set, EntityManager *manager, EntityID entity, const void *component) {
    if (!set || !manager || !component)
        return 0;

    if (!Entity_IsValid(manager, entity))
        return 0;

    if (SparseSet_Has(set, entity))
        return 0;

    if ((size_t)entity.index >= set->sparse->length) {
        size_t new_length = (size_t)entity.index + 1;

        if (!Vector_Resize(set->sparse, new_length))
            return 0;
    }

    size_t dense_index = set->dense_entities->length;

    if (dense_index >= UINT32_MAX)
        return 0;

    if (!Vector_Push(set->dense_entities, &entity))
        return 0;

    if (!Vector_Push(set->dense_components, component)) {
        set->dense_entities->length--;
        return 0;
    }

    uint32_t *sparse_index = Vector_GetMutable(set->sparse, entity.index);

    if (!sparse_index) {
        set->dense_entities->length--;
        set->dense_components->length--;
        return 0;
    }

    *sparse_index = (uint32_t)dense_index + 1;

    return 1;
}

int SparseSet_Remove(SparseSet *set, EntityID entity) {
    if (!set)
        return 0;

    if (!SparseSet_Has(set, entity))
        return 0;

    const uint32_t *encoded_index = Vector_Get(set->sparse, entity.index);

    size_t dense_index = (size_t)(*encoded_index - 1);

    size_t last_index = set->dense_entities->length - 1;

    if (dense_index != last_index) {
        const EntityID *last_entity = Vector_Get(set->dense_entities, last_index);

        EntityID moved_entity = *last_entity;

        const void *last_component = Vector_Get(set->dense_components, last_index);

        EntityID *target_entity = Vector_GetMutable(set->dense_entities, dense_index);

        memcpy(target_entity, &moved_entity, sizeof(EntityID));

        void *target_component = Vector_GetMutable(set->dense_components, dense_index);

        memcpy(target_component, last_component, set->component_size);

        uint32_t *moved_sparse = Vector_GetMutable(set->sparse, moved_entity.index);

        *moved_sparse = (uint32_t)dense_index + 1;
    }

    uint32_t *removed_sparse = Vector_GetMutable(set->sparse, entity.index);

    *removed_sparse = 0;

    set->dense_entities->length--;
    set->dense_components->length--;

    return 1;
}

size_t SparseSet_Count(const SparseSet *sparse_set) {
    if (!sparse_set || !sparse_set->dense_entities) {
        return 0;
    }

    return sparse_set->dense_entities->length;
}

int SparseSet_EntityAt(const SparseSet *sparse_set, size_t index, EntityID *out_entity) {
    if (!sparse_set || !out_entity) {
        return 0;
    }

    if (index >= sparse_set->dense_entities->length) {
        return 0;
    }

    const EntityID *entity = Vector_Get(sparse_set->dense_entities, index);

    if (!entity) {
        return 0;
    }

    *out_entity = *entity;
    return 1;
}
