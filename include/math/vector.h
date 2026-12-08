#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

#include <stddef.h>

typedef struct {
    void *data;
    size_t length;
    size_t capacity;
    size_t elem_size;
} Vector;

Vector *Vector_Create(const size_t elem_size);
int Vector_Push(Vector *v, const void *value);
int Vector_SwapRemove(Vector *v, const size_t index);
const void *Vector_Get(const Vector *v, const size_t index);
int Vector_Destroy(Vector *v);

#endif
