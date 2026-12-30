cmake_minimum_required(VERSION 3.25)
project(
    Meikobal
    LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 CONFIG REQUIRED)

# Game
add_executable(
    ${PROJECT_NAME}
    src/main.c
    src/math/vector.c
    src/core/entity.c
    src/core/ecs.c
    src/systems/movement.c
    src/systems/collision.c
    src/systems/render.c
)
target_link_libraries(
    ${PROJECT_NAME} PRIVATE
    SDL3::SDL3
)
target_include_directories(
    ${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
