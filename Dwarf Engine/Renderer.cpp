#include "engine.h"
#include <SDL3/SDL.h>
#include "defs.h"


Renderer::Renderer(SDL_Window *window){
    this->window = window;
    this->r = SDL_CreateRenderer(this->window, null);
    SDL_SetRenderDrawColor(r, 0x00, 0x00, 0x00, 0x00);
    _tileset = null;
    tileset = null;
    backgroundTile = {BACKGROUND_TILE_X * TILE_SIZE, BACKGROUND_TILE_Y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
}

bool Renderer::setTileset(SDL_Surface *tileset) {
    if (!tileset) return false;
    this->tileset = SDL_CreateTextureFromSurface(r, tileset);
    return this->tileset != null;
}

Renderer::~Renderer() {
    SDL_DestroyRenderer(r);
    if (tileset) {
        SDL_DestroyTexture(tileset);
    }
}

void Renderer::drawASCII(uint8_t code, int x, int y, uint32_t color, uint32_t backcolor) {
    SDL_FRect src;
    src.x = TILE_SIZE * (code & 0xf);
    src.y = TILE_SIZE * (code >> 4 & 0xf);
    src.w = TILE_SIZE;
    src.h = TILE_SIZE;

    SDL_FRect target;
    target.x = x * TILE_SIZE;
    target.y = y * TILE_SIZE;
    target.w = TILE_SIZE;
    target.h = TILE_SIZE;


    SDL_SetTextureColorMod(tileset, (backcolor >> 16) & 0xff, (backcolor >> 8) & 0xff, backcolor & 0xff);
    SDL_RenderTexture(r, tileset, &backgroundTile, &target);
    if (color != backcolor) {
        SDL_SetTextureColorMod(tileset, (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
        SDL_RenderTexture(r, tileset, &src, &target);
    }

}

void Renderer::drawASCII(tile_data_t data, int x, int y) {
    drawASCII(data.code, x, y, data.color, data.backcolor);
}
void Renderer::drawASCII(tile_data_t data, point_t pos) {
    drawASCII(data.code, pos.x, pos.y, data.color, data.backcolor);
}



void Renderer::drawText(std::string const& text, int x, int y, DRAW_POSITION pos, uint32_t color, uint32_t backcolor) {
    switch (pos) {
        case DRAW_LEFT:                                break;
        case DRAW_CENTER:  x -= (int)text.size() / 2;  break;
        case DRAW_RIGHT:   x -= (int)text.size();      break;
    }
    for (char c : text) {
        if (x < 0 || x > SCREEN_WIDTH_TILES) {x++; continue;}
        drawASCII(c, x++, y, color, backcolor);
    }
}


void Renderer::drawBox(SDL_Rect box, uint32_t color, uint32_t backcolor) {
    for (int j = 0; j < box.h; ++j) {
        for (int i = 0; i < box.w; ++i) {
            if (i == 0) {
                if (j == 0) drawASCII(0xda, box.x + i, box.y + j, color, backcolor);
                else if (j == box.h - 1) drawASCII(0xc0, box.x + i, box.y + j, color, backcolor);
                else drawASCII(0xb3, box.x + i, box.y + j, color, backcolor);
            }
            else if (i == box.w - 1) {
                if (j == 0) drawASCII(0xbf, box.x + i, box.y + j, color, backcolor);
                else if (j == box.h - 1) drawASCII(0xd9, box.x + i, box.y + j, color, backcolor);
                else drawASCII(0xb3, box.x + i, box.y + j, color, backcolor);
            }
            else if (j == 0 || j == box.h - 1) drawASCII(0xc4, box.x + i, box.y + j, color, backcolor);
            else drawASCII(0, box.x + i, box.y + j, backcolor, backcolor);
        }
    }
}
