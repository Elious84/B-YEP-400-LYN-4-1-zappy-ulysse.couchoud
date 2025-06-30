/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** client_command
*/


#include "../inc/my_server.h"

void process_command(server_t *server, client_t *client, char *command)
{
    if (!client->is_authenticated) {
        authenticate_client(server, client, command);
        return;
    }

    if (client->is_gui) {
        process_gui_command(server, client, command);
        return;
    }

    if (client->pending_commands >= MAX_PENDING_COMMANDS) {
        return;
    }

    char *cmd = strtok(command, " ");
    char *args = strtok(NULL, "");

    if (!cmd)
        return;

    double time_unit = 1.0 / server->freq;

    if (strcmp(cmd, "Look") == 0 || strcmp(cmd, "Inventory") == 0
        || strcmp(cmd, "Connect_nbr") == 0) {
        add_command_to_queue(client, cmd, args, 0);
    } else if (strcmp(cmd, "Forward") == 0 || strcmp(cmd, "Right") == 0
        || strcmp(cmd, "Left") == 0 || strcmp(cmd, "Eject") == 0) {
        add_command_to_queue(client, cmd, args, (int)(7 * time_unit));
    } else if (strcmp(cmd, "Take") == 0) {
        if (!args || strlen(args) == 0) {
            send_response(client, "ko\n");
            return;
        }
        add_command_to_queue(client, cmd, args, (int)(7 * time_unit));
    } else if (strcmp(cmd, "Set") == 0) {
        if (!args || strlen(args) == 0) {
            send_response(client, "ko\n");
            return;
        }
        add_command_to_queue(client, cmd, args, (int)(7 * time_unit));
    } else if (strcmp(cmd, "Broadcast") == 0) {
        if (!args || strlen(args) == 0) {
            send_response(client, "ko\n");
            return;
        }
        add_command_to_queue(client, cmd, args, (int)(7 * time_unit));
    } else if (strcmp(cmd, "Fork") == 0) {
        add_command_to_queue(client, cmd, args, (int)(42 * time_unit));
    } else if (strcmp(cmd, "Incantation") == 0) {
        add_command_to_queue(client, cmd, args, (int)(300 * time_unit));
    } else {
        send_response(client, "ko\n");
    }
}

void cmd_look(server_t *server, client_t *client)
{
    char response[4096] = "[";
    int vision_range = get_vision_range(client->level);
    bool first = true;

    for (int distance = 0; distance <= vision_range; distance++) {
        for (int offset = -distance; offset <= distance; offset++) {
            int x = client->x;
            int y = client->y;

            switch (client->orientation) {
                case NORTH:
                    x += offset;
                    y -= distance;
                    break;
                case EAST:
                    x += distance;
                    y += offset;
                    break;
                case SOUTH:
                    x += offset;
                    y += distance;
                    break;
                case WEST:
                    x -= distance;
                    y += offset;
                    break;
            }

            normalize_coordinates(server, &x, &y);
            tile_t *tile = get_tile(server, x, y);

            if (!first) {
                strcat(response, ",");
            }
            first = false;
            for (int i = 0; i < server->nb_clients; i++) {
                if (server->clients[i].x == x && server->clients[i].y == y
                    && !server->clients[i].is_gui
                    && server->clients[i].is_authenticated) {
                    strcat(response, "player ");
                }
            }
            for (int r = 0; r < MAX_RESOURCES; r++) {
                for (int count = 0; count < tile->resources[r]; count++) {
                    strcat(response, resource_to_string(r));
                    strcat(response, " ");
                }
            }
        }
    }
    size_t len = strlen(response);
    if (len > 1 && response[len - 1] == ' ') {
        response[len - 1] = '\0';
    }

    strcat(response, "]\n");
    //printf("Look response: %s", response);
    send_response(client, response);
}

void cmd_inventory(server_t *server __attribute__((unused)), client_t *client)
{
    char response[512];
    snprintf(response, sizeof(response),
        "[food %d, linemate %d, deraumere %d, sibur %d, mendiane %d, phiras %d, thystame %d]\n",
        client->food_units, client->resources[LINEMATE],
        client->resources[DERAUMERE], client->resources[SIBUR],
        client->resources[MENDIANE], client->resources[PHIRAS],
        client->resources[THYSTAME]);
    //printf("Inventory response: %s", response);
    send_response(client, response);
}

void cmd_connect_nbr(server_t *server, client_t *client)
{
    int available_slots = 0;

    for (int i = 0; i < server->nb_teams; i++) {
        if (strcmp(server->teams[i].name, client->team_name) == 0) {
            available_slots = server->teams[i].available_slots;
            break;
        }
    }

    char response[32];
    snprintf(response, sizeof(response), "%d\n", available_slots);
    send_response(client, response);
}

void cmd_forward(server_t *server, client_t *client)
{
    int new_x = client->x;
    int new_y = client->y;

    switch (client->orientation) {
        case NORTH:
            new_y--;
            break;
        case EAST:
            new_x++;
            break;
        case SOUTH:
            new_y++;
            break;
        case WEST:
            new_x--;
            break;
    }

    normalize_coordinates(server, &new_x, &new_y);

    client->x = new_x;
    client->y = new_y;

    send_response(client, "ok\n");
    notify_gui_player_movement(server, client);
}

void cmd_right(server_t *server, client_t *client)
{
    client->orientation = (client->orientation % 4) + 1;
    if (client->orientation > 4)
        client->orientation = 1;

    send_response(client, "ok\n");
    notify_gui_player_movement(server, client);
}

void cmd_left(server_t *server, client_t *client)
{
    client->orientation = client->orientation - 1;
    if (client->orientation < 1)
        client->orientation = 4;

    send_response(client, "ok\n");
    notify_gui_player_movement(server, client);
}

void cmd_broadcast(server_t *server, client_t *client, char *message)
{
    if (!message || strlen(message) == 0) {
        send_response(client, "ko\n");
        return;
    }

    for (int i = 0; i < server->nb_clients; i++) {
        client_t *target = &server->clients[i];
        if (target->is_authenticated && !target->is_gui && target != client) {
            int direction = calculate_sound_direction(server, client, target);
            char broadcast_msg[512];
            snprintf(broadcast_msg, sizeof(broadcast_msg), "message %d, %s\n",
                direction, message);
            //printf("Broadcasting to client %d: %s", target->player_id, broadcast_msg);
            send_response(target, broadcast_msg);
        }
    }

    notify_gui_broadcast(server, client, message);
    send_response(client, "ok\n");
}

void cmd_fork(server_t *server, client_t *client)
{
    // Créer un œuf pour l'équipe
    for (int i = 0; i < server->nb_teams; i++) {
        if (strcmp(server->teams[i].name, client->team_name) == 0) {
            server->teams[i].available_slots++;
            break;
        }
    }

    notify_gui_fork(server, client);
    send_response(client, "ok\n");
}

void cmd_eject(server_t *server, client_t *client)
{
    bool ejected_someone = false;

    for (int i = 0; i < server->nb_clients; i++) {
        client_t *target = &server->clients[i];
        if (target != client && target->x == client->x
            && target->y == client->y && !target->is_gui
            && target->is_authenticated) {

            int new_x = target->x;
            int new_y = target->y;

            switch (client->orientation) {
                case NORTH:
                    new_y--;
                    break;
                case EAST:
                    new_x++;
                    break;
                case SOUTH:
                    new_y++;
                    break;
                case WEST:
                    new_x--;
                    break;
            }

            normalize_coordinates(server, &new_x, &new_y);
            target->x = new_x;
            target->y = new_y;

            char eject_msg[32];
            int eject_direction = client->orientation;
            snprintf(eject_msg, sizeof(eject_msg), "eject: %d\n",
                eject_direction);
            send_response(target, eject_msg);

            notify_gui_expulsion(server, target->player_id);
            notify_gui_player_movement(server, target);

            ejected_someone = true;
        }
    }

    send_response(client, ejected_someone ? "ok\n" : "ko\n");
}

void cmd_take(server_t *server, client_t *client, char *object)
{
    if (!object) {
        send_response(client, "ko\n");
        return;
    }

    resource_t resource = string_to_resource(object);
    if (resource == MAX_RESOURCES) {
        send_response(client, "ko\n");
        return;
    }

    tile_t *tile = get_tile(server, client->x, client->y);

    if (resource == FOOD) {
        if (tile->resources[FOOD] > 0) {
            tile->resources[FOOD]--;
            client->food_units++;
            send_response(client, "ok\n");
            notify_gui_resource_collect(server, client, resource);
            notify_gui_tile_content(server, client->x, client->y);
        } else {
            send_response(client, "ko\n");
        }
    } else {
        if (tile->resources[resource] > 0) {
            tile->resources[resource]--;
            client->resources[resource]++;
            send_response(client, "ok\n");
            notify_gui_resource_collect(server, client, resource);
            notify_gui_tile_content(server, client->x, client->y);
        } else {
            send_response(client, "ko\n");
        }
    }
}

void cmd_set(server_t *server, client_t *client, char *object)
{
    if (!object) {
        send_response(client, "ko\n");
        return;
    }

    resource_t resource = string_to_resource(object);
    if (resource == MAX_RESOURCES) {
        send_response(client, "ko\n");
        return;
    }

    tile_t *tile = get_tile(server, client->x, client->y);

    if (resource == FOOD) {
        if (client->food_units > 0) {
            client->food_units--;
            tile->resources[FOOD]++;
            send_response(client, "ok\n");
            notify_gui_resource_drop(server, client, resource);
            notify_gui_tile_content(server, client->x, client->y);
        } else {
            send_response(client, "ko\n");
        }
    } else {
        if (client->resources[resource] > 0) {
            client->resources[resource]--;
            tile->resources[resource]++;
            send_response(client, "ok\n");
            notify_gui_resource_drop(server, client, resource);
            notify_gui_tile_content(server, client->x, client->y);
        } else {
            send_response(client, "ko\n");
        }
    }
}

void cmd_incantation(server_t *server, client_t *client)
{
    start_incantation(server, client);
}