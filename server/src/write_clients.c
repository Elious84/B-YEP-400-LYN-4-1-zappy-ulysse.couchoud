/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-myftp-elias.pujol-hering
** File description:
** write_clients
*/


#include "../../include/my_server.h"


void write_clients(client_t *client, int code, char *message)
{
    char c_message[200];

    snprintf(c_message, 200, "%d %s%s", code, message, "\r\n");
    write(client->control_fd, c_message, strlen(c_message));
}
