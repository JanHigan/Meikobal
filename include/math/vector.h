#ifndef MATH_VECTOR_H
#define MATH_VECTOR_H

#include <stddef.h>

//
// to-do: helper for output vector data to console
//

typedef struct {
    void *data;
    size_t length;
    size_t capacity;
    size_t elem_size;
} Vector;

Vector *Vector_Create(const size_t elem_size);
int Vector_Push(Vector *v, const void *value);
int Vector_SwapRemove(Vector *v, const size_t index);
int Vector_Resize(Vector *v, const size_t new_length);
const void *Vector_Get(const Vector *v, const size_t index);
void *Vector_GetMutable(const Vector *v, const size_t index);
int Vector_Destroy(Vector *v);

#endif
