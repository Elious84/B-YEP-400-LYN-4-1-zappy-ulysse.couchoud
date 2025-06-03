/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-myftp-elias.pujol-hering
** File description:
** remove_client
*/

#include "../../include/my_server.h"

void remove_client(server_t *server, int client_index)
{
    client_t *client = &server->clients[client_index];

    close(client->control_fd);
    if (client->data_fd != -1)
        close(client->data_fd);
    if (client->data_socket != -1)
        close(client->data_socket);
    for (int i = client_index + 1; i < server->nb_clients; i++) {
        server->clients[i - 1] = server->clients[i];
        server->fds[i] = server->fds[i + 1];
    }
    server->nb_clients = server->nb_clients - 1;
    if (server->mode_debug == true) {
        printf("Client disconnected, total clients: %d\n", server->nb_clients);
    }
}
