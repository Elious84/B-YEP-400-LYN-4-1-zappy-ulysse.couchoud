/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-myftp-elias.pujol-hering
** File description:
** create_server
*/

#include "../../include/my_server.h"

int validate_map_path(const char *path)
{
    FILE *file = fopen(path, "r");
    if (!file) {
        perror("fopen");
        fprintf(stderr, "Error: Invalid map path: %s\n", path);
        return 84;
    }
    fclose(file);
    return 0;
}

int load_map_data(server_t *server, const char *map_path)
{
    FILE *file = fopen(map_path, "rb");
    if (!file) {
        printf("Warning: Could not load map '%s'\n", map_path);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    server->map_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    server->map_data = malloc(server->map_size);
    if (!server->map_data) {
        perror("malloc");
        fclose(file);
        return 84;
    }

    fread(server->map_data, 1, server->map_size, file);
    fclose(file);
    printf("Map loaded: %zu bytes\n", server->map_size);
    return 0;
}

int setup_server(server_t *server, int port, char *path)
{
    struct sockaddr_in server_addr;
    int opt = 1;

    if (validate_map_path(path) == 84)
        return 84;


    // Initialize server structure
    server->port = port;
    server->root_dir = strdup(path);
    server->nb_clients = 0;

    // Allocate memory for clients and pollfd
    server->clients = malloc(sizeof(client_t) * 100);
    server->fds = malloc(sizeof(struct pollfd) * (100 + 1));
    if (!server->clients || !server->fds) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return 84;
    }

    // Create socket
    server->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->socket_fd < 0) {
        fprintf(stderr, "Error: Socket creation failed\n");
        return 84;
    }

    // Set socket options to reuse address and port
    if (setsockopt(server->socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt,
            sizeof(opt))
        < 0) {
        fprintf(stderr, "Error: setsockopt failed\n");
        return 84;
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind socket
    if (bind(server->socket_fd, (struct sockaddr *) &server_addr,
            sizeof(server_addr))
        < 0) {
        fprintf(stderr, "Error: Bind failed\n");
        return 84;
    }

    // Listen for connections
    if (listen(server->socket_fd, 10) < 0) {
        fprintf(stderr, "Error: Listen failed\n");
        return 84;
    }

    if (load_map_data(server, path) == 84)
        return 84;

    // Configure poll for server socket
    server->fds[0].fd = server->socket_fd;
    server->fds[0].events = POLLIN;

    printf("Jetpack server started on port %d\n", port);
    printf("Root directory: %s\n", path);

    return 0;
}
