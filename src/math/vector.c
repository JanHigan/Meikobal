#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "math/vector.h"

Vector *Vector_Create(const size_t elem_size) {
    if (elem_size == 0)
        return NULL;

    Vector *vector = malloc(sizeof(Vector));
    if (!vector)
        return NULL;

    vector->data = NULL;
    vector->length = 0;
    vector->capacity = 0;
    vector->elem_size = elem_size;
    return vector;
}

int Vector_Push(Vector *v, const void *value) {
    if (!v || !value)
        return 0;

    if (v->length >= v->capacity) {
        if (v->capacity > SIZE_MAX / 2)
            return 0;

        size_t tmp_capacity = v->capacity == 0 ? 4 : v->capacity * 2;
        if (tmp_capacity > SIZE_MAX / v->elem_size)
            return 0;

        void *tmp = malloc(tmp_capacity * v->elem_size);
        if (!tmp)
            return 0;

        if (v->data) {
            memcpy(tmp, v->data, v->length * v->elem_size);
        }

        memcpy((unsigned char *)tmp + v->length * v->elem_size, value, v->elem_size);
        free(v->data);

        v->data = tmp;
        v->capacity = tmp_capacity;
    } else {
        memcpy((unsigned char *)v->data + v->length * v->elem_size, value, v->elem_size);
    }
    v->length += 1;
    return 1;
}

int Vector_SwapRemove(Vector *v, const size_t index) {
    if (!v || !v->data || index >= v->length)
        return 0;

    void *pop_index_address = (void *)((unsigned char *)v->data + index * v->elem_size);
    memset(pop_index_address, 0, v->elem_size);

    if (index < v->length - 1) {
        void *last_index_address = (void *)((unsigned char *)v->data + (v->length - 1) * v->elem_size);
        memcpy(pop_index_address, last_index_address, v->elem_size);
        memset(last_index_address, 0, v->elem_size);
    }

    v->length -= 1;
    return 1;
}

int Vector_Resize(Vector *v, const size_t new_length) {
    if (!v)
        return 0;

    if (new_length == v->length)
        return 1;

    if (new_length > v->capacity) {
        if (new_length > SIZE_MAX / 2)
            return 0;

        size_t tmp_capacity = new_length * 2;
        if (tmp_capacity > SIZE_MAX / v->elem_size)
            return 0;

        void *tmp = malloc(tmp_capacity * v->elem_size);
        if (!tmp)
            return 0;

        if (v->length > 0)
            memcpy(tmp, v->data, v->length * v->elem_size);
        free(v->data);

        v->data = tmp;
        v->capacity = tmp_capacity;
    }

    if (new_length > v->length) {
        memset((unsigned char *)v->data + v->length * v->elem_size, 0, (new_length - v->length) * v->elem_size);
    }
    v->length = new_length;
    return 1;
}

const void *Vector_Get(const Vector *v, const size_t index) {
    if (!v || !v->data || index >= v->length || index < 0)
        return NULL;

    return (const unsigned char *)v->data + index * v->elem_size;
}

void *Vector_GetMutable(const Vector *v, const size_t index) {
    if (!v || !v->data || index >= v->length || index < 0)
        return NULL;

    return (unsigned char *)v->data + index * v->elem_size;
}

int Vector_Destroy(Vector *v) {
    if (!v)
        return 0;

    free(v->data);
    v->data = NULL;
    free(v);
    v = NULL;
    return 1;
}
