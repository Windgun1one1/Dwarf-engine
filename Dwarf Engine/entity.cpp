#include "entity.h"
#include "engine.h"

unsigned create_entity() {
    auto &e = Engine::GetEngine();
    entity_t id;
    if (!e.free_entity_ids.empty()) {
        id = e.free_entity_ids.top();
        e.free_entity_ids.pop();
        e.e_signatures[id] = 1;
    }
    else {
        id = e.next_entity_id;
        e.e_signatures.push_back(1);
    }

    return e.next_entity_id++;
}

void destroy_entity(entity_t id) {
    auto &e = Engine::GetEngine();
    if (e.e_signatures.size() <= id || (e.e_signatures[id] & 1) == 0) return;
    e.e_signatures[id] = 0;
    e.free_entity_ids.push(id);
}

entity_t get_entity_with_component(unsigned component_id) {
    auto &e = Engine::GetEngine();
    if (!e.components[component_id].empty()) return e.components[component_id][0].first;
    return -1;
}

anonymous_map<entity_t>::iterable get_entities_with_component(unsigned component_id) {
    auto &e = Engine::GetEngine();
    return e.components[component_id].get_iterator();
}

void* add_component(entity_t entity_id, unsigned component_id) {
    auto &e = Engine::GetEngine();
    if (e.e_signatures.size() < entity_id || e.e_signatures[entity_id] == 0) return null;
    e.e_signatures[entity_id] |=  (signature_t)1 << component_id;
    e.components[component_id].insert(entity_id, null);
    return get_component(entity_id, component_id);
}
void remove_component(entity_t entity_id, unsigned component_id) {
    auto &e = Engine::GetEngine();
    e.e_signatures[entity_id] &= (signature_t)~(1 << component_id);
}

void* get_component(entity_t entity_id, unsigned component_id) {
    return Engine::GetEngine().components[component_id].find(entity_id);
}


int bind_system(void (*action)(entity_t, void*), unsigned component_id, signature_t require) {
    auto &e = Engine::GetEngine();
    e.systems[e.next_system_id] = {component_id, (signature_t)(1 << component_id) | 1 | require, true, action};
    return e.next_system_id++;
}

void toggle_system(unsigned id, bool enable) {
    auto &e = Engine::GetEngine();
    if (e.systems.contains(id))
        e.systems[id].enabled = enable;
}

void unbind_system(unsigned id) {
    auto &e = Engine::GetEngine();
    e.systems.erase(id);
}