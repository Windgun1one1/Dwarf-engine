#ifndef UTILS_H
#define UTILS_H

#include "DwarfEngine.h"

#define signature(componenet_id) (1 << component_id)

void add_renderer(entity_t e, window_t window_id, point pos, tile_data_t tile);

void declare_dynlink_component(unsigned component_id, size_t size);
void* add_dynlink_component(entity_t e, unsigned component_id);
void remove_dynlink_component(entity_t e, unsigned component_id);
void* get_dynlink_component(entity_t e, unsigned component_id);

// unsigned bind_dynlink_system(unsigned component_id, void(*action)(entity_t, void*));
// void unbind_dynlink_system(unsigned dynlink_system_id);
// void execute_dynlink_system(unsigned dynlink_system_id, entity_t e, void* arg);

void* require_component(entity_t e, unsigned component_id);


#endif //UTILS_H
