#include "systems/render.h"

static void RenderCircle(SDL_Renderer *renderer, float center_x, float center_y, float radius) {
    for (int y = -(int)radius; y <= (int)radius; y++) {
        for (int x = -(int)radius; x <= (int)radius; x++) {
            if (x * x + y * y <= radius * radius) {
                SDL_RenderPoint(renderer, center_x + x, center_y + y);
            }
        }
    }
}

void RenderSystem_Update(SDL_Renderer *renderer, SparseSet *positions, SparseSet *circles) {
    if (!renderer || !positions || !circles) {
        return;
    }

    size_t count = SparseSet_Count(positions);

    for (size_t i = 0; i < count; i++) {
        EntityID entity;

        if (!SparseSet_EntityAt(positions, i, &entity)) {
            continue;
        }

        Position *position = SparseSet_Get(positions, entity);
        Circle *circle = SparseSet_Get(circles, entity);

        if (!position || !circle) {
            continue;
        }

        RenderCircle(renderer, position->x, position->y, circle->radius);
    }
}
