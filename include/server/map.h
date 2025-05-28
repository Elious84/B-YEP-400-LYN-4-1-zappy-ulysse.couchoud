// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#pragma once
#include <stddef.h>

#define RESOURCE_COUNT 7

enum resource_type {
    FOOD,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME
};

struct tile {
    int resources[RESOURCE_COUNT];
};

struct map {
    int width;
    int height;
    struct tile *tiles; // size = width * height
};

struct map *map_create(int width, int height);
void map_destroy(struct map *map);
void map_spawn_resources(struct map *map); 