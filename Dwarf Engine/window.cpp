#include "window.h"
#include "engine.h"
#include "entity.h"
#include "lib.h"
#include "../game.h"


window_t Window::next_id = 0;
ui_entity Window::ui_entities[UI_MAX] = {};
std::queue<unsigned> Window::ui_id_q = [] {
    std::queue<unsigned> q;
    for (int i = 0; i < UI_MAX; i++) q.push(i);
    return q;
}();

window_t create_window(SDL_Rect rect, int order) {
    Engine &e = Engine::GetEngine();
    Window& w = e.windows.emplace_back(rect, order);
    e.windows.sort();
    return w.id;
}

void reorder_window(window_t id, int order) {
    for (Window& w : Engine::GetEngine().windows) {
        if (w.id == id) {
            w.setOrder(order);
            Engine::GetEngine().windows.sort();
            break;
        }
    }
}

Window *get_window(window_t id) {
    for (Window& w : Engine::GetEngine().windows) {
        if (w.id == id) {
            return &w;
        }
    }
    return null;
}

void destroy_window(window_t id) {
    for (auto ui_id : get_window(id)->getUis()) {
        ui_free(ui_id);
    }
    erase_if(Engine::GetEngine().windows, [id](Window& w){return w.id == id;});
}


Window::Window(const SDL_Rect rect, const int order) : rect(rect), order(order), visible(false), border(true) {
    id = next_id++;
}

void Window::draw() {
    auto &r = Engine::GetEngine().renderer;
    // draw border
    r->drawBox(rect, border ? 0xffffff : 0, 0);

    // render entities

    for (auto e : rendered_entities) {
        if ((Engine::GetEngine().e_signatures[e] & 0b11) == 0b11) {
            renderer_c* render = (renderer_c*)get_component(e, 1);
            if (render->draw != null) {
                render->draw(e);
            }
            else {
                drawASCII((tile_data_t){render->character, render->color, render->backcolor},render->position);
            }

        }
    }

    // render ui_components
    for (auto el : uis) {

        ui_entity& comp = ui_entities[el];

        switch (comp.type) {
            case UI_TEXT: {
                int x = comp.rect.x + rect.x;
                int x_lower_limit = comp.rect.x + rect.x;
                int x_upper_limit = x + comp.rect.w;
                int y = comp.rect.y + rect.y;
                switch (comp.data.text.alignment) {
                    case DRAW_LEFT: break;
                    case DRAW_CENTER: x += (comp.rect.w - (int)comp.data.text.text.size()) / 2; break;
                    case DRAW_RIGHT:  x += comp.rect.w - (int)comp.data.text.text.size(); break;
                }
                int startx = x;
                for (char c : comp.data.text.text) {
                    if (x < x_lower_limit|| x > x_upper_limit) {x++; continue;}
                    if (c == '\n') { if (y - rect.y == comp.rect.h) { break; } x = startx; y++; continue; }
                    r->drawASCII(c, x++, y, white, black);
                }
                break;
            }
            case UI_BUTTON: {
                uint32_t backcol = Engine::GetEngine().selected_button == el ? white : gray;
                r->drawBox(to_rect(comp.rect) + (point_t){rect.x, rect.y}, backcol, backcol);
                int x = comp.rect.x + rect.x + (comp.rect.w - (int)comp.data.text.text.size()) / 2;
                int x_lower_limit = comp.rect.x + rect.x;
                int x_upper_limit = x + comp.rect.w;
                int y = comp.rect.y + rect.y;
                for (char c : comp.data.text.text) {
                    if (x < x_lower_limit|| x > x_upper_limit) {x++; continue;}
                    r->drawASCII(c, x++, y, black, backcol);
                }
                break;
            }
            default: {
                break;
            }
        }
    }
}

void Window::drawASCII(uint8_t code, int x, int y, uint32_t color, uint32_t backcolor) {
    auto r = Engine::GetEngine().renderer;
    if (rect_contains(point(x + rect.x, y + rect.y), rect)) {
        r->drawASCII(code, x + rect.x, y + rect.y, color, backcolor);
    }
}
void Window::drawASCII(tile_data_t data, int x, int y) {
    auto r = Engine::GetEngine().renderer;
    if (rect_contains(point(x + rect.x, y + rect.y), rect)) {
        r->drawASCII(data, x + rect.x, y + rect.y);
    }
}
void Window::drawASCII(tile_data_t data, point_t pos) {
    auto r = Engine::GetEngine().renderer;
    if (rect_contains(point(pos.x + rect.x, pos.y + rect.y), rect)) {
        r->drawASCII(data, pos.x + rect.x, pos.y + rect.y);
    }
}
void Window::drawText(std::string const& text, int x, int y, DRAW_POSITION pos, uint32_t color, uint32_t backcolor) {
    auto r = Engine::GetEngine().renderer;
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
void Window::drawBox(SDL_Rect box, uint32_t color, uint32_t backcolor) {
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

bool Window::operator<(const Window& other) const {
    return order < other.order;
}

int Window::getOrder() {
    return order;
}
void Window::setOrder(int value) {
    order = value;
}

const SDL_Rect &Window::getRect() {
    return rect;
}

const SDL_Rect Window::getBounds() {
    SDL_Rect res;
    if (border) res = {1, 1, rect.w - 2, rect.h - 2};
    else res = {0 , 0, rect.w, rect.h};
    return res;
}

point Window::getOrigin() {
    return (point){rect.x, rect.y};
}

void Window::removeUi(unsigned id) {
    uis.remove(id);
}

void Window::addUi(unsigned id) {
    uis.push_back(id);
}

const std::list<unsigned>& Window::getUis() const {
    return uis;
}

unsigned Window::getUiId() {
    if (ui_id_q.empty()) return ~0;
    unsigned ret = ui_id_q.front();
    ui_id_q.pop();
    return ret;
}
