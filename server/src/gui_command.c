/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** GUI commands implementation - Fixed version
*/

#include "../inc/my_server.h"

void gui_msz(server_t *server, client_t *client)
{
    char response[64];
    snprintf(response, sizeof(response), "msz %d %d\n", server->width,
        server->height);
    send_response(client, response);
}

void gui_bct(server_t *server, client_t *client, int x, int y)
{
    if (x < 0 || x >= server->width || y < 0 || y >= server->height) {
        send_response(client, "sbp\n");
        return;
    }

    tile_t *tile = get_tile(server, x, y);
    char response[256];

    snprintf(response, sizeof(response), "bct %d %d %d %d %d %d %d %d %d\n", x,
        y, tile->resources[FOOD], tile->resources[LINEMATE],
        tile->resources[DERAUMERE], tile->resources[SIBUR],
        tile->resources[MENDIANE], tile->resources[PHIRAS],
        tile->resources[THYSTAME]);

    send_response(client, response);
}

void gui_mct(server_t *server, client_t *client)
{
    for (int y = 0; y < server->height; y++) {
        for (int x = 0; x < server->width; x++) {
            gui_bct(server, client, x, y);
        }
    }
}

void gui_tna(server_t *server, client_t *client)
{
    for (int i = 0; i < server->nb_teams; i++) {
        char response[256];
        snprintf(response, sizeof(response), "tna %s\n",
            server->teams[i].name);
        send_response(client, response);
    }
}

void gui_ppo(server_t *server, client_t *client, int player_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].player_id == player_id
            && !server->clients[i].is_gui
            && server->clients[i].is_authenticated) {
            client_t *player = &server->clients[i];
            char response[128];
            snprintf(response, sizeof(response), "ppo #%d %d %d %d\n",
                player_id, player->x, player->y, player->orientation);
            send_response(client, response);
            return;
        }
    }

    send_response(client, "sbp\n");
}

void gui_plv(server_t *server, client_t *client, int player_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].player_id == player_id
            && !server->clients[i].is_gui
            && server->clients[i].is_authenticated) {
            client_t *player = &server->clients[i];
            char response[64];
            snprintf(response, sizeof(response), "plv #%d %d\n", player_id,
                player->level);
            send_response(client, response);
            return;
        }
    }

    send_response(client, "sbp\n");
}

void gui_pin(server_t *server, client_t *client, int player_id)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->clients[i].player_id == player_id
            && !server->clients[i].is_gui
            && server->clients[i].is_authenticated) {
            client_t *player = &server->clients[i];
            char response[256];
            snprintf(response, sizeof(response),
                "pin #%d %d %d %d %d %d %d %d %d %d\n", player_id, player->x,
                player->y, player->food_units, player->resources[LINEMATE],
                player->resources[DERAUMERE], player->resources[SIBUR],
                player->resources[MENDIANE], player->resources[PHIRAS],
                player->resources[THYSTAME]);
            send_response(client, response);
            return;
        }
    }

    send_response(client, "sbp\n");
}

void gui_sgt(server_t *server, client_t *client)
{
    char response[32];
    snprintf(response, sizeof(response), "sgt %d\n", server->freq);
    send_response(client, response);
}

void gui_sst(server_t *server, client_t *client, int new_freq)
{
    if (new_freq <= 0) {
        send_response(client, "sbp\n");
        return;
    }

    server->freq = new_freq;
    char response[32];
    snprintf(response, sizeof(response), "sst %d\n", server->freq);
    send_response(client, response);
}

void process_gui_command(server_t *server, client_t *client, char *command)
{
    if (strncmp(command, "msz", 3) == 0) {
        gui_msz(server, client);
    } else if (strncmp(command, "bct ", 4) == 0) {
        int x, y;
        if (sscanf(command + 4, "%d %d", &x, &y) == 2) {
            gui_bct(server, client, x, y);
        } else {
            send_response(client, "sbp\n");
        }
    } else if (strncmp(command, "mct", 3) == 0) {
        gui_mct(server, client);
    } else if (strncmp(command, "tna", 3) == 0) {
        gui_tna(server, client);
    } else if (strncmp(command, "ppo ", 4) == 0) {
        int player_id;
        if (sscanf(command + 4, "%d", &player_id) == 1) {
            gui_ppo(server, client, player_id);
        } else {
            send_response(client, "sbp\n");
        }
    } else if (strncmp(command, "plv ", 4) == 0) {
        int player_id;
        if (sscanf(command + 4, "%d", &player_id) == 1) {
            gui_plv(server, client, player_id);
        } else {
            send_response(client, "sbp\n");
        }
    } else if (strncmp(command, "pin ", 4) == 0) {
        int player_id;
        if (sscanf(command + 4, "%d", &player_id) == 1) {
            gui_pin(server, client, player_id);
        } else {
            send_response(client, "sbp\n");
        }
    } else if (strncmp(command, "sgt", 3) == 0) {
        gui_sgt(server, client);
    } else if (strncmp(command, "sst ", 4) == 0) {
        int new_freq;
        if (sscanf(command + 4, "%d", &new_freq) == 1) {
            gui_sst(server, client, new_freq);
        } else {
            send_response(client, "sbp\n");
        }
    } else {
        send_response(client, "suc\n");
    }
}
