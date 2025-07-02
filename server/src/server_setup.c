/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** server_setup - Version corrigée
*/

#include "../inc/my_server.h"

void init_world(server_t *server)
{
    server->world = malloc(sizeof(tile_t *) * server->height);
    if (!server->world) {
        perror("malloc");
        exit(84);
    }

    for (int y = 0; y < server->height; y++) {
        server->world[y] = malloc(sizeof(tile_t) * server->width);
        if (!server->world[y]) {
            perror("malloc");
            exit(84);
        }

        for (int x = 0; x < server->width; x++) {
            memset(&server->world[y][x], 0, sizeof(tile_t));
        }
    }

    // CORRECTION: Spawn initial seulement
    spawn_initial_resources(server);
}

void spawn_initial_resources(server_t *server)
{
    int map_size = server->width * server->height;

    printf("Spawning initial resources on %dx%d map (size: %d)\n", 
           server->width, server->height, map_size);

    for (int resource = 0; resource < MAX_RESOURCES; resource++) {
        int quantity = (int)(map_size * RESOURCE_DENSITY[resource]);

        // S'assurer qu'il y a au moins une ressource de chaque type
        if (quantity == 0)
            quantity = 1;

        printf("Spawning %d %s\n", quantity, resource_to_string(resource));

        for (int i = 0; i < quantity; i++) {
            int x = rand() % server->width;
            int y = rand() % server->height;
            server->world[y][x].resources[resource]++;
        }
    }
}

// NOUVELLE FONCTION: Spawn périodique plus contrôlé
void spawn_periodic_resources(server_t *server)
{
    // Ne spawn que si des joueurs sont connectés
    bool has_players = false;
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_authenticated && !server->clients[i].is_gui) {
            has_players = true;
            break;
        }
    }

    if (!has_players) {
        return; // Pas de spawn si pas de joueurs
    }

    int map_size = server->width * server->height;
    
    // Spawn beaucoup moins de ressources à chaque fois
    for (int resource = 0; resource < MAX_RESOURCES; resource++) {
        // Calculer le nombre total actuel de cette ressource
        int current_total = 0;
        for (int y = 0; y < server->height; y++) {
            for (int x = 0; x < server->width; x++) {
                current_total += server->world[y][x].resources[resource];
            }
        }

        // Quantité cible selon la densité
        int target_quantity = (int)(map_size * RESOURCE_DENSITY[resource]);
        if (target_quantity == 0) target_quantity = 1;

        // Ne spawn que si on est en dessous de 50% de la cible
        if (current_total < target_quantity / 2) {
            // Spawn seulement quelques ressources à la fois
            int to_spawn = (target_quantity - current_total) / 10; // 10% de la différence
            if (to_spawn < 1) to_spawn = 1;
            if (to_spawn > 5) to_spawn = 5; // Maximum 5 à la fois

            for (int i = 0; i < to_spawn; i++) {
                int x = rand() % server->width;
                int y = rand() % server->height;
                server->world[y][x].resources[resource]++;
            }
        }
    }
}

int init_teams(server_t *server, char **team_names, int nb_teams,
    int clients_per_team)
{
    server->teams = malloc(sizeof(team_t) * nb_teams);
    if (!server->teams) {
        perror("malloc");
        return 84;
    }

    server->nb_teams = nb_teams;

    for (int i = 0; i < nb_teams; i++) {
        server->teams[i].name = strdup(team_names[i]);
        if (!server->teams[i].name) {
            perror("strdup");
            return 84;
        }
        server->teams[i].max_clients = clients_per_team;
        server->teams[i].connected_clients = 0;
        server->teams[i].available_slots = clients_per_team;
    }

    return 0;
}

int create_socket(int port)
{
    int socket_fd;
    struct sockaddr_in server_addr;
    int opt = 1;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        return -1;
    }

    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))
        < 0) {
        perror("setsockopt");
        close(socket_fd);
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(socket_fd, (struct sockaddr *) &server_addr, sizeof(server_addr))
        < 0) {
        perror("bind");
        close(socket_fd);
        return -1;
    }

    if (listen(socket_fd, 10) < 0) {
        perror("listen");
        close(socket_fd);
        return -1;
    }

    return socket_fd;
}

int setup_server(server_t *server, int port, int width, int height,
    char **team_names, int nb_teams, int clients_per_team, int freq)
{
    memset(server, 0, sizeof(server_t));

    server->port = port;
    server->width = width;
    server->height = height;
    server->freq = freq;
    server->next_player_id = 1;
    server->game_running = true;
    server->start_time = time(NULL);
    server->socket_fd = create_socket(port);
    if (server->socket_fd < 0) {
        return 84;
    }
    if (init_teams(server, team_names, nb_teams, clients_per_team) != 0) {
        close(server->socket_fd);
        return 84;
    }
    srand(time(NULL));
    init_world(server);
    server->clients = malloc(sizeof(client_t) * MAX_CLIENTS);
    if (!server->clients) {
        perror("malloc");
        close(server->socket_fd);
        return 84;
    }
    memset(server->clients, 0, sizeof(client_t) * MAX_CLIENTS);

    server->fds = malloc(sizeof(struct pollfd) * (MAX_CLIENTS + 1));
    if (!server->fds) {
        perror("malloc");
        close(server->socket_fd);
        free(server->clients);
        return 84;
    }
    server->fds[0].fd = server->socket_fd;
    server->fds[0].events = POLLIN;

    server->eggs = NULL;
    server->next_egg_id = 1;

    printf("Zappy server initialized successfully\n");
    return 0;
}

tile_t *get_tile(server_t *server, int x, int y)
{
    while (x < 0)
        x += server->width;
    while (y < 0)
        y += server->height;
    x %= server->width;
    y %= server->height;

    return &server->world[y][x];
}

void normalize_coordinates(server_t *server, int *x, int *y)
{
    while (*x < 0)
        *x += server->width;
    while (*y < 0)
        *y += server->height;
    *x %= server->width;
    *y %= server->height;
}

bool is_valid_position(server_t *server, int x, int y)
{
    return (x >= 0 && x < server->width && y >= 0 && y < server->height);
}