#ifndef LIB_H
#define LIB_H
#include <SDL3/SDL.h>
#include "defs.h"

SDL_Rect to_rect(SDL_FRect& r);

point_t pointed_tile(float x, float y);
bool rect_contains(point_t p, SDL_FRect rect);
bool rect_contains(point_t p, SDL_Rect rect);
double distance(point& p1, point& p2);
double length(point& p);
point_t move_towards(point& from, point& to, int dist);

#endif //LIB_H
