#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <memory>
#include <unordered_map>

#include "game.h"
#include "Dwarf Engine/utils.h"

// =============== NOTE ===============
// ids 0, 1, and the last one are reserved by engine for entity, renderer and dynlink components respectively
// using those here will fuck up something
// ====================================

// declaring all used component sizes is required for engine to work
void component_declarations();

#define player_i 2
enum SHIP {
    ship_miner,
    ship_combat,
    ship_hauler,
};
enum PLAYER_TASK {
    task_approach,
};
union task_data {
    struct {point target;} approach;
};
typedef struct {
    PLAYER_TASK task;
    task_data data;
} player_task_t;
typedef void(*player_job)(entity_t, void*);
typedef void(*player_task)(entity_t, void*);
typedef struct {
    unsigned id;
    point position;
    entity_t system;
    int money;
    player_job job;
    player_task task;
    SHIP ship;
    entity_t inventory;
} player_c;

#define starsystem_i 3
typedef struct {
    std::vector<entity_t> pois;
} starsystem_c;


enum POI_TYPE {
    poi_mine,
    poi_shop
};
#define poi_i 4
typedef struct {
    POI_TYPE type;
    point position;
    entity_t system;
} poi_c;

#define inventory_i 5
typedef struct {
    float capacity;
    float size;
    int ore;
} inventory_c;


#endif //COMPONENTS_H
