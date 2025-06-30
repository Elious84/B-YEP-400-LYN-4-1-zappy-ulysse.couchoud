/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** my_server.h - Header corrigé
*/

#ifndef MY_SERVER_H
#define MY_SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/poll.h>
#include <time.h>
#include <errno.h>
#include <signal.h>
#include <math.h>
#include <stdbool.h>

// Constantes de base
#define MAX_CLIENTS 50
#define MAX_TEAMS 10
#define TCP_BUFFER_SIZE 4096
#define MAX_PENDING_COMMANDS 1000

// Densités des ressources selon PDF page 3
static const double RESOURCE_DENSITY[7] = {
    0.5,    // FOOD
    0.3,    // LINEMATE
    0.15,   // DERAUMERE
    0.1,    // SIBUR
    0.1,    // MENDIANE
    0.08,   // PHIRAS
    0.05    // THYSTAME
};

// Énumérations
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

typedef enum {
    NORTH = 1,
    EAST,
    SOUTH,
    WEST
} orientation_t;

// Structures
typedef struct tile_s {
    int resources[MAX_RESOURCES];
} tile_t;

typedef struct command_s {
    char *cmd;
    char *args;
    time_t execution_time;
    struct command_s *next;
} command_t;

typedef struct egg_s {
    int id;
    int x;
    int y;
    char *team_name;
    bool hatched;
    struct egg_s *next;
} egg_t;

typedef struct client_s {
    int fd;
    int player_id;
    int x;
    int y;
    orientation_t orientation;
    int level;
    int food_units;
    time_t last_food_time;
    
    bool is_authenticated;
    bool is_gui;
    bool is_busy;
    char *team_name;
    
    int resources[MAX_RESOURCES];
    
    // File de commandes
    int pending_commands;
    command_t *command_queue;
    
    // Buffer TCP
    char tcp_buffer[TCP_BUFFER_SIZE];
    size_t tcp_buffer_len;
    
    // Pour les incantations
    time_t action_end_time;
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
    int width;
    int height;
    int freq;
    
    bool game_running;
    time_t start_time;
    
    // Monde
    tile_t **world;
    
    // Clients et équipes
    client_t *clients;
    int nb_clients;
    int next_player_id;
    
    team_t *teams;
    int nb_teams;
    
    // Œufs
    egg_t *eggs;
    int next_egg_id;
    
    // Polling
    struct pollfd *fds;
} server_t;

typedef struct parse_params_s {
    int port;
    int width;
    int height;
    char **team_names;
    int nb_teams;
    int clients_per_team;
    int freq;
} parse_params_t;

// Fonctions de parsing
void print_usage(void);
void init_params(parse_params_t *params);
void cleanup_args(char **team_names, int nb_teams);
int allocate_team_names(char **av, int start, parse_params_t *params);
int parse_single_option(char **av, int ac, int *i, parse_params_t *params);
int validate_params(parse_params_t *params);
void print_server_config(parse_params_t *params);

// Fonctions de setup
int setup_server(server_t *server, int port, int width, int height,
    char **team_names, int nb_teams, int clients_per_team, int freq);
int create_socket(int port);
void init_world(server_t *server);
void spawn_initial_resources(server_t *server);
void spawn_periodic_resources(server_t *server);
int init_teams(server_t *server, char **team_names, int nb_teams,
    int clients_per_team);

// Fonctions utilitaires du serveur
tile_t *get_tile(server_t *server, int x, int y);
void normalize_coordinates(server_t *server, int *x, int *y);
bool is_valid_position(server_t *server, int x, int y);

// Boucle principale du serveur
void run_server(server_t *server);
void handle_new_connection(server_t *server);
void handle_client_request(server_t *server, int client_index);
void remove_client(server_t *server, int client_index);
void execute_pending_commands(server_t *server);
void update_game_state(server_t *server);

// Gestion des clients
void authenticate_client(server_t *server, client_t *client, char *team_name);
void send_response(client_t *client, const char *response);
void add_command_to_queue(client_t *client, char *cmd, char *args, int execution_delay);

// Utilitaires
resource_t string_to_resource(const char *str);
const char *resource_to_string(resource_t resource);
int get_vision_range(int level);
int calculate_sound_direction(server_t *server, client_t *sender, client_t *receiver);

// Gestion des œufs
void add_egg(server_t *server, int x, int y, const char *team_name);
egg_t *pick_egg(server_t *server, const char *team_name);
void hatch_egg(server_t *server, egg_t *egg, client_t *client);
void remove_egg(server_t *server, egg_t *egg);

// Commandes des clients
void process_command(server_t *server, client_t *client, char *command);
void cmd_forward(server_t *server, client_t *client);
void cmd_right(server_t *server, client_t *client);
void cmd_left(server_t *server, client_t *client);
void cmd_look(server_t *server, client_t *client);
void cmd_inventory(server_t *server, client_t *client);
void cmd_broadcast(server_t *server, client_t *client, char *message);
void cmd_connect_nbr(server_t *server, client_t *client);
void cmd_fork(server_t *server, client_t *client);
void cmd_eject(server_t *server, client_t *client);
void cmd_take(server_t *server, client_t *client, char *object);
void cmd_set(server_t *server, client_t *client, char *object);
void cmd_incantation(server_t *server, client_t *client);

// Incantations
bool check_incantation_requirements(server_t *server, client_t *client,
    client_t **participants, int *num_participants);
void start_incantation(server_t *server, client_t *client);
void complete_incantation(server_t *server, client_t **participants,
    int num_participants);
void check_win_condition(server_t *server);

// Commandes GUI
void process_gui_command(server_t *server, client_t *client, char *command);
void gui_msz(server_t *server, client_t *client);
void gui_bct(server_t *server, client_t *client, int x, int y);
void gui_mct(server_t *server, client_t *client);
void gui_tna(server_t *server, client_t *client);
void gui_ppo(server_t *server, client_t *client, int player_id);
void gui_plv(server_t *server, client_t *client, int player_id);
void gui_pin(server_t *server, client_t *client, int player_id);
void gui_sgt(server_t *server, client_t *client);
void gui_sst(server_t *server, client_t *client, int new_freq);

// Notifications GUI
void notify_gui_player_connection(server_t *server, client_t *client);
void notify_gui_player_movement(server_t *server, client_t *client);
void notify_gui_player_death(server_t *server, int player_id);
void notify_gui_resource_drop(server_t *server, client_t *client, resource_t resource);
void notify_gui_resource_collect(server_t *server, client_t *client, resource_t resource);
void notify_gui_broadcast(server_t *server, client_t *client, char *message);
void notify_gui_expulsion(server_t *server, int player_id);
void notify_gui_fork(server_t *server, client_t *client);
void notify_gui_tile_content(server_t *server, int x, int y);
void notify_gui_incantation_start(server_t *server, int x, int y, int level,
    client_t **participants, int num_participants);
void notify_gui_incantation_end(server_t *server, int x, int y, int result);
void notify_gui_level_change(server_t *server, client_t *client);
void notify_gui_egg_laid(server_t *server, int egg_id, int player_id, int x, int y);
void notify_gui_egg_hatched(server_t *server, int egg_id);
void notify_gui_egg_died(server_t *server, int egg_id);

#endif /* MY_SERVER_H */