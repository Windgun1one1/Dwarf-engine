#include "SDL3/SDL.h"
#include "ui.h"
#include "defs.h"
#include "window.h"
#include "engine.h"
#include "lib.h"


SDL_Rect ui_get_rect(unsigned id) {
    return to_rect(Window::ui_entities[id].rect) + get_window(Window::ui_entities[id].window_id)->getOrigin();
}

bool ui_remove(unsigned id) {
    if (ui_unbind(id) == -1) return false;
    return ui_free(id);
}

unsigned ui_unbind(unsigned id) {
    if (Window::ui_entities[id].type == UI_NONE) return -1;
    get_window(Window::ui_entities[id].window_id)->removeUi(id);
    return id;
}

bool ui_free(unsigned id) {
    if (Window::ui_entities[id].type == UI_NONE) return false;
    Window::ui_entities[id].type = UI_NONE;
    Window::ui_id_q.push(id);
    return true;
}

bool ui_resize(unsigned id, rect_t area) {
    if (Window::ui_entities[id].type == UI_NONE) return false;
    Window::ui_entities[id].rect = area;
    return true;
}

int ui_text_add(unsigned window_id, rect_t area, char* text, DRAW_POSITION align) {
    Window *w = get_window(window_id);
    if (!w) return -1;
    unsigned id = Window::getUiId();
    Window::ui_entities[id].window_id = window_id;
    Window::ui_entities[id].rect = area;
    Window::ui_entities[id].type = UI_TEXT;
    Window::ui_entities[id].data.text.text = text;
    Window::ui_entities[id].data.text.alignment =  align;

    w->addUi(id);
    return (unsigned)id;
}

bool ui_text_retext(unsigned id, const std::string& text) {
    if (Window::ui_entities[id].type != UI_TEXT) return false;
    Window::ui_entities[id].data.text.text = text;
    return true;
}

int ui_button_add(unsigned window_id, rect_t area, char* text, void (*action)()) {
    Window *w = get_window(window_id);
    if (!w) return -1;
    unsigned id = Window::getUiId();
    Window::ui_entities[id].window_id = window_id;
    Window::ui_entities[id].rect = area;
    Window::ui_entities[id].type = UI_BUTTON;
    Window::ui_entities[id].data.button.text = text;
    Window::ui_entities[id].data.button.action = action;

    w->addUi(id);
    return (unsigned)id;
}
bool ui_button_rebind(unsigned id, void (*action)()) {
    if (Window::ui_entities[id].type != UI_BUTTON) return false;
    Window::ui_entities[id].data.button.action = action;
    return true;
}
bool ui_button_retext(unsigned id, char* text) {
    if (Window::ui_entities[id].type != UI_BUTTON) return false;
    Window::ui_entities[id].data.text.text = text;
    return true;
}