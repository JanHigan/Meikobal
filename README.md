# Meikobal

A small 2D game project written in C using SDL3.

Meikobal is an experimental project focused on learning game development, Entity Component System (ECS) architecture, and low-level programming in C.

## Features

- 2D rendering using SDL3.
- Custom Entity Component System (ECS).
- Entity management with generation-based IDs.
- Sparse Set component storage.
- Dynamic arrays for internal data storage.
- Multiple independently moving balls.
- Collision detection between balls and arena walls.
- Delta time-based movement.
- Modular game systems.

## Technologies

- **Language:** C17
- **Graphics:** SDL3
- **Build system:** CMake
- **Build generator:** Ninja Multi-Config
- **Package manager:** vcpkg
- **Compiler:** MSVC

## Architecture

Meikobal uses a custom Entity Component System architecture.

### Entity

An entity is identified by an `EntityID` consisting of:

- `index` — position in the entity storage.
- `generation` — version of the entity slot.

Generation counters prevent stale entity IDs from becoming valid when an entity slot is reused.

### Components

Components contain data without implementing game logic.

Currently implemented components:

| Component | Description           |
| --------- | --------------------- |
| Position  | Object coordinates    |
| Velocity  | Object movement speed |
| Circle    | Circle radius         |
| Wall      | Wall dimensions       |

### Sparse Set

Components are stored in separate Sparse Sets.

Each Sparse Set contains:

- `dense_entities` — entity IDs with the component.
- `dense_components` — component data.
- `sparse` — mapping from entity indices to dense indices.

The sparse array stores `dense_index + 1`, reserving zero to represent the absence of a component.

This allows efficient component lookup and removal.

### Systems

Systems operate on entities that contain the required components.

| System          | Responsibility                                                   |
| --------------- | ---------------------------------------------------------------- |
| MovementSystem  | Updates object positions using velocity and delta time           |
| CollisionSystem | Handles collisions between circular objects and arena boundaries |
| RenderSystem    | Renders circular objects                                         |

Systems iterate over component storage instead of requiring individual entity IDs.

## Building

### Requirements

Make sure the following tools are installed:

- MSVC (Visual Studio C++ Build Tools)
- CMake 3.25 or newer
- Ninja Multi-Config
- vcpkg
- SDL3

### Build

```bash
cmake --workflow build
```

## Run

The executable is generated in the build directory.

The exact location depends on the selected CMake configuration.
