#ifndef DEFS_H
#define DEFS_H

#include <cstdint>
#include <exception>

#include <SDL3/SDL.h>



#define null nullptr
#define rect_t SDL_FRect

#define TILEMAP_COLORKEY 0xFF, 0x0, 0xFE
#define TILE_SIZE 16

// position of full block in tileset, used in drawer as background filler
#define BACKGROUND_TILE_X 11
#define BACKGROUND_TILE_Y 13
#define BACKGROUND_CODE ((BACKGROUND_TILE_Y << 4) + BACKGROUND_TILE_X)

#define SCREEN_WIDTH_TILES  80
#define SCREEN_HEIGHT_TILES 45
// screen width and height expressed in tiles number * tile size
#define SCREEN_WIDTH  (SCREEN_WIDTH_TILES * (TILE_SIZE))
#define SCREEN_HEIGHT (SCREEN_HEIGHT_TILES * (TILE_SIZE))

#define FRAMERATE 24
#define TICKRATE 3

typedef struct {
    uint8_t character;
    uint32_t color;
    uint32_t background_color;
} tile_t;

typedef struct point{
    int x, y;

    // allows moving rects by offset (kind of not optimal tho)
    friend SDL_Rect operator+(SDL_Rect r, point p) {
        r.x += p.x;
        r.y += p.y;
        return r;
    }

    point operator+(point b) { return point(x + b.x, y + b.y); }
    point operator-(point b) { return point(x - b.x, y - b.y); }
    point operator*(double b) { return point(x * b, y * b); }
    point operator/(double b) { return point(x / b, y / b); }
} point_t;

typedef struct fpoint{
    double x, y;

    fpoint(double x, double y) : x(x), y(y) {}
    fpoint(point p) : x(p.x), y(p.y) {}

    fpoint operator+(point b) { return fpoint(x + b.x, y + b.y); }
    fpoint operator-(point b) { return fpoint(x - b.x, y - b.y); }
    fpoint operator*(double b) { return fpoint(x * b, y * b); }
    fpoint operator/(double b) { return fpoint(x / b, y / b); }
} fpoint_t;

enum DRAW_POSITION {
    DRAW_LEFT,
    DRAW_CENTER,
    DRAW_RIGHT
};

struct tile_data_t {
    uint8_t code;
    uint32_t color;
    uint32_t backcolor;
    tile_data_t(uint8_t code, uint32_t color, uint32_t backcol) {
        this->code = code;
        this->color = color;
        this->backcolor = backcol;
    }
};


#define white 0xffffff
#define lightgray 0xd0d0d0
#define gray 0x606060
#define darkgray 0x303030
#define red 0xff0000
#define dimred 0xc00000
#define green 0x00ff00
#define dimgreen 0x00c000
#define blue 0x0000ff
#define dimblue 0x0000c0
#define yellow 0xffff00
#define dimyellow 0xc0c000
#define magenta 0xff00ff
#define dimmagenta 0xc000c0
#define cyan 0x00ffff
#define dimcyan 0x00c0c0
#define black 0


#endif //DEFS_H
