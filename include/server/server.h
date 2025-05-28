// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#pragma once
#include "map.h"
#include "player.h"
#include "resource.h"
#include "network.h"

#define MAX_TEAMS 16
#define MAX_TEAM_NAME 32
#define MAX_CLIENTS 128

struct server_config {
    int port;
    int width;
    int height;
    int clients_per_team;
    int freq;
    int team_count;
    char team_names[MAX_TEAMS][MAX_TEAM_NAME];
};

struct server_state {
    struct server_config config;
    struct map *map;
    // Add more as needed (players, sockets, etc)
};

int parse_args(int argc, char **argv, struct server_config *config);
int server_run(struct server_config *config); 