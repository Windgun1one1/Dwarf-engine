#include "game.h"

#include <float.h>

#define unpack(name) name##_c* name = (name##_c*) arg
#define require(name) name##_c* name = (name##_c*)require_component(e, name##_i);\
    if (name == null) {printf("|---entity %u\n| required component " " name " "doesn't exist\n|---", e); return;}
\
#define using(name) ((name##_c*)require_component(e, name##_i))

#define window_bounds(name) SDL_Rect name = get_window(renderer->window_id)->getBounds()
#define load_component(entity, name) ((name##_c*)get_component(entity, name##_i))

void player_s(entity_t e, void *arg) {
    unpack(player);
    require(renderer);
    window_bounds(bounds);

    // acquire job if jobless
    if (player->job == null) player->job = player_find_job(e, arg);

    // execute whatever job player have
    player->job(e, arg);

    // update renderer
    renderer->position = player->position;
}

player_job player_find_job(entity_t e, void *arg) {
    unpack(player);
    return player_job_mine;
}

void player_job_mine(entity_t e, void* arg) {
    unpack(player);
    starsystem_c* starsystem = (starsystem_c*)get_component(player->system, starsystem_i);

    entity_t closest_mine = -1;
    float closest_dist = FLT_MAX;
    for (auto p : starsystem->pois) {
        poi_c *poi = (poi_c*)get_component(p, poi_i);
        if (poi->type == poi_mine) {
            float dist = distance(player->position, poi->position);
            if (dist < closest_dist) {
                closest_mine = p;
                closest_dist = dist;
            }
        }
    }
    if (closest_mine != -1) {
        poi_c *poi = (poi_c*)get_component(closest_mine, poi_i);
        // all this shit above and below should be dispatched by the player_task instead but for now idgaf
        if (closest_dist > 2) {
            player->position = move_towards(player->position, poi->position, 2);
        }
        else {
            using(inventory)->ore += 1;
            if (using(inventory)->ore > 10) {
                //printf("Meow\n");
                fflush(stdout);
            }
        }
    }
    else {
        player->job = null;
    }
}

void player_job_idle(entity_t e, void* arg) {
    unpack(player);
    player->job = null;
}

void starsystem_s(entity_t e, void *arg) {
    unpack(starsystem);
}


