// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "resource.h"
#include <stddef.h>

static const char *resource_names[] = {
    "food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"
};

static const float resource_densities[] = {
    0.5, 0.3, 0.15, 0.1, 0.1, 0.08, 0.05
};

const char *get_resource_name(enum resource_type type) {
    if (type < 0 || type >= RESOURCE_COUNT)
        return NULL;
    return resource_names[type];
}

float get_resource_density(enum resource_type type) {
    if (type < 0 || type >= RESOURCE_COUNT)
        return 0.0f;
    return resource_densities[type];
}

// No implementation needed yet