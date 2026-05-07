#include "lib.h"
#include <math.h>

SDL_Rect to_rect(SDL_FRect& r) {
    return {(int)r.x, (int)r.y, (int)r.w, (int)r.h};
}


point_t pointed_tile(float x, float y) {
    return {(int)(x / TILE_SIZE), (int)(y / TILE_SIZE)};
}

bool rect_contains(point_t p, SDL_FRect rect) {
    SDL_Rect r = to_rect(rect);
    return p.x >= r.x && p.x < r.x + r.w && p.y >= r.y && p.y < r.y + r.h;
}
bool rect_contains(point_t p, SDL_Rect r) {
    return p.x >= r.x && p.x < r.x + r.w && p.y >= r.y && p.y < r.y + r.h;
}

double distance(point &p1, point &p2) {
    float xsqr = (p2.x - p1.x) * (p2.x - p1.x);
    float ysqr = (p2.y - p1.y) * (p2.y - p1.y);
    return std::sqrt(xsqr + ysqr);
}

double length(point &p) {
    return std::sqrt(p.x * p.x + p.y * p.y);
}

point_t move_towards(point &from, point &to, int dist) {
    point diff = to - from;
    dist = std::min(dist, (int)distance(from ,to));
    diff = diff * ((float) dist / distance(to, from));
    return from + diff;
}

