/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** server_utils
*/

#include "../inc/my_server.h"
#include <math.h>

void authenticate_client(server_t *server, client_t *client, char *team_name)
{
    if (!team_name || strlen(team_name) == 0) {
        send_response(client, "ko\n");
        return;
    }

    if (strcmp(team_name, "GRAPHIC") == 0) {
        client->is_gui = true;
        client->is_authenticated = true;
        client->team_name = strdup("GRAPHIC");

        gui_msz(server, client);
        gui_sgt(server, client);
        gui_mct(server, client);
        gui_tna(server, client);

        for (int i = 0; i < server->nb_clients; i++) {
            client_t *player = &server->clients[i];
            if (player->is_authenticated && !player->is_gui) {
                char msg[256];
                snprintf(msg, sizeof(msg), "pnw #%d %d %d %d %d %s\n",
                    player->player_id, player->x, player->y,
                    player->orientation, player->level, player->team_name);
                send_response(client, msg);
            }
        }

        printf("GUI client authenticated\n");
        return;
    }

    team_t *team = NULL;
    for (int i = 0; i < server->nb_teams; i++) {
        if (strcmp(server->teams[i].name, team_name) == 0) {
            team = &server->teams[i];
            break;
        }
    }

    if (!team) {
        send_response(client, "ko\n");
        return;
    }

    if (team->available_slots <= 0) {
        send_response(client, "ko\n");
        return;
    }

    client->is_authenticated = true;
    client->team_name = strdup(team_name);
    team->connected_clients++;
    team->available_slots--;

    char response[128];
    snprintf(response, sizeof(response), "%d\n", team->available_slots);
    send_response(client, response);

    snprintf(response, sizeof(response), "%d %d\n", server->width,
        server->height);
    send_response(client, response);

    notify_gui_player_connection(server, client);

    printf("Player %d authenticated for team %s\n", client->player_id,
        team_name);
}

void send_response(client_t *client, const char *response)
{
    if (client->fd < 0)
        return;

    ssize_t bytes_sent = send(client->fd, response, strlen(response), MSG_NOSIGNAL);
    if (bytes_sent < 0 && errno != EPIPE && errno != ECONNRESET) {
        perror("send");
    }
}

void add_command_to_queue(client_t *client, char *cmd, char *args, int execution_delay)
{
    command_t *new_cmd = malloc(sizeof(command_t));
    if (!new_cmd) {
        perror("malloc");
        return;
    }

    new_cmd->cmd = strdup(cmd);
    new_cmd->args = args ? strdup(args) : NULL;
    new_cmd->execution_time = time(NULL) + execution_delay;
    new_cmd->next = NULL;

    if (!client->command_queue) {
        client->command_queue = new_cmd;
    } else {
        command_t *current = client->command_queue;
        while (current->next) {
            current = current->next;
        }
        current->next = new_cmd;
    }

    client->pending_commands++;
}

resource_t string_to_resource(const char *str)
{
    if (!str)
        return MAX_RESOURCES;

    if (strcmp(str, "food") == 0)
        return FOOD;
    if (strcmp(str, "linemate") == 0)
        return LINEMATE;
    if (strcmp(str, "deraumere") == 0)
        return DERAUMERE;
    if (strcmp(str, "sibur") == 0)
        return SIBUR;
    if (strcmp(str, "mendiane") == 0)
        return MENDIANE;
    if (strcmp(str, "phiras") == 0)
        return PHIRAS;
    if (strcmp(str, "thystame") == 0)
        return THYSTAME;

    return MAX_RESOURCES;
}

const char *resource_to_string(resource_t resource)
{
    switch (resource) {
        case FOOD: return "food";
        case LINEMATE: return "linemate";
        case DERAUMERE: return "deraumere";
        case SIBUR: return "sibur";
        case MENDIANE: return "mendiane";
        case PHIRAS: return "phiras";
        case THYSTAME: return "thystame";
        default: return "unknown";
    }
}

int get_vision_range(int level)
{
    return level;
}

int calculate_sound_direction(server_t *server, client_t *sender, client_t *receiver)
{
    if (sender->x == receiver->x && sender->y == receiver->y)
        return 0;

    int dx = sender->x - receiver->x;
    int dy = sender->y - receiver->y;

    if (abs(dx) > server->width / 2) {
        if (dx > 0)
            dx = dx - server->width;
        else
            dx = dx + server->width;
    }
    if (abs(dy) > server->height / 2) {
        if (dy > 0)
            dy = dy - server->height;
        else
            dy = dy + server->height;
    }

    double angle = atan2(-dy, dx);
    double receiver_angle = 0;
    switch (receiver->orientation) {
        case NORTH: receiver_angle = M_PI / 2; break;
        case EAST: receiver_angle = 0; break;
        case SOUTH: receiver_angle = -M_PI / 2; break;
        case WEST: receiver_angle = M_PI; break;
    }
    angle -= receiver_angle;
    while (angle < 0)
        angle += 2 * M_PI;
    while (angle >= 2 * M_PI)
        angle -= 2 * M_PI;
    int direction = (int)((angle + M_PI / 8) / (M_PI / 4)) % 8 + 1;

    return direction;
}