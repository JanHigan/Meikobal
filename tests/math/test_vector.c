#include <stdint.h>
#include <unity.h>

#include "math/vector.h"
#include "unity_internals.h"

void setUp() {}
void tearDown() {}

void test_create_and_destroy(void) {
    TEST_ASSERT(Vector_Create(0) == NULL);

    Vector *v = Vector_Create(sizeof(uint64_t));
    TEST_ASSERT(v != NULL);
    TEST_ASSERT(v->length == 0);
    TEST_ASSERT(v->capacity == 0);
    TEST_ASSERT(v->elem_size == sizeof(uint64_t));

    TEST_ASSERT(Vector_Destroy(v) == 1);
    TEST_ASSERT(Vector_Destroy(NULL) == 0);
}

void test_push_and_get(void) {
    Vector *v = Vector_Create(sizeof(uint64_t));
    TEST_ASSERT(v != NULL);

    uint64_t values[48];

    for (int i = 0; i < 48; i++) {
        values[i] = 1000 + (9 * i);
    }

    for (int i = 0; i < 48; i++) {
        TEST_ASSERT(Vector_Push(v, &values[i]));
    }

    TEST_ASSERT(v->length == 48);
    TEST_ASSERT(v->capacity == 64);

    TEST_ASSERT(Vector_Get(v, 0) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 0) == 1000);
    TEST_ASSERT(Vector_Get(v, 9) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 9) == 1081);
    TEST_ASSERT(Vector_Get(v, 27) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 27) == 1243);
    TEST_ASSERT(Vector_Get(v, 47) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 47) == 1423);
    TEST_ASSERT(Vector_Get(v, 48) == NULL);

    TEST_ASSERT(Vector_Destroy(v) == 1);
}

void test_push_swapremove_and_get(void) {
    Vector *v = Vector_Create(sizeof(uint64_t));
    TEST_ASSERT(v != NULL);

    uint64_t values[96];

    for (int i = 0, j = 1; i < 96; i++, j += 4) {
        values[i] = i * j;
    }

    for (int i = 0; i < 96; i++) {
        TEST_ASSERT(Vector_Push(v, &values[i]));
    }

    TEST_ASSERT(v->length == 96);
    TEST_ASSERT(v->capacity == 128);

    TEST_ASSERT(Vector_Get(v, 0) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 0) == 0);
    TEST_ASSERT(Vector_Get(v, 8) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 8) == 264);
    TEST_ASSERT(Vector_Get(v, 72) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 72) == 20808);
    TEST_ASSERT(Vector_Get(v, 95) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 95) == 36195);

    TEST_ASSERT(Vector_SwapRemove(v, 8));
    TEST_ASSERT(Vector_SwapRemove(v, 72));

    TEST_ASSERT(v->length == 94);

    TEST_ASSERT(Vector_Get(v, 8) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 8) == 36195);
    TEST_ASSERT(Vector_Get(v, 72) != NULL);
    TEST_ASSERT(*(uint64_t *)Vector_Get(v, 72) == 35438);
    TEST_ASSERT(Vector_Get(v, 94) == NULL);

    TEST_ASSERT(Vector_Destroy(v) == 1);
}

void test_push_and_get_mutable(void) {
    Vector *v = Vector_Create(sizeof(uint32_t));
    TEST_ASSERT(v != NULL);

    uint32_t values[5] = {3, 6, 9, 12, 15};

    for (int i = 0; i < 5; i++)
        Vector_Push(v, &values[i]);

    TEST_ASSERT(*(uint32_t *)Vector_Get(v, 3) == 12);

    uint32_t *v3 = Vector_GetMutable(v, 3);
    TEST_ASSERT(v3 != NULL);

    uint32_t test_value = 378;
    *v3 = test_value;

    TEST_ASSERT(*(uint32_t *)Vector_Get(v, 3) == test_value);

    TEST_ASSERT(Vector_Destroy(v) == 1);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_create_and_destroy);
    RUN_TEST(test_push_and_get);
    RUN_TEST(test_push_swapremove_and_get);
    RUN_TEST(test_push_and_get_mutable);
    return UNITY_END();
}
