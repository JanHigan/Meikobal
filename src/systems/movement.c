#include "systems/movement.h"

void MovementSystem_Update(SparseSet *positions, SparseSet *velocities, float delta_time) {
    if (!positions || !velocities || delta_time <= 0.0f) {
        return;
    }

    size_t count = SparseSet_Count(positions);

    for (size_t i = 0; i < count; i++) {
        EntityID entity;

        if (!SparseSet_EntityAt(positions, i, &entity)) {
            continue;
        }

        Position *position = SparseSet_Get(positions, entity);
        Velocity *velocity = SparseSet_Get(velocities, entity);

        if (!position || !velocity) {
            continue;
        }

        position->x += velocity->x * delta_time;
        position->y += velocity->y * delta_time;
    }
}
