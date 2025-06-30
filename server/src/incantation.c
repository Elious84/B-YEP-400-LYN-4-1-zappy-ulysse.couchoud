/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** incantation
*/

#include "../inc/my_server.h"

static const int INCANTATION_REQUIREMENTS[8][8] = {
    {1, 1, 1, 0, 0, 0, 0, 0},// Level 1->2
    {2, 1, 1, 1, 0, 0, 0, 0},// Level 2->3
    {2, 2, 0, 1, 0, 2, 0, 0},// Level 3->4
    {4, 1, 1, 2, 0, 1, 0, 0},// Level 4->5
    {4, 1, 2, 1, 3, 0, 0, 0},// Level 5->6
    {6, 1, 2, 3, 0, 1, 0, 0},// Level 6->7
    {6, 2, 2, 2, 2, 2, 1, 0},// Level 7->8
    {0, 0, 0, 0, 0, 0, 0, 0} // Level 8 (max)
};

bool check_incantation_requirements(server_t *server, client_t *client,
    client_t **participants, int *num_participants)
{
    if (client->level >= 8) {
        return false;
    }

    int level = client->level;
    int req_players = INCANTATION_REQUIREMENTS[level - 1][0];
    int req_linemate = INCANTATION_REQUIREMENTS[level - 1][1];
    int req_deraumere = INCANTATION_REQUIREMENTS[level - 1][2];
    int req_sibur = INCANTATION_REQUIREMENTS[level - 1][3];
    int req_mendiane = INCANTATION_REQUIREMENTS[level - 1][4];
    int req_phiras = INCANTATION_REQUIREMENTS[level - 1][5];
    int req_thystame = INCANTATION_REQUIREMENTS[level - 1][6];

    // Compter les participants valides
    //if pour ne pas remettre a zero quand on vérifie les participants a la fin de l'incantation
    if (!client->is_busy && client->is_authenticated && !client->is_gui)
        *num_participants = 0;
    for (int i = 0; i < server->nb_clients; i++) {
        client_t *other = &server->clients[i];
        if (other->x == client->x && other->y == client->y
            && other->level == client->level && !other->is_gui
            && other->is_authenticated && !other->is_busy) {
            participants[*num_participants] = other;
            (*num_participants)++;
        }
    }

    if (*num_participants < req_players) {
        return false;
    }
    tile_t *tile = get_tile(server, client->x, client->y);
    if (tile->resources[LINEMATE] < req_linemate
        || tile->resources[DERAUMERE] < req_deraumere
        || tile->resources[SIBUR] < req_sibur
        || tile->resources[MENDIANE] < req_mendiane
        || tile->resources[PHIRAS] < req_phiras
        || tile->resources[THYSTAME] < req_thystame) {
        return false;
    }

    return true;
}

void start_incantation(server_t *server, client_t *client)
{
    client_t *participants[MAX_CLIENTS];
    int num_participants = 0;

    if (!check_incantation_requirements(server, client, participants,
            &num_participants)) {
        send_response(client, "ko\n");
        return;
    }

    time_t end_time = time(NULL) + (300 / server->freq);

    for (int i = 0; i < num_participants; i++) {
        participants[i]->is_busy = true;
        participants[i]->action_end_time = end_time;
        participants[i]->incantation_initiator_x = client->x;
        participants[i]->incantation_initiator_y = client->y;
        participants[i]->incantation_level = client->level;
    }

    char response[64];
    snprintf(response, sizeof(response), "Elevation underway\n");
    for (int i = 0; i < num_participants; i++) {
        send_response(participants[i], response);
    }

    notify_gui_incantation_start(server, client->x, client->y, client->level,
        participants, num_participants);
}

void complete_incantation(server_t *server, client_t **participants,
    int num_participants)
{
    if (num_participants == 0)
        return;

    client_t *initiator = participants[0];
    int valid_participants = 0;
    client_t *valid_list[MAX_CLIENTS];

    for (int i = 0; i < num_participants; i++) {
        if (participants[i]->x == initiator->incantation_initiator_x
            && participants[i]->y == initiator->incantation_initiator_y
            && participants[i]->level == initiator->incantation_level
            && participants[i]->is_authenticated && !participants[i]->is_gui) {
            valid_list[valid_participants++] = participants[i];
        }
    }

    if (!check_incantation_requirements(server, initiator, valid_list,
            &valid_participants)) {
        for (int i = 0; i < num_participants; i++) {
            send_response(participants[i], "ko\n");
            participants[i]->is_busy = false;
        }

        notify_gui_incantation_end(server, initiator->incantation_initiator_x,
            initiator->incantation_initiator_y, 0);
        return;
    }
    int level = initiator->incantation_level;
    tile_t *tile = get_tile(server, initiator->incantation_initiator_x,
        initiator->incantation_initiator_y);

    tile->resources[LINEMATE] -= INCANTATION_REQUIREMENTS[level - 1][1];
    tile->resources[DERAUMERE] -= INCANTATION_REQUIREMENTS[level - 1][2];
    tile->resources[SIBUR] -= INCANTATION_REQUIREMENTS[level - 1][3];
    tile->resources[MENDIANE] -= INCANTATION_REQUIREMENTS[level - 1][4];
    tile->resources[PHIRAS] -= INCANTATION_REQUIREMENTS[level - 1][5];
    tile->resources[THYSTAME] -= INCANTATION_REQUIREMENTS[level - 1][6];

    for (int i = 0; i < valid_participants; i++) {
        valid_list[i]->level++;
        valid_list[i]->is_busy = false;

        char response[64];
        snprintf(response, sizeof(response), "Current level: %d\n",
            valid_list[i]->level);
        send_response(valid_list[i], response);

        notify_gui_level_change(server, valid_list[i]);
    }

    notify_gui_incantation_end(server, initiator->incantation_initiator_x,
        initiator->incantation_initiator_y, 1);

    notify_gui_tile_content(server, initiator->incantation_initiator_x,
        initiator->incantation_initiator_y);

    check_win_condition(server);
}

void check_win_condition(server_t *server)
{
    for (int team_idx = 0; team_idx < server->nb_teams; team_idx++) {
        int level_8_count = 0;

        for (int i = 0; i < server->nb_clients; i++) {
            client_t *client = &server->clients[i];
            if (client->is_authenticated && !client->is_gui
                && client->team_name && client->level >= 8
                && strcmp(client->team_name, server->teams[team_idx].name)
                    == 0) {
                level_8_count++;
            }
        }

        if (level_8_count >= 6) {
            server->game_running = false;

            for (int i = 0; i < server->nb_clients; i++) {
                if (server->clients[i].is_gui) {
                    char win_msg[128];
                    snprintf(win_msg, sizeof(win_msg), "seg %s\n",
                        server->teams[team_idx].name);
                    send_response(&server->clients[i], win_msg);
                }
            }

            printf("Game won by team: %s\n", server->teams[team_idx].name);
            break;
        }
    }
}
