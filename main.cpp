#include "Dwarf Engine/DwarfEngine.h"
#include "game.h"
#include "Dwarf Engine/utils.h"



#define quickbind(name, require) bind_system(name##_s, name##_i, require)
#define add_component(entity, comp) ((comp##_c*)add_component(entity, comp##_i))
#define add_dynlink_component(entity, comp) ((comp##_c*)add_dynlink_component(entity, comp##_i))


int main(int argc, char** argv) {
    // boilerplate
    dwarf_init();
    component_declarations();

    // create ui
    window_t game_window = create_window({0, 0, SCREEN_WIDTH_TILES - 15, SCREEN_HEIGHT_TILES}, 1);


    get_window(game_window)->border = false;



    // bind systems
    quickbind(player, renderer_i);
    quickbind(starsystem, 0);

    // create system
    entity_t starsystem = create_entity();
    auto ss = add_component(starsystem, starsystem);

    // create pois
    for (int i = 0; i < 10; ++i) {
        ss->pois.push_back(create_entity());
        point position = {rand() % SCREEN_WIDTH_TILES, rand() % SCREEN_HEIGHT_TILES};
        add_component(ss->pois[i], poi)->position = position;
        add_renderer(ss->pois[i], game_window, position , {static_cast<uint8_t>('@' + (uint8_t)i), red, dimblue});
    }

    // create players
    entity_t players[10];
    for (int i = 0; i < 10; ++i) {
        players[i] = create_entity();
        add_renderer(players[i], game_window, {(rand() % 15) + 1, (rand() % 15) + 1}, {0, white, darkgray});
        auto player = add_component(players[i], player);
        player->position = {(rand() % 15) + 1, (rand() % 15) + 1};
        add_component(players[i], inventory);
    }

    dwarf_start();
    return 0;
}
