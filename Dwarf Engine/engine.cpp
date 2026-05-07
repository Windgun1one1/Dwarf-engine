#include <iostream>
#include "engine.h"  // public includes

#include <bits/atomic_base.h>

#include "circular_buffer.h"
#include "lib.h"
#include "window.h"
#include "ui.h"
#include "builtin_components.h"

static void dwarf_handle_event();
static void dwarf_update();
static void dwarf_draw();
static void dwarf_internal();
static void dwarf_update_ui();

int main_window_id;
int frame_text_id;
int tick_text_id;
int load_text_id;


circular_buffer<uint64_t> exec_times = circular_buffer<uint64_t>((TICKRATE + FRAMERATE) * 2);
circular_buffer<uint64_t> wait_times = circular_buffer<uint64_t>((TICKRATE + FRAMERATE) * 2);

uint64_t frameselapsed, tickselapsed;

void draw_test();
bool dwarf_init() {
    if (!Engine::CreateEngine()) {
        printf("Couldn't initialize engine");
    }
    if (!Engine::GetEngine().loadTileset("tileset.bmp")) {
        printf("Couldn't load tileset: %s", SDL_GetError());
    }

    // create utility window for DE to use
    main_window_id = create_window({0, 0, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES}, INT32_MIN);
    get_window(main_window_id)->border = false;
    frame_text_id = ui_text_add(main_window_id, {SCREEN_WIDTH_TILES - 10, 0, 10, 1}, "frame: ##", DRAW_RIGHT);
    tick_text_id = ui_text_add(main_window_id, {SCREEN_WIDTH_TILES - 10, 1, 10, 1}, "tick: ##", DRAW_RIGHT);
    load_text_id = ui_text_add(main_window_id, {SCREEN_WIDTH_TILES - 10, 2, 10, 1}, "load: ###%", DRAW_RIGHT);


    dwarf_component_declarations();
    return Engine::GetEngine().initialized;
}

void dwarf_start() {
    SDL_Time start_time = SDL_GetTicks();
    SDL_Time slept_for = 0;

    Engine& e = Engine::GetEngine();


    int framerate = FRAMERATE, tickrate = TICKRATE;
    // delays expressed in int64 miliseconds
    uint64_t framedelay = 1000/framerate, tickdelay = 1000/tickrate;

    // timestamps of last tick/frame
    uint64_t last_tick_timestamp = 0, last_frame_timestamp = 0;

    while (!e.quit) {

        SDL_Time exec_start;
        SDL_GetCurrentTime(&exec_start);

        // DE state update
        dwarf_internal();
        // events
        dwarf_handle_event();

        uint64_t time = SDL_GetTicks();
        if (time - last_tick_timestamp > tickdelay) {
            dwarf_update();
            tickselapsed = (tickselapsed + 1) % 10000;
            last_tick_timestamp = time;
        }
        if (time - last_frame_timestamp > framedelay) {
            dwarf_update_ui();
            dwarf_draw();
            frameselapsed = (frameselapsed + 1) % 10000;
            last_frame_timestamp = time;
        }


        SDL_Time exec_end;
        SDL_GetCurrentTime(&exec_end);
        uint64_t wait_time = std::min(last_frame_timestamp + framedelay - time, last_tick_timestamp + tickdelay - time);

        exec_times.push_back(exec_end - exec_start);
        wait_times.push_back(wait_time * 1000000);

        slept_for += wait_time;
        SDL_Delay(wait_time);
    }

    uint64_t end_time= SDL_GetTicks();

    printf("Total execution time: %.3lfs\nExecuting: %.3lfs\nIdle: %.3lfs\n", (double)(end_time - start_time)/1000, (double)(end_time - start_time - slept_for) / 1000, (double)slept_for / 1000);
    printf("Average load: %.3lf%%",  (1 - ((double)slept_for / (end_time - start_time))) * 100);
    fflush(stdout);
    dwarf_exit();
}

// it's important to note that dwarf_internal is executing in undefined intervals, every time either draw or tick is scheduled
static void dwarf_internal() {
    ui_text_retext(frame_text_id, "F: " + std::to_string(frameselapsed));
    ui_text_retext(tick_text_id, "T: " + std::to_string(tickselapsed));
    // load info
    std::string load_text = std::to_string((float)exec_times.sum() / (exec_times.sum() + wait_times.sum()) * 100);
    load_text.resize(5);
    ui_text_retext(load_text_id, "L: " + load_text + "%");
}

static void dwarf_handle_event(){
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_EVENT_QUIT:
                Engine::GetEngine().quit = true;
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP: {
                if (Engine::GetEngine().selected_button != -1
                    && Window::ui_entities[Engine::GetEngine().selected_button].data.button.action != null) {
                        Window::ui_entities[Engine::GetEngine().selected_button].data.button.action();
                }
                break;
            }
            default:
                break;
        }
    }

}


// we pray, shall this function call thy systems on all entities
static void dwarf_update() {
    auto &e = Engine::GetEngine();
    for (auto &sys : e.systems) {
        system_t &system = sys.second;
        unsigned system_component = system.component_id;
        if (!system.enabled) continue;

        for (int i = 0; i < e.e_signatures.size(); ++i) {
            if ((e.e_signatures[i] & 1) == 0) continue;
            if ((e.e_signatures[i] & system.signature) < system.signature) continue;
            system.action(i, e.components[system_component].find(i));
        }

    }
}

// update_ui is called just before draw.
// for now, the only thing it does is raycasting ui to find selected button
static void dwarf_update_ui() {

    float x, y;
    SDL_GetMouseState(&x, &y);
    point_t cursor = pointed_tile(x, y);


    // look for selected window
    Engine::GetEngine().selected_window = -1;
    for (auto w = Engine::GetEngine().windows.rbegin(); w != Engine::GetEngine().windows.rend(); w++) {
        if (rect_contains(cursor, w->getRect())) {
            Engine::GetEngine().selected_window = (int)w->id;
            break;
        }
    }

    if (Engine::GetEngine().selected_window == -1) goto button_found;

    // look for selected button
    Engine::GetEngine().selected_button = -1;
    for (auto &id : get_window(Engine::GetEngine().selected_window)->getUis()) {
        auto &comp = Window::ui_entities[id];
        if (comp.type != UI_BUTTON) continue;
        if (rect_contains(cursor, ui_get_rect(id))) {
            Engine::GetEngine().selected_button = (int)id;
            goto button_found;
        }
    }

    button_found:
    return;
}

static void dwarf_draw() {
    Renderer &r = *Engine::GetEngine().renderer;
    SDL_RenderClear(r.r);
    for (Window& w : Engine::GetEngine().windows) {
        w.draw();
    }
    SDL_RenderPresent(r.r);
}

void dwarf_exit() {
    Engine::DestroyEngine();
}


void draw_test() {
    Renderer *renderer = Engine::GetEngine().renderer;
    // whole tileset
    for (int i = 0; i < 16; ++i) {
        for (int j = 0; j < 16; ++j) {
            renderer->drawASCII((i << 4) + j, j, i, 0xffffff, 0);
        }
    }
    // text positioning
    for (int i = 0; i < 3; ++i) renderer->drawText("Hello World!", 12, 16 + i, (DRAW_POSITION)i, white, black);
    // colors and rects
    renderer->drawBox({0, 19, 3, 3}, red, black);
    renderer->drawBox({3, 19, 3, 3}, dimred, black);
    renderer->drawBox({6, 19, 3, 3}, green, black);
    renderer->drawBox({9, 19, 3, 3}, dimgreen, black);
    renderer->drawBox({0, 22, 3, 3}, blue, black);
    renderer->drawBox({3, 22, 3, 3}, dimblue, black);
    renderer->drawBox({6, 22, 3, 3}, lightgray, black);
    renderer->drawBox({9, 22, 3, 3}, gray, black);
    renderer->drawBox({0, 25, 3, 3}, darkgray, black);
    renderer->drawBox({3, 25, 3, 3}, darkgray, white);
    renderer->drawBox({6, 25, 3, 3}, black, white);
    renderer->drawBox({9, 25, 3, 3}, black, lightgray);


}