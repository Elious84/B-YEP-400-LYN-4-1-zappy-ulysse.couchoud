/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** zappy_server.h
*/

#ifndef ZAPPY_SERVER_H_
#define ZAPPY_SERVER_H_
#define TCP_BUFFER_SIZE 4096
#define MAX_CLIENTS 100
#define MAX_TEAMS 10
#define MAX_PENDING_COMMANDS 10

#include <arpa/inet.h>
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

typedef enum { NORTH = 1, EAST = 2, SOUTH = 3, WEST = 4 } orientation_t;

typedef enum {
    FOOD = 0,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME,
    MAX_RESOURCES
} resource_t;

typedef struct tile_s {
    int resources[MAX_RESOURCES];
    int nb_players;
} tile_t;

typedef struct team_s {
    char *name;
    int max_clients;
    int connected_clients;
    int available_slots;
} team_t;

typedef struct command_s {
    char *cmd;
    char *args;
    time_t execution_time;
    struct command_s *next;
} command_t;

typedef struct client_s {
    int fd;
    int player_id;
    int x;
    int y;
    orientation_t orientation;
    int level;
    int resources[MAX_RESOURCES];
    int food_units;
    time_t last_food_time;
    char *team_name;
    bool is_gui;
    bool is_authenticated;
    command_t *command_queue;
    int pending_commands;
    char tcp_buffer[TCP_BUFFER_SIZE];
    size_t tcp_buffer_len;
    bool is_busy;
    time_t action_end_time;
} client_t;

typedef struct server_s {
    int port;
    int width;
    int height;
    int socket_fd;
    int nb_clients;
    int freq;
    tile_t **world;
    client_t *clients;
    team_t *teams;
    int nb_teams;
    struct pollfd *fds;
    bool game_running;
    time_t start_time;
    int next_player_id;
} server_t;

int setup_server(server_t* server, int port, int width, int height, char **team_names,
    int nb_teams, int clients_per_team, int freq);
void run_server(server_t *server);
void handle_new_connection(server_t *server);
void handle_client_request(server_t *server, int client_index);
void remove_client(server_t *server, int client_index);
void process_command(server_t *server, client_t *client, char *command);
void execute_pending_commands(server_t *server);
void update_game_state(server_t *server);

void init_world(server_t *server);
void spawn_resources(server_t *server);
tile_t *get_tile(server_t *server, int x, int y);

void authenticate_client(server_t *server, client_t *client, char *team_name);
void send_response(client_t *client, const char *response);
void add_command_to_queue(client_t *client, char *cmd, char *args,
    int execution_time);

void cmd_forward(server_t *server, client_t *client);
void cmd_right(server_t *server, client_t *client);
void cmd_left(server_t *server, client_t *client);
void cmd_look(server_t *server, client_t *client);
void cmd_inventory(server_t *server, client_t *client);
void cmd_broadcast(server_t *server, client_t *client, char *text);
void cmd_connect_nbr(server_t *server, client_t *client);
void cmd_fork(server_t *server, client_t *client);
void cmd_eject(server_t *server, client_t *client);
void cmd_take(server_t *server, client_t *client, char *object);
void cmd_set(server_t *server, client_t *client, char *object);
void cmd_incantation(server_t *server, client_t *client);

void gui_msz(server_t *server, client_t *client);
void gui_bct(server_t *server, client_t *client, int x, int y);
void gui_mct(server_t *server, client_t *client);
void gui_tna(server_t *server, client_t *client);
void gui_ppo(server_t *server, client_t *client, int player_id);
void gui_plv(server_t *server, client_t *client, int player_id);
void gui_pin(server_t *server, client_t *client, int player_id);

resource_t string_to_resource(const char *str);
const char *resource_to_string(resource_t resource);
int get_vision_range(int level);
bool is_valid_position(server_t *server, int x, int y);
void normalize_coordinates(server_t *server, int *x, int *y);

#endif /* ZAPPY_SERVER_H_ */
