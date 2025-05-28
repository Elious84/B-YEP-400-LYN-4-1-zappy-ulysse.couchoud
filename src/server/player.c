// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "player.h"
#include <stdlib.h>
#include <string.h>

struct player *player_create(int id, int team, int x, int y, int socket_fd, int is_gui) {
    struct player *p = malloc(sizeof(struct player));
    if (!p) return NULL;
    p->id = id;
    p->team = team;
    p->x = x;
    p->y = y;
    p->level = 1;
    p->life = 1260;
    memset(p->inventory, 0, sizeof(p->inventory));
    p->socket_fd = socket_fd;
    p->is_gui = is_gui;
    p->next = NULL;
    return p;
}

void player_destroy(struct player *p) {
    free(p);
}