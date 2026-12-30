#ifndef SYSTEMS_RENDER_H
#define SYSTEMS_RENDER_H

#include <SDL3/SDL.h>

#include "core/components.h"
#include "core/ecs.h"

void RenderSystem_Update(SDL_Renderer *renderer, SparseSet *positions, SparseSet *circles);

#endif
