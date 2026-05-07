#include "components.h"

#define declare(name) e.declare_component(name##_i, sizeof(name##_c))
#define declare_dynlink(name) declare_dynlink_component(name##_i, sizeof(name##_c))
void component_declarations() {
    Engine &e = Engine::GetEngine();

    // user declarations below
    declare(player);
    declare(starsystem);
    declare(poi);
    declare(inventory);
}
#undef declare
