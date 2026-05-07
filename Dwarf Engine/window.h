#ifndef WINDOW_H
#define WINDOW_H
#include <SDL3/SDL.h>
#include <list>
#include <queue>
#include <set>

#include "defs.h"
#include "engine.h"
#include "ui.h"
#include "../components.h"
#define UI_MAX 500




// windows api
class Window;

window_t create_window(SDL_Rect rect, int order);
void reorder_window(window_t id, int order);
Window* get_window(window_t id);

void destroy_window(window_t id);

class Window {
public:
    Window(SDL_Rect rect, int order);
    ~Window() = default;

    void draw();

    // used for sorting Windows; forwards to operator < on order field
    bool operator<(const Window& other) const;

    int getOrder();
    void setOrder(int);

    const SDL_Rect &getRect();
    // getBounds returns rect representing relative bounds of window. result depends on .border status
    const SDL_Rect getBounds();
    point getOrigin();

    void removeUi(unsigned id);
    void addUi(unsigned id);

    static unsigned getUiId();

    const std::list<unsigned>& getUis() const;

    // render wrappers
    void drawASCII(uint8_t code, int x, int y, uint32_t color, uint32_t backcolor);
    void drawASCII(tile_data_t data, int x, int y);
    void drawASCII(tile_data_t data, point_t pos);
    void drawText(std::string const& text, int x, int y, DRAW_POSITION pos, uint32_t color, uint32_t backcolor);
    void drawBox(SDL_Rect box, uint32_t color, uint32_t backcolor);

public:
    window_t id;
    bool visible;
    bool border;

    // this cannot hold directly pointers to renderers because they are invalidated
    // after component anonymous_map gets reallocated
    std::set<entity_t> rendered_entities;

private:
    SDL_Rect rect;
    int order;

    static window_t next_id;

    // list of this window's ui entities
    std::list<unsigned> uis;

public:
    // vector of all ui entities. index = ID, contains type and pointer to data
    static ui_entity ui_entities[UI_MAX];
    static std::queue<unsigned> ui_id_q;

};

#endif //WINDOW_H
