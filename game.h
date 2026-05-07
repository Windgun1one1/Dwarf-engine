#ifndef GAME_H
#define GAME_H

#include "Dwarf Engine/DwarfEngine.h"

#define system(name) void name##_s(entity_t e, void* arg)

// player
system(player);
// job behaviours
typedef void(*player_job)(entity_t, void*);
player_job player_find_job(entity_t e, void *arg);
void player_job_mine(entity_t e, void* arg);
void player_job_idle(entity_t e, void* arg);

// tasks

//system
system(starsystem);


#endif //GAME_H
