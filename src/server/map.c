// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "map.h"
#include "resource.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct map *map_create(int width, int height) {
    struct map *m = malloc(sizeof(struct map));
    if (!m) return NULL;
    m->width = width;
    m->height = height;
    m->tiles = calloc(width * height, sizeof(struct tile));
    if (!m->tiles) { free(m); return NULL; }
    return m;
}

void map_destroy(struct map *map) {
    if (map) {
        free(map->tiles);
        free(map);
    }
}

void map_spawn_resources(struct map *map) {
    if (!map) return;

    // Initialize random seed
    srand(time(NULL));

    // For each tile in the map
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            struct tile *tile = &map->tiles[y * map->width + x];

            // For each resource type
            for (int r = 0; r < RESOURCE_COUNT; r++) {
                // Generate random number between 0 and 1
                float random = (float)rand() / RAND_MAX;

                // If random number is less than density, spawn the resource
                if (random < get_resource_density(r)) {
                    tile->resources[r]++;
                }
            }
        }
    }
}