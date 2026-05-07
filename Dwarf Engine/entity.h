#ifndef ENTITY_H
#define ENTITY_H
#include "engine.h"

// entities
unsigned create_entity();
void destroy_entity(entity_t id);

// entity lookup
entity_t get_entity_with_component(unsigned component_id);

//components
void* add_component(entity_t entity_id, unsigned component_id);
void remove_component(entity_t entity_id, unsigned component_id);
void* get_component(entity_t entity_id, unsigned component_id);
anonymous_map<entity_t>::iterable get_entities_with_component(unsigned component_id);

// systems
// returns system id
int bind_system(void (*action)(entity_t, void*), unsigned component_id, signature_t require);
void toggle_system(unsigned id, bool enable);
void unbind_system(unsigned id);

#endif //ENTITY_H
