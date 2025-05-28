// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#pragma once
#include <stdbool.h>

#define MAX_INVENTORY_SIZE 10
#define MAX_VISION_DISTANCE 8

struct ai_state {
    int level;
    int x, y;
    int orientation; // 0: North, 1: East, 2: South, 3: West
    int inventory[MAX_INVENTORY_SIZE];
    int vision[MAX_VISION_DISTANCE];
    bool is_alive;
    char *team_name;
};

// Core AI functions
int ai_init(int argc, char **argv);
int ai_run(void);
void ai_cleanup(void);

// Decision making
int ai_think(void);
int ai_choose_action(void);

// Network communication
int ai_connect_to_server(const char *host, int port);
int ai_send_command(const char *cmd);
int ai_read_response(char *buffer, int size);

// Game state management
int ai_update_state(void);
int ai_handle_response(const char *response); 