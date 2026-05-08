# Dwarf-engine

Dwarf Engine is a C++23 game engine for creating ASCII/tile-based applications and games. It uses SDL3 for rendering and is an implementation of Entity Component System (ECS) architecture.

The idea was to use object oriented approach in the internal implementation of engine, but expose a nearly-procedural, C-like API, with only ocassional objective syntax for the end user

## Features

*   **Entity-Component-System (ECS):** A data-oriented design that separates data (components) from logic (systems) for flexible and efficient game development.
*   **ASCII/Tileset Rendering:** Uses a single `tileset.bmp` file to render text, characters, and UI elements with full color control.
*   **Window and UI System:** A simple API for creating and managing windows, text labels, and buttons. Windows can be layered and ordered.
*   **Efficient Data Structures:** Own, low level flat ordered map as well as ring buffer implementatios allow fast and simple data manipulation.
*   **Builtin performance gauge:** Default engine window displays runtime parameters such as frame and tick counters, and CPU usage.

## Core Concepts (and usage)

The original flow control idea:
1.  Initialize internals
2.  Declare components and systems to the engine
3.  Prepare UI elements
4.  Prepare Entities
5.  Start simulation

After that the control of the program is given to the engine and thus to the entities and their systems

### Entities
Entity is represented by unique ID - a single number. The engine allows binding components (data) and systems (behaviours) to entities

```cpp
#include "Dwarf Engine/DwarfEngine.h"

// Create a new entity
entity_t my_entity = create_entity();

// Destroy an entity and free its ID
destroy_entity(my_entity);
```

### Components
Components are C structs that hold data. You must declare all components and their sizes before use.

**1. Declare Component ID and Struct (`components.h`)**
Component IDs are used to access component data. IDs 0 and 1 are reserved.
IDs from 2 to 62 are allowed. 
```cpp
// components.h
#define player_i 2 // Unique ID for the player component

typedef struct {
    unsigned id;
    point position;
    int money;
} player_c;
```

**2. Register Component with the Engine (`components.cpp`)**
The engine needs to know the size of each component struct to manage memory.

```cpp
// components.cpp
#include "components.h"

void component_declarations() {
    Engine &e = Engine::GetEngine();
    e.declare_component(player_i, sizeof(player_c));
}
```

**3. Add Components to an Entity**
Use `add_component` to attach a component to an entity and get a pointer to its data.

```cpp
auto player_data = (player_c*)add_component(my_entity, player_i);
player_data->position = {10, 10};
player_data->money = 100;
```

### Systems
Systems contain the logic that operates on entities with specific components. A system is a function that takes an `entity_t` and a `void*` pointer to the component data it's associated with.

**1. Define a System Function (`game.cpp`)**
This system targets entities that have a `player_c` component.

```cpp
// game.cpp
void player_s(entity_t e, void *arg) {
    // Unpack the component data from the argument
    player_c* player = (player_c*) arg;

    // A system can require other components to exist on the entity
    renderer_c* renderer = (renderer_c*)require_component(e, renderer_i);
    if (renderer == null) return; // a system is not called if requirement is not met

    // System logic...
    player->position.x += 1;
    renderer->position = player->position;
}
```

**2. Bind the System (`main.cpp`)**
Bind the system function to its primary component. You can also specify a signature of other required components.

```cpp
// Bind player_s to run on all entities with player_c (player_i)
// and require them to also have a renderer_c (renderer_i)
bind_system(player_s, player_i, (1 << renderer_i));
```

### Limitations (and how to pass them)

Rather staightforward implementation of ECS leads to limited amount of available "fast" unique components.
To bypass it one can create a component that uses less efficient, but unlimited in size data structure, like linked list, to store unlimited amount of components.
While, if frequently accessed, this defeats the purpose of data-oriented design that ECS represents, it can be used in rarerly used secondary components that are accessed every once in a while.

This way the concept of dynamic link (dynlink) components was born. They are used just as any other component, they are simply much slower, and so user is discouraged to use them for frequently accessed data, like components that are a primary for a system.

Dynlink components are created the same as normal ones, their structs and convention are the same. The only difference is that dynlink components have to be assigned ID 64+ and are declared to engine and accessed from entity using special functions.

```cpp
// utils.h
void declare_dynlink_component(unsigned component_id, size_t size);
void* add_dynlink_component(entity_t e, unsigned component_id);
void remove_dynlink_component(entity_t e, unsigned component_id);
void* get_dynlink_component(entity_t e, unsigned component_id);
```
*Note: This idea could be expanded to systems, but doing a search every frame to get the system data is too inefficient to consider as a native part of engine*
*Thus, it's preffered for a system to require many components, rather than for a component to be used as primary by many systems*

### Convention
Supplied macros follow convention:
*  [name]_i - component id
*  [name]_c - component data struct
*  [name]_s - component's primary system

That makes populating initial scene much more meaningful and easy to read and follow 

## Getting Started

### Config
Window size, tileset dimensions and few other constants can be configured in `defs.h` file
*Make sure you have your tileset in the same directory as executable before launch*

### Prerequisites
*   A C++23 compatible compiler (e.g., GCC, Clang)
*   CMake (version 3.31+)
*   SDL3 library (`SDL3.so`)


### Building
1.  Place the `SDL3.so` shared library file in a location your linker can find it.
2.  Clone the repository:
    ```sh
    git clone https://github.com/windgun1one1/Dwarf-engine.git
    cd Dwarf-engine
    ```
3.  Generate the build files with CMake:
    ```sh
    cmake .
    ```
4.  Compile the project:
    ```sh
    make
    ```
5.  Run the executable:
    ```sh
    ./game
    ```

## Example Usage

The following example from `main.cpp` demonstrates setting up the engine, creating entities, and running the game loop.

```cpp
#include "Dwarf Engine/DwarfEngine.h"
#include "game.h" // For system definitions
#include "components.h" // For component definitions

int main(int argc, char** argv) {
    // 1. Initialize the engine and load resources
    dwarf_init();
    component_declarations(); // Register user-defined components

    // 2. Create a window for rendering
    // rect: {x, y, width, height} in tile coordinates
    // order: rendering order (higher is drawn on top)
    window_t game_window = create_window({0, 0, 80, 45}, 1);

    // 3. Bind systems to components
    // This system will run for every entity with a 'player' component
    // and also requires a 'renderer' component.
    bind_system(player_s, player_i, (1 << renderer_i));

    // 4. Create an entity and add components
    entity_t player_entity = create_entity();

    // Add a renderer component to draw the entity
    add_renderer(player_entity, game_window, {5, 5}, { .code = '@', .color = white, .backcolor = black });

    // Add a player component with initial data
    auto player = (player_c*)add_component(player_entity, player_i);
    player->position = {5, 5};
    player->money = 1000;

    // 5. Start the main game loop
    dwarf_start();

    // 6. Cleanup
    dwarf_exit();
    return 0;
}
