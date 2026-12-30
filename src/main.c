#include <SDL3/SDL.h>
#include <stdbool.h>

#include "core/components.h"
#include "core/ecs.h"
#include "core/entity.h"
#include "systems/collision.h"
#include "systems/movement.h"
#include "systems/render.h"

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720
#define WALL_THICKNESS 20.0f

static int CreateBall(EntityManager *entity_manager, SparseSet *positions, SparseSet *velocities, SparseSet *circles,
                      Position position, Velocity velocity, Circle circle) {
    EntityID entity;

    if (!Entity_Create(entity_manager, &entity)) {
        SDL_Log("ERROR: Entity_Create failed");
        return 0;
    }

    SDL_Log("Entity created: index=%u generation=%u", entity.index, entity.generation);

    if (!SparseSet_Add(positions, entity_manager, entity, &position)) {
        SDL_Log("ERROR: Failed to add Position");

        Entity_Destroy(entity_manager, &entity);
        return 0;
    }

    if (!SparseSet_Add(velocities, entity_manager, entity, &velocity)) {
        SDL_Log("ERROR: Failed to add Velocity");

        SparseSet_Remove(positions, entity);
        Entity_Destroy(entity_manager, &entity);
        return 0;
    }

    if (!SparseSet_Add(circles, entity_manager, entity, &circle)) {
        SDL_Log("ERROR: Failed to add Circle");

        SparseSet_Remove(positions, entity);
        SparseSet_Remove(velocities, entity);
        Entity_Destroy(entity_manager, &entity);
        return 0;
    }

    SDL_Log("Ball created successfully");

    return 1;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init error: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    if (!SDL_CreateWindowAndRenderer("Meikobal", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Window creation error: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    EntityManager *entity_manager = EntityManager_Init();

    if (!entity_manager) {
        SDL_Log("EntityManager initialization failed");
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SparseSet *positions = SparseSet_Init(sizeof(Position));
    SparseSet *velocities = SparseSet_Init(sizeof(Velocity));
    SparseSet *circles = SparseSet_Init(sizeof(Circle));

    if (!positions || !velocities || !circles) {
        SDL_Log("SparseSet initialization failed");

        SparseSet_Destroy(positions);
        SparseSet_Destroy(velocities);
        SparseSet_Destroy(circles);

        EntityManager_Destroy(entity_manager);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Create balls

    if (!CreateBall(entity_manager, positions, velocities, circles, (Position){640.0f, 360.0f},
                    (Velocity){250.0f, 150.0f}, (Circle){15.0f})) {
        SDL_Log("Failed to create first ball");
    }

    if (!CreateBall(entity_manager, positions, velocities, circles, (Position){300.0f, 200.0f},
                    (Velocity){-180.0f, 220.0f}, (Circle){20.0f})) {
        SDL_Log("Failed to create second ball");
    }

    if (!CreateBall(entity_manager, positions, velocities, circles, (Position){900.0f, 500.0f},
                    (Velocity){200.0f, -250.0f}, (Circle){12.0f})) {
        SDL_Log("Failed to create third ball");
    }

    // Walls

    SDL_FRect left_wall = {.x = 0.0f, .y = 0.0f, .w = WALL_THICKNESS, .h = WINDOW_HEIGHT};

    SDL_FRect right_wall = {.x = WINDOW_WIDTH - WALL_THICKNESS, .y = 0.0f, .w = WALL_THICKNESS, .h = WINDOW_HEIGHT};

    SDL_FRect top_wall = {.x = 0.0f, .y = 0.0f, .w = WINDOW_WIDTH, .h = WALL_THICKNESS};

    SDL_FRect bottom_wall = {.x = 0.0f, .y = WINDOW_HEIGHT - WALL_THICKNESS, .w = WINDOW_WIDTH, .h = WALL_THICKNESS};

    // Game loop

    bool running = true;
    SDL_Event event;

    Uint64 last_time = SDL_GetPerformanceCounter();
    double frequency = (double)SDL_GetPerformanceFrequency();

    while (running) {
        Uint64 current_time = SDL_GetPerformanceCounter();

        float delta_time = (float)((double)(current_time - last_time) / frequency);

        last_time = current_time;

        if (delta_time > 0.05f) {
            delta_time = 0.05f;
        }

        // Events

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        // Update

        MovementSystem_Update(positions, velocities, delta_time);

        CollisionSystem_Update(positions, velocities, circles, WINDOW_WIDTH, WINDOW_HEIGHT, WALL_THICKNESS);

        // Render

        SDL_SetRenderDrawColor(renderer, 255, 203, 219, 255);

        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);

        SDL_RenderFillRect(renderer, &left_wall);
        SDL_RenderFillRect(renderer, &right_wall);
        SDL_RenderFillRect(renderer, &top_wall);
        SDL_RenderFillRect(renderer, &bottom_wall);

        RenderSystem_Update(renderer, positions, circles);

        SDL_RenderPresent(renderer);
    }

    // Cleanup

    SparseSet_Destroy(positions);
    SparseSet_Destroy(velocities);
    SparseSet_Destroy(circles);

    EntityManager_Destroy(entity_manager);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
