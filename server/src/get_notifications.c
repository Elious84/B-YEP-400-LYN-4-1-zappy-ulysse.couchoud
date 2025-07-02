/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** GUI event notifications - Fixed version
*/

#include "../inc/my_server.h"

void notify_gui_player_connection(server_t *server, client_t *client)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[256];
            snprintf(msg, sizeof(msg), "pnw #%d %d %d %d %d %s\n",
                client->player_id, client->x, client->y, client->orientation,
                client->level, client->team_name);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_player_movement(server_t *server, client_t *client)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[128];
            snprintf(msg, sizeof(msg), "ppo #%d %d %d %d\n", client->player_id,
                client->x, client->y, client->orientation);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_player_death(server_t *server, int player_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "pdi #%d\n", player_id);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_resource_drop(server_t *server, client_t *client,
    resource_t resource)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "pdr #%d %d\n", client->player_id,
                resource);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_resource_collect(server_t *server, client_t *client,
    resource_t resource)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "pgt #%d %d\n", client->player_id,
                resource);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_broadcast(server_t *server, client_t *client, char *message)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[512];
            snprintf(msg, sizeof(msg), "pbc #%d %s\n", client->player_id,
                message);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_expulsion(server_t *server, int player_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "pex #%d\n", player_id);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_fork(server_t *server, client_t *client)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "pfk #%d\n", client->player_id);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_tile_content(server_t *server, int x, int y)
{
    tile_t *tile = get_tile(server, x, y);

    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[256];
            snprintf(msg, sizeof(msg), "bct %d %d %d %d %d %d %d %d %d\n", x,
                y, tile->resources[FOOD], tile->resources[LINEMATE],
                tile->resources[DERAUMERE], tile->resources[SIBUR],
                tile->resources[MENDIANE], tile->resources[PHIRAS],
                tile->resources[THYSTAME]);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_incantation_start(server_t *server, int x, int y, int level,
    client_t **participants, int num_participants)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[512];
            snprintf(msg, sizeof(msg), "pic %d %d %d", x, y, level);

            for (int j = 0; j < num_participants; j++) {
                char player_id[16];
                snprintf(player_id, sizeof(player_id), " #%d",
                    participants[j]->player_id);
                strcat(msg, player_id);
            }
            strcat(msg, "\n");
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_incantation_end(server_t *server, int x, int y, int result)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "pie %d %d %d\n", x, y, result);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_level_change(server_t *server, client_t *client)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "plv #%d %d\n", client->player_id,
                client->level);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_egg_laid(server_t *server, int egg_id, int player_id, int x,
    int y)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "enw #%d #%d %d %d\n", egg_id,
                player_id, x, y);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_egg_hatched(server_t *server, int egg_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "eht #%d\n", egg_id);
            send_response(&server->clients[i], msg);
        }
    }
}

void notify_gui_egg_died(server_t *server, int egg_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
            char msg[64];
            snprintf(msg, sizeof(msg), "edi #%d\n", egg_id);
            send_response(&server->clients[i], msg);
        }
    }
}
