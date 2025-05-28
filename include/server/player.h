// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#pragma once
#include <netinet/in.h>

#define MAX_NAME_LEN 32

struct player {
    int id;
    int team;
    int x, y;
    int level;
    int life;
    int inventory[7];
    struct sockaddr_in addr;
    int socket_fd;
    int is_gui;
    struct player *next;
};

struct player *player_create(int id, int team, int x, int y, int socket_fd, int is_gui);
void player_destroy(struct player *p); 