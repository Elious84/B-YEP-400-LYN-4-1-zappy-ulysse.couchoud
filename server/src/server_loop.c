/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** server_loop - Version corrigée selon PDF
*/

#include "../inc/my_server.h"

void run_server(server_t *server)
{
    printf("Server running on port %d\n", server->port);

    while (server->game_running) {
        int poll_count = poll(server->fds, server->nb_clients + 1, 1000);

        if (poll_count < 0) {
            perror("poll");
            break;
        }

        // Gérer les nouvelles connexions
        if (server->fds[0].revents & POLLIN) {
            handle_new_connection(server);
        }

        // Gérer les requêtes des clients existants
        for (int i = 1; i <= server->nb_clients; i++) {
            if (server->fds[i].revents & POLLIN) {
                handle_client_request(server, i - 1);
            }
        }

        // Exécuter les commandes en attente
        execute_pending_commands(server);

        // Mettre à jour l'état du jeu
        update_game_state(server);
    }

    printf("Server shutting down...\n");
}

void handle_new_connection(server_t *server)
{
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd;

    client_fd = accept(server->socket_fd, (struct sockaddr *) &client_addr,
        &client_len);
    if (client_fd < 0) {
        perror("accept");
        return;
    }

    if (server->nb_clients >= MAX_CLIENTS) {
        printf("Maximum clients reached, rejecting connection\n");
        close(client_fd);
        return;
    }

    // Initialiser le nouveau client
    client_t *client = &server->clients[server->nb_clients];
    memset(client, 0, sizeof(client_t));
    client->fd = client_fd;
    client->player_id = server->next_player_id++;
    client->x = rand() % server->width;
    client->y = rand() % server->height;
    client->orientation = (orientation_t) (rand() % 4 + 1);
    client->level = 1;
    client->food_units = 10; // PDF page 8: 10 unités de vie au début
    client->last_food_time = time(NULL);
    client->is_authenticated = false;
    client->is_gui = false;
    client->is_busy = false;
    client->pending_commands = 0;
    client->command_queue = NULL;
    client->tcp_buffer_len = 0;
    memset(client->tcp_buffer, 0, TCP_BUFFER_SIZE);
    memset(client->resources, 0, sizeof(client->resources));

    // Ajouter aux structures de polling
    server->fds[server->nb_clients + 1].fd = client_fd;
    server->fds[server->nb_clients + 1].events = POLLIN;
    server->nb_clients++;

    // CORRECTION: Envoyer le message de bienvenue selon PDF page 10
    send_response(client, "WELCOME\n");

    printf("New client connected (fd: %d, id: %d) at (%d, %d)\n", client_fd,
        client->player_id, client->x, client->y);
}

void handle_client_request(server_t *server, int client_index)
{
    client_t *client = &server->clients[client_index];
    char buffer[TCP_BUFFER_SIZE];
    ssize_t bytes_read;

    bytes_read = recv(client->fd, buffer, sizeof(buffer) - 1, 0);

    if (bytes_read <= 0) {
        if (bytes_read == 0) {
            printf("Client %d disconnected\n", client->player_id);
        } else {
            perror("recv");
        }
        remove_client(server, client_index);
        return;
    }

    buffer[bytes_read] = '\0';

    // Vérifier l'espace disponible dans le buffer TCP
    size_t remaining = TCP_BUFFER_SIZE - client->tcp_buffer_len - 1;
    if (bytes_read > (ssize_t) remaining) {
        bytes_read = remaining;
        buffer[bytes_read] = '\0';
    }

    // Ajouter au buffer du client
    strncat(client->tcp_buffer, buffer, bytes_read);
    client->tcp_buffer_len += bytes_read;

    // Traiter les lignes complètes
    char *line_start = client->tcp_buffer;
    char *line_end;

    while ((line_end = strchr(line_start, '\n')) != NULL) {
        *line_end = '\0';

        // Supprimer le retour chariot si présent
        if (line_end > line_start && *(line_end - 1) == '\r') {
            *(line_end - 1) = '\0';
        }

        // Traiter la commande si elle n'est pas vide
        if (strlen(line_start) > 0) {
            process_command(server, client, line_start);
        }

        line_start = line_end + 1;
    }

    // Déplacer les données restantes au début du buffer
    size_t remaining_len = strlen(line_start);
    if (remaining_len > 0) {
        memmove(client->tcp_buffer, line_start, remaining_len + 1);
        client->tcp_buffer_len = remaining_len;
    } else {
        client->tcp_buffer[0] = '\0';
        client->tcp_buffer_len = 0;
    }
}

void remove_client(server_t *server, int client_index)
{
    client_t *client = &server->clients[client_index];

    // Libérer la file de commandes
    command_t *cmd = client->command_queue;
    while (cmd) {
        command_t *next = cmd->next;
        if (cmd->cmd)
            free(cmd->cmd);
        if (cmd->args)
            free(cmd->args);
        free(cmd);
        cmd = next;
    }

    // Notifier les GUI et mettre à jour les équipes
    if (client->is_authenticated && !client->is_gui) {
        notify_gui_player_death(server, client->player_id);

        for (int j = 0; j < server->nb_teams; j++) {
            if (client->team_name
                && strcmp(server->teams[j].name, client->team_name) == 0) {
                server->teams[j].connected_clients--;
                server->teams[j].available_slots++;
                break;
            }
        }
    }

    // Libérer la mémoire
    if (client->team_name) {
        free(client->team_name);
    }

    close(client->fd);

    // Décaler tous les clients suivants
    for (int i = client_index; i < server->nb_clients - 1; i++) {
        server->clients[i] = server->clients[i + 1];
        server->fds[i + 1] = server->fds[i + 2];
    }

    server->nb_clients--;
    printf("Client removed (index: %d)\n", client_index);
}

void execute_pending_commands(server_t *server)
{
    time_t current_time = time(NULL);

    for (int i = 0; i < server->nb_clients; i++) {
        client_t *client = &server->clients[i];

        // Vérifier si une incantation se termine
        if (client->is_busy && current_time >= client->action_end_time) {
            client_t *participants[MAX_CLIENTS];
            int num_participants = 0;

            // Rassembler tous les participants de l'incantation
            for (int j = 0; j < server->nb_clients; j++) {
                client_t *other = &server->clients[j];
                if (other->incantation_initiator_x
                        == client->incantation_initiator_x
                    && other->incantation_initiator_y
                        == client->incantation_initiator_y
                    && other->incantation_level == client->incantation_level
                    && !other->is_gui && other->is_authenticated
                    && other->is_busy
                    && other->action_end_time == client->action_end_time) {
                    participants[num_participants] = other;
                    num_participants++;
                }
            }

            if (num_participants > 0) {
                complete_incantation(server, participants, num_participants);
            } else {
                client->is_busy = false;
            }
        }

        // CORRECTION: Exécuter les commandes normales seulement si pas occupé
        if (!client->is_busy && client->command_queue) {
            command_t *cmd = client->command_queue;
            if (current_time >= cmd->execution_time) {
                client->command_queue = cmd->next;
                client->pending_commands--;

                // Exécuter la commande appropriée
                if (strcmp(cmd->cmd, "Forward") == 0) {
                    cmd_forward(server, client);
                } else if (strcmp(cmd->cmd, "Right") == 0) {
                    cmd_right(server, client);
                } else if (strcmp(cmd->cmd, "Left") == 0) {
                    cmd_left(server, client);
                } else if (strcmp(cmd->cmd, "Look") == 0) {
                    cmd_look(server, client);
                } else if (strcmp(cmd->cmd, "Inventory") == 0) {
                    cmd_inventory(server, client);
                } else if (strcmp(cmd->cmd, "Broadcast") == 0) {
                    cmd_broadcast(server, client, cmd->args);
                } else if (strcmp(cmd->cmd, "Connect_nbr") == 0) {
                    cmd_connect_nbr(server, client);
                } else if (strcmp(cmd->cmd, "Fork") == 0) {
                    cmd_fork(server, client);
                } else if (strcmp(cmd->cmd, "Eject") == 0) {
                    cmd_eject(server, client);
                } else if (strcmp(cmd->cmd, "Take") == 0) {
                    cmd_take(server, client, cmd->args);
                } else if (strcmp(cmd->cmd, "Set") == 0) {
                    cmd_set(server, client, cmd->args);
                } else if (strcmp(cmd->cmd, "Incantation") == 0) {
                    start_incantation(server, client);
                } else {
                    send_response(client, "ko\n");
                }

                // Libérer la mémoire de la commande
                if (cmd->cmd)
                    free(cmd->cmd);
                if (cmd->args)
                    free(cmd->args);
                free(cmd);
            }
        }
    }
}

void update_game_state(server_t *server)
{
    static time_t last_food_check = 0;
    static time_t last_spawn_time = 0;
    static int spawn_counter = 0;
    time_t current_time = time(NULL);

    if (last_food_check == 0)
        last_food_check = current_time;
    if (last_spawn_time == 0)
        last_spawn_time = current_time;

    // CORRECTION: Consommation de nourriture toutes les 126/freq secondes (PDF page 3)
    double food_interval = 126.0 / server->freq;
    if (difftime(current_time, last_food_check) >= food_interval) {
        for (int i = 0; i < server->nb_clients; i++) {
            client_t *client = &server->clients[i];
            if (client->is_authenticated && !client->is_gui) {
                if (difftime(current_time, client->last_food_time)
                    >= food_interval) {
                    if (client->food_units > 0) {
                        client->food_units--;
                        client->last_food_time = current_time;
                        printf("Player %d consumed food, remaining: %d\n",
                            client->player_id, client->food_units);
                    } else {
                        // Mort par faim
                        send_response(client, "dead\n");
                        printf("Player %d died of starvation\n",
                            client->player_id);
                        remove_client(server, i);
                        i--; // Ajuster l'index après suppression
                        continue;
                    }
                }
            }
        }
        last_food_check = current_time;
    }

    // CORRECTION: Génération de ressources toutes les 20/freq secondes (PDF page 3)
    // Mais seulement si des joueurs sont connectés et de manière contrôlée
    double spawn_interval = 20.0 / server->freq;
    if (difftime(current_time, last_spawn_time) >= spawn_interval) {
        spawn_periodic_resources(server);
        last_spawn_time = current_time;
        spawn_counter++;

        // Notifier les GUI du contenu des cases modifiées
        if (spawn_counter % 3 == 0) { // Moins fréquent
            for (int i = 0; i < server->nb_clients; i++) {
                if (server->clients[i].is_gui && server->clients[i].is_authenticated) {
                    // Seulement notifier quelques cases au hasard pour éviter le spam
                    for (int j = 0; j < 5; j++) {
                        int x = rand() % server->width;
                        int y = rand() % server->height;
                        notify_gui_tile_content(server, x, y);
                    }
                }
            }
        }
    }
}