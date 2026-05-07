#ifndef BUILTIN_COMPONENTS_H
#define BUILTIN_COMPONENTS_H

#include "DwarfEngine.h"


// component ids
// first two, entity and renderer are reserved by engine and thus constant
// the last id alaivable is reserved for dynamic link components
// ids represent shift amount to get signature i.e renderer_i -> (1 << 1) = 0b10
// the three components below are reserved, anything else is available

#define dynamic_link_i (sizeof(signature_t) * 8 - 1)
#define entity_i 0
#define renderer_i 1

void dwarf_component_declarations();

typedef struct {
    unsigned window_id;
    point position;
    unsigned char character;
    uint32_t color;
    uint32_t backcolor;

    void (*draw)(entity_t);
} renderer_c;

typedef struct {
    // component id mapped to its data
    std::unordered_map<unsigned, std::unique_ptr<std::byte[]>> components;
} dynamic_link_c;


#endif //BUILTIN_COMPONENTS_H
