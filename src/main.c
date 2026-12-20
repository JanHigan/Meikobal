#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdio.h>

#include "core/entity.h"
#include "math/vector.h"

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init error: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!SDL_CreateWindowAndRenderer("Meikobal", 1280, 720, 0, &window, &renderer)) {
        SDL_Log("SDL_CreateWindowAndRenderer error: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    EntityManager *entity_manager = EntityManager_Init();
    if (!entity_manager)
        return 1;

    EntityID entity1;
    EntityID entity2;
    EntityID entity3;
    EntityID entity4;
    int entity_create_result1 = Entity_Create(entity_manager, &entity1);
    printf("entity_create_result1: %i\n", entity_create_result1);
    int entity_create_result2 = Entity_Create(entity_manager, &entity2);
    printf("entity_create_result2: %i\n", entity_create_result2);
    int entity_create_result3 = Entity_Create(entity_manager, &entity3);
    printf("entity_create_result3: %i\n", entity_create_result3);
    int entity_create_result4 = Entity_Create(entity_manager, &entity4);
    printf("entity_create_result4: %i\n", entity_create_result4);

    EntitySlot *entity_slot1 = (EntitySlot *)Vector_Get(entity_manager->slots, 0);
    printf("entity_id: %i\n", entity_slot1->entity_id.index);
    EntitySlot *entity_slot4 = (EntitySlot *)Vector_Get(entity_manager->slots, 3);
    printf("entity_id: %i\n", entity_slot4->entity_id.index);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 203, 219, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    EntityManager_Destroy(entity_manager);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
