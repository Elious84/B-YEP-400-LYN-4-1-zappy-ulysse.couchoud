/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-myftp-elias.pujol-hering
** File description:
** new_connection
*/

#include "../../include/my_server.h"
#include <stdbool.h>

void create_map_default(server_t *server, client_t *client)
{
    static int width = 95;
    static int height = 10;

    client->map_client = malloc(height * sizeof(char *));
    if (!client->map_client) {
        fprintf(stderr, "Error: Failed to allocate memory for map_client\n");
        return;
    }

    for (int i = 0; i < height; i++) {
        client->map_client[i] = malloc((width + 1) * sizeof(char));
        if (!client->map_client[i]) {
            fprintf(stderr, "Error: Failed to allocate memory for map_client[%d]\n", i);
            // Libérer la mémoire déjà allouée en cas d'erreur
            for (int j = 0; j < i; j++) {
                free(client->map_client[j]);
            }
            free(client->map_client);
            client->map_client = NULL;
            return;
        }

        memset(client->map_client[i], '_', width);
        client->map_client[i][width] = '\0';
    }
}

void parse_map(server_t *server, client_t *client)
{
    int lines = 0;
    int cols = 0;
    int capacity = 10;
    char **parsed = malloc(sizeof(char *) * capacity);
    char *copy = strdup(server->map_data);
    char *line = strtok(copy, "\n");

    while (line) {
        if (lines >= capacity) {
            capacity *= 2;
            parsed = realloc(parsed, sizeof(char *) * capacity);
        }
        parsed[lines] = strdup(line);
        if ((int)strlen(line) > cols)
            cols = strlen(line);
        lines++;
        line = strtok(NULL, "\n");
    }

    client->map_parsed = parsed;
    client->map_lines = lines;
    client->map_cols = cols;
    client->col_index = 0;
    free(copy);
}


int accept_new_client(server_t *server, struct sockaddr_in *client_addr)
{
    socklen_t client_len = sizeof(*client_addr);
    int client_fd = accept(server->socket_fd, (struct sockaddr *) client_addr,
        &client_len);

    if (client_fd < 0) {
        fprintf(stderr, "Error: Accept failed\n");
        return -1;
    }
    return client_fd;
}

int check_max_clients(server_t *server, int client_fd)
{
    if (server->nb_clients >= 100) {
        close(client_fd);
        fprintf(stderr, "Error: Max clients reached\n");
        return -1;
    }
    return 0;
}

void initialize_client(server_t *server, int client_fd)
{
    client_t *client = &server->clients[server->nb_clients];
    printf("%d\n", server->nb_clients);

    memset(client, 0, sizeof(client_t));
    client->control_fd = client_fd;
    client->is_logged_in = 0;
    client->data_fd = -1;
    client->data_socket = -1;
    client->x = 300;
    client->y = 620;
    client->alive = 1;
    client->id = server->nb_clients;
    client->map_parsed = NULL;
    client->map_lines = 0;
    client->map_cols = 0;
    client->col_index = 0;
    client->current_column = 0;
    client->total_columns = 0;
    client->nb_coins = 0;
    client->ready = false;
    client->check = false;
    client->all_ready = 0;

    parse_map(server, client);
    create_map_default(server, client);
}

void add_client_to_poll(server_t *server, int client_fd)
{
    server->fds[server->nb_clients + 1].fd = client_fd;
    server->fds[server->nb_clients + 1].events = POLLIN;
    server->nb_clients++;
}

void new_connection_client(server_t *server)
{
    struct sockaddr_in client_addr;
    int client_fd = accept_new_client(server, &client_addr);

    if (client_fd < 0)
        return;
    if (check_max_clients(server, client_fd) < 0)
        return;
    initialize_client(server, client_fd);
    add_client_to_poll(server, client_fd);
    if (server->mode_debug == true)
        write_clients(&server->clients[server->nb_clients - 1], 220,
            "Connection Establishment");

    printf("New client connected, total clients: %d\n", server->nb_clients);
}
