#ifndef SYSTEMS_MOVEMENT_H
#define SYSTEMS_MOVEMENT_H

#include "core/components.h"
#include "core/ecs.h"

void MovementSystem_Update(SparseSet *positions, SparseSet *velocities, float delta_time);

#endif
