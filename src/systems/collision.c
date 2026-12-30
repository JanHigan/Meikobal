#include "systems/collision.h"

void CollisionSystem_Update(SparseSet *positions, SparseSet *velocities, SparseSet *circles, float width, float height,
                            float wall_thickness) {
    if (!positions || !velocities || !circles) {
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
        Circle *circle = SparseSet_Get(circles, entity);

        if (!position || !velocity || !circle) {
            continue;
        }

        float left = wall_thickness + circle->radius;
        float right = width - wall_thickness - circle->radius;
        float top = wall_thickness + circle->radius;
        float bottom = height - wall_thickness - circle->radius;

        if (position->x < left) {
            position->x = left;
            if (velocity->x < 0.0f)
                velocity->x = -velocity->x;
        }

        if (position->x > right) {
            position->x = right;
            if (velocity->x > 0.0f)
                velocity->x = -velocity->x;
        }

        if (position->y < top) {
            position->y = top;
            if (velocity->y < 0.0f)
                velocity->y = -velocity->y;
        }

        if (position->y > bottom) {
            position->y = bottom;
            if (velocity->y > 0.0f)
                velocity->y = -velocity->y;
        }
    }
}
