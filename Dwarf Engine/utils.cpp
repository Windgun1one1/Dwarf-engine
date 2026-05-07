#include "utils.h"
#include "../components.h"

void add_renderer(entity_t e, window_t window_id, point pos, tile_data_t tile) {
    auto &eng = Engine::GetEngine();
    if (eng.e_signatures.size() < e || (eng.e_signatures[e] & 1) == 1) {
        renderer_c *r = ((renderer_c*)add_component(e, 1));
        r->position = pos;
        r->color = tile.color;
        r->backcolor = tile.backcolor;
        r->character = tile.code;
        r->draw = null;
        r->window_id = window_id;
        get_window(window_id)->rendered_entities.insert(e);
    }
}

void* require_component(entity_t e, unsigned component_id) {
    if (component_id < MAX_COMPONENTS) {
        return get_component(e, component_id);
    }
    else {
        return get_dynlink_component(e, component_id);
    }
}

// dynlink variables
std::unordered_map<unsigned, size_t> dynlink_sizes;
// // dynlink systems is composed in this order from: system_id, component_id, action on that component
// std::unordered_map<unsigned, std::pair<unsigned, void(*)(entity_t, void*)>> dynlink_systems;
// unsigned next_dynlink_system_id = 0;

void declare_dynlink_component(unsigned component_id, size_t size) {
    if (component_id < MAX_COMPONENTS) {
        printf("Dynlink component %d id overlaps with static components.");
        return;
    }
    if (dynlink_sizes.contains(component_id)) {
        printf("Dynlink component %d already exists.");
        return;
    }
    dynlink_sizes[component_id] = size;
}

void* add_dynlink_component(entity_t e, unsigned component_id) {
    dynamic_link_c* dynlink;
    if (!dynlink_sizes.contains(component_id)) return null;
    if ((dynlink = (dynamic_link_c*)get_component(e, dynamic_link_i)) == null) {
        dynlink = (dynamic_link_c*)add_component(e, dynamic_link_i);
        dynlink->components = std::unordered_map<unsigned, std::unique_ptr<std::byte[]>>();
    }
    if (dynlink->components.contains(component_id)) return null;
    dynlink->components[component_id] = std::unique_ptr<std::byte[]>(new std::byte[dynlink_sizes[component_id]]);
    return dynlink->components[component_id].get();
}

void remove_dynlink_component(entity_t e, unsigned component_id) {
    dynamic_link_c* dynlink;
    if (!dynlink_sizes.contains(component_id)) return;
    if ((dynlink = (dynamic_link_c*)get_component(e, dynamic_link_i)) == null) return;
    dynlink->components.erase(component_id);
}

void *get_dynlink_component(entity_t e, unsigned component_id) {
    dynamic_link_c* dynlink;
    if (!dynlink_sizes.contains(component_id)) return null;
    dynlink = (dynamic_link_c*)get_component(e, dynamic_link_i);
    if (dynlink->components.contains(component_id)) {
        return dynlink->components[component_id].get();
    }
    else {
        return null;
    }
}


// unsigned bind_dynlink_system(unsigned dynlink_component_id, void (*action)(entity_t, void *)) {
//     dynlink_systems[next_dynlink_system_id] = std::pair(dynlink_component_id, action);
//     return next_dynlink_system_id++;
// }
//
// void unbind_dynlink_system(unsigned dynlink_system_id) {
//     dynlink_systems.erase(dynlink_system_id);
// }
//
// void execute_dynlink_system(unsigned dynlink_system_id, entity_t e, void* arg) {
//     dynlink_systems[dynlink_system_id].second(e, arg);
// }
