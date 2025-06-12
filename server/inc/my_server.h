#ifndef MY_SERVER_H_
#define MY_SERVER_H_

#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <math.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

#ifndef MSG_NOSIGNAL
    #define MSG_NOSIGNAL 0
#endif

#define MAX_CLIENTS 100
#define MAX_TEAMS 10
#define MAX_RESOURCES 7
#define TCP_BUFFER_SIZE 1024
#define MAX_PENDING_COMMANDS 10

typedef enum { NORTH = 1, EAST = 2, SOUTH = 3, WEST = 4 } orientation_t;

typedef enum {
    FOOD = 0,
    LINEMATE = 1,
    DERAUMERE = 2,
    SIBUR = 3,
    MENDIANE = 4,
    PHIRAS = 5,
    THYSTAME = 6
} resource_t;

typedef struct server_s server_t;
typedef struct client_s client_t;
typedef struct team_s team_t;
typedef struct tile_s tile_t;
typedef struct command_s command_t;

typedef struct tile_s {
    int resources[MAX_RESOURCES];
} tile_t;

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
    int food_units;
    int resources[MAX_RESOURCES];
    time_t last_food_time;
    time_t action_end_time;
    bool is_authenticated;
    bool is_gui;
    bool is_busy;
    char *team_name;
    command_t *command_queue;
    int pending_commands;
    char tcp_buffer[TCP_BUFFER_SIZE];
    size_t tcp_buffer_len;
    int incantation_initiator_x;
    int incantation_initiator_y;
    int incantation_level;
} client_t;

typedef struct team_s {
    char *name;
    int max_clients;
    int connected_clients;
    int available_slots;
} team_t;

typedef struct server_s {
    int socket_fd;
    int port;
    struct pollfd *fds;
    int width;
    int height;
    int freq;
    tile_t **world;
    client_t *clients;
    int nb_clients;
    team_t *teams;
    int nb_teams;
    bool game_running;
    int next_player_id;
    time_t start_time;
} server_t;

int setup_server(server_t *server, int port, int width, int height,
    char **team_names, int nb_teams, int clients_per_team, int freq);
void run_server(server_t *server);
int create_socket(int port);

void handle_new_connection(server_t *server);
void handle_client_request(server_t *server, int client_index);
void remove_client(server_t *server, int client_index);
void send_response(client_t *client, const char *response);

void init_world(server_t *server);
void spawn_resources(server_t *server);
tile_t *get_tile(server_t *server, int x, int y);
void normalize_coordinates(server_t *server, int *x, int *y);
bool is_valid_position(server_t *server, int x, int y);

int init_teams(server_t *server, char **team_names, int nb_teams,
    int clients_per_team);

void authenticate_client(server_t *server, client_t *client, char *team_name);
void add_command_to_queue(client_t *client, char *cmd, char *args,
    int execution_time);

resource_t string_to_resource(const char *str);
const char *resource_to_string(resource_t resource);
int get_vision_range(int level);
int calculate_sound_direction(server_t *server, client_t *sender,
    client_t *receiver);

void process_command(server_t *server, client_t *client, char *command);
void process_gui_command(server_t *server, client_t *client, char *command);
void execute_pending_commands(server_t *server);
void update_game_state(server_t *server);

void cmd_look(server_t *server, client_t *client);
void cmd_inventory(server_t *server, client_t *client);
void cmd_connect_nbr(server_t *server, client_t *client);

void cmd_forward(server_t *server, client_t *client);
void cmd_right(server_t *server, client_t *client);
void cmd_left(server_t *server, client_t *client);

void cmd_broadcast(server_t *server, client_t *client, char *message);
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

void gui_sgt(server_t *server, client_t *client);
void gui_sst(server_t *server, client_t *client, int new_freq);

bool check_incantation_requirements(server_t *server, client_t *client,
    client_t **participants, int *num_participants);
void start_incantation(server_t *server, client_t *client);
void complete_incantation(server_t *server, client_t **participants,
    int num_participants);
void check_win_condition(server_t *server);

void notify_gui_player_connection(server_t *server, client_t *client);
void notify_gui_player_movement(server_t *server, client_t *client);
void notify_gui_player_death(server_t *server, int player_id);
void notify_gui_tile_content(server_t *server, int x, int y);

void notify_gui_resource_drop(server_t *server, client_t *client,
    resource_t resource);
void notify_gui_resource_collect(server_t *server, client_t *client,
    resource_t resource);
void notify_gui_broadcast(server_t *server, client_t *client, char *message);
void notify_gui_expulsion(server_t *server, int player_id);
void notify_gui_fork(server_t *server, client_t *client);

void notify_gui_incantation_start(server_t *server, int x, int y, int level,
    client_t **participants, int num_participants);
void notify_gui_incantation_end(server_t *server, int x, int y, int result);
void notify_gui_level_change(server_t *server, client_t *client);

void notify_gui_egg_laid(server_t *server, int egg_id, int player_id, int x,
    int y);
void notify_gui_egg_hatched(server_t *server, int egg_id);
void notify_gui_egg_died(server_t *server, int egg_id);

int parse_args(int ac, char **av, int *port, int *width, int *height,
    char ***team_names, int *nb_teams, int *clients_per_team, int *freq);
int parse_teams(char **av, int start, int end, char ***team_names,
    int *nb_teams);
void print_usage(void);
void cleanup_args(char **team_names, int nb_teams);

#endif /* !MY_SERVER_H_ */