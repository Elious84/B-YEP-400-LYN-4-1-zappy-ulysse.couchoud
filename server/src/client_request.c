/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-myftp-elias.pujol-hering
** File description:
** requet_client
*/

#include "../../include/my_server.h"
#include <stdbool.h>
#include <stdio.h>

static void send_zap_message(int fd) {
    write(fd, "ZAPP\r\n", strlen("ZAPP\r\n"));
}

static void send_coin_message(int fd, int x, int y, int coins) {
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "COIN %d?%d?%d?\r\n", x, y, coins);
    write(fd, buffer, strlen(buffer));
}

static void check_zap(client_t *client, int x, int y) {
    if (client->map_client[y][x] == 'e') {
        client->alive = 0;
        send_zap_message(client->control_fd);
    }
}

static void check_coin(client_t *client, int x, int y) {
    if (client->map_client[y][x] == 'c') {
        client->nb_coins++;
        send_coin_message(client->control_fd, x, y, client->nb_coins);
    }
}

void verif_info(client_t *client, char *arg) {
    int x_map;
    int y_map;
    char* token;

    token = strtok(arg, " ");
    if (token != NULL) {
        x_map = atoi(token);
    }

    // Deuxième élément
    token = strtok(NULL, " ");
    if (token != NULL) {
        y_map = atoi(token);
    }

    printf("x_map :%d\n", x_map);
    printf("y_map :%d\n", y_map);

    check_zap(client, x_map, y_map);
    check_coin(client, x_map, y_map);
}

static void update_map(client_t *client, const char *new_map)
{
    int pos = 0;
    int len = strlen(new_map);

    // Vérifier si map_client est correctement initialisé
    if (!client->map_client) {
        fprintf(stderr, "Error: map_client is not initialized\n");
        return;
    }

    for (int i = 0; i < len; i++) {
        if (new_map[i] != '?') {
            // Vérifier si la position est valide
            if (pos >= client->map_lines) {
                fprintf(stderr, "Error: map_client position out of bounds\n");
                break;
            }

            int line_len = strlen(client->map_client[pos]);
            char *new_line =
                malloc(line_len + 2);// +2 pour le nouveau caractère et '\0'

            if (!new_line) {
                perror("malloc failed");
                exit(1);
            }

            // Copier l'ancienne ligne en décalant d'un caractère
            strcpy(new_line, client->map_client[pos] + 1);
            int new_line_len = strlen(new_line);

            // Ajouter le nouveau caractère à la fin
            new_line[new_line_len] = new_map[i];
            new_line[new_line_len + 1] = '\0';

            // Libérer l'ancienne ligne et mettre à jour le pointeur
            free(client->map_client[pos]);
            client->map_client[pos] = new_line;
            client->col_index = (client->col_index + 1) % client->map_cols;
        } else {
            pos++;
        }
    }
}

static void trim_newline(char *buffer)
{
    int i = 0;

    while (buffer[i] != '\0') {
        if (buffer[i] == '\r' && buffer[i + 1] == '\n') {
            buffer[i] = '\0';
            break;
        }
        i++;
    }
}

void parse_command(char *buffer, char **command, char **arg)
{
    char *space;

    trim_newline(buffer);
    *command = buffer;
    *arg = NULL;
    space = strchr(buffer, ' ');
    if (space) {
        *space = '\0';
        *arg = space + 1;
    }
    for (int j = 0; (*command)[j] != '\0'; j++) {
        (*command)[j] = toupper((*command)[j]);
    }
}

void execute_request(server_t *server, char *command, char *arg,
    client_t *client)
{
    client->command = strdup(command);


    if (server->mode_debug == true) {
        printf("[DEBUG] Command received: %s, Arg: %s\n", command,
            arg ? arg : "NULL");
    }

    if (strcmp(command, "SITUATION") == 0){
        if (server->nb_ready_game == server->nb_clients && client->all_ready == 0 && server->nb_clients > 1) {
            char response[512];
            snprintf(response, sizeof(response), "GAME\r\n");
            write(client->control_fd, response, strlen(response));
        }
        return;
    }

    if (strcmp(command, "MOVE") == 0) {
        if (client->y > 150) {
            client->y -= 7;// Déplacement plus fluide vers le haut
            if (client->y < 150)
                client->y = 150;
            char response[256];
            snprintf(response, sizeof(response), "PLAYER_POS %d %d %d\r\n",
                client->id, client->x, client->y);
            write(client->control_fd, response, strlen(response));
        }
        return;
    }

    if (strcmp(command, "DOWN") == 0) {
        if (client->y < 620) {
            client->y += 7;
            if (client->y > 620)
                client->y = 620;
            char response[256];
            snprintf(response, sizeof(response), "PLAYER_POS %d %d %d\r\n",
                client->id, client->x, client->y);
            write(client->control_fd, response, strlen(response));
        }
        return;
    }

    if (strcmp(command, "UPDATE_MAP") == 0) {
        int rows = 0;
        while (client->map_parsed[rows])
            rows++;
        if (client->total_columns == 0 && client->map_parsed[0])
            client->total_columns = strlen(client->map_parsed[0]);

        char *buffer = malloc((2 * rows) * sizeof(char));
        if (!buffer)
            return;

        int pos = 0;
        for (int i = 0; i < rows; i++) {
            buffer[pos++] = client->map_parsed[i][client->current_column];
            if (i < rows - 1)
                buffer[pos++] = '?';
        }

        buffer[pos] = '?';
        buffer[pos + 1] = '\0';
        client->current_column =
            (client->current_column + 1) % client->total_columns;
        update_map(client, buffer);
        char response[512];
        snprintf(response, sizeof(response), "NEW_MAP %s\r\n", buffer);
        write(client->control_fd, response, strlen(response));
        client->col_index = (client->col_index + 1) % client->map_cols;

        free(buffer);
        return;
    }
    if (strcmp(command, "CONTACT") == 0) {
        verif_info(client, arg);
        return;
    }
    if ((strcmp(command, "READY") == 0) && (client->check == false)) {
        server->nb_ready_game += 1;
        printf("test\n");
        client->check = true;
        return;
    }
    write_clients(client, 500, "Unknown command");
}

static void process_command(server_t *server, client_t *client, char *line)
{
    char *command;
    char *arg;
    if (client->check == false) {

    }
    parse_command(line, &command, &arg);
    execute_request(server, command, arg, client);
}

void client_request(server_t *server, int client_index)
{
    client_t *client = &server->clients[client_index];
    client->id = client_index;

    char read_buffer[512];
    int bytes_read = read(client->control_fd, read_buffer, sizeof(read_buffer) - 1);

    if (bytes_read <= 0) {
        if (bytes_read == 0)
            printf("Client disconnected\n");
        else
            perror("Error reading from socket");

        remove_client(server, client_index);
        return;
    }

    if (client->tcp_buffer_len + bytes_read >= TCP_BUFFER_SIZE) {
        fprintf(stderr, "TCP buffer overflow for client %d\n", client->id);
        remove_client(server, client_index);
        return;
    }

    memcpy(client->tcp_buffer + client->tcp_buffer_len, read_buffer, bytes_read);
    client->tcp_buffer_len += bytes_read;
    client->tcp_buffer[client->tcp_buffer_len] = '\0';

    char *line_start = client->tcp_buffer;
    char *end;

    while ((end = strstr(line_start, "\r\n")) != NULL) {
        *end = '\0';
        process_command(server, client, line_start);
        line_start = end + 2;
    }

    size_t remaining = client->tcp_buffer + client->tcp_buffer_len - line_start;
    memmove(client->tcp_buffer, line_start, remaining);
    client->tcp_buffer_len = remaining;
}
