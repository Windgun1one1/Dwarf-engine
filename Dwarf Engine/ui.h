#ifndef UI_H
#define UI_H

#include "defs.h"
#include <string>
#include <SDL3/SDL.h>


enum ui_type_t {
    UI_NONE = 0,
    UI_TEXT,
    UI_BUTTON,
};

struct ui_text_data {
    std::string text;
    DRAW_POSITION alignment;
};
struct ui_button_data {
    std::string text;
    void (*action)();
};

union ui_data{
    struct ui_text_data text;
    struct ui_button_data button;

    ~ui_data() {}
};

struct ui_entity{
    unsigned window_id;
    rect_t rect;
    ui_type_t type;
    ui_data data;

    ~ui_entity() {
        switch (type) {
            case UI_NONE: break;
            case UI_TEXT: {
                data.text.~ui_text_data();
                break;
            }
            case UI_BUTTON: {
                data.button.~ui_button_data();
                break;
            }
            default: break;
        }
    }
};

// ui

// utility
SDL_Rect ui_get_rect(unsigned id);

// general ui
// unbinds ui from its window and frees id back to queue
bool ui_remove(unsigned id);
// unbind ui from window without invalidating it. returns id.
unsigned ui_unbind(unsigned id);
// releases ui from ui_entities and puts id in queue. Leaves dead reference in window.
bool ui_free(unsigned id);

bool ui_resize(unsigned id, rect_t area);

// ui text
int ui_text_add(unsigned window_id, rect_t area, char* text, DRAW_POSITION align);
bool ui_text_retext(unsigned id, const std::string& text);

// ui button
int ui_button_add(unsigned window_id, rect_t area, char* text, void (*action)());
bool ui_button_rebind(unsigned id, void (*action)());
bool ui_button_retext(unsigned id, char* text);



#endif //UI_H
