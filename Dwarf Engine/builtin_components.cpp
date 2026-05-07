#include "builtin_components.h"

#define declare(name) e.declare_component(name##_i, sizeof(name##_c))
#define declare_dynlink(name) declare_dynlink_component(name##_i, sizeof(name##_c))
void dwarf_component_declarations() {
    Engine &e = Engine::GetEngine();
    // declaration of reserved components
    e.declare_component(entity_i, 0);
    declare(renderer);
    declare(dynamic_link);
}