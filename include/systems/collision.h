#ifndef SYSTEMS_COLLISION_H
#define SYSTEMS_COLLISION_H

#include "core/components.h"
#include "core/ecs.h"

void CollisionSystem_Update(SparseSet *positions, SparseSet *velocities, SparseSet *circles, float width, float height,
                            float wall_thickness);

#endif
