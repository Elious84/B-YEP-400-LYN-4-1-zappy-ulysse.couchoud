/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** main
*/

#include "../inc/my_server.h"
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <poll.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

void loop_requet(server_t *server)
{
    for (int i = 0; i < server->nb_clients; i++) {
        if (server->fds[i + 1].revents & POLLIN)
            client_request(server, i);
    }
}

int loop_main_container(int *retval, server_t *server)
{
    *retval = poll(server->fds, server->nb_clients + 1, -1);
    if (*retval < 0) {
        if (errno == EINTR)
            return 1;
        fprintf(stderr, "Error: Poll failed\n");
        return -1;
    }
    return 0;
}

int loop_main(int retval, server_t *server)
{
    int status;

    signal(SIGCHLD, SIG_IGN);
    printf("Server running, waiting for connections...\n");
    while (1) {
        status = loop_main_container(&retval, server);
        if (status == -1)
            break;
        if (server->fds[0].revents & POLLIN)
            new_connection_client(server);
        loop_requet(server);
    }
    return 0;
}

void print_usage(char **av) {
    fprintf(stderr, "./zappy_server: invalid option -- '%s'\n", av[0]);
    fprintf(stderr, "USAGE: ./zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq --auto-start on|off --display-eggs true|false\n");
    fprintf(stderr, "        [-v | --verbose]--game_duration time\n");
    fprintf(stderr, "        port            is the port number\n");
    fprintf(stderr, "        width           is the width of the world\n");
    fprintf(stderr, "        height          is the height of the world\n");
    fprintf(stderr, "        nameX           is the name of the team X\n");
    fprintf(stderr, "        clientsNb       is the number of authorized clients per team\n");
    fprintf(stderr, "        freq            is the reciprocal of time unit for execution of actions\n");
    fprintf(stderr, "        auto-start      does the greeting is send automaticly\n");
    fprintf(stderr, "        display-eggs    eggs are visible and destructible\n");
    fprintf(stderr, "        match_duration  is the duration of the match in seconds\n");
}

int parse_args(int ac, char **av, int *port, char **map, bool *debug_mode)
{
    if (ac < 2) {
        print_usage(av);
        return EXIT_FAILURE;
    }
    *port = 0;
    *map = NULL;
    *debug_mode = false;
    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "-p") == 0 && i + 1 < ac) {
            *port = atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-m") == 0 && i + 1 < ac) {
            *map = av[i + 1];
            i++;
        } else if (strcmp(av[i], "-d") == 0) {
            *debug_mode = true;
        } else {
            fprintf(stderr, "Unknown option: %s\n", av[i]);
            return EXIT_FAILURE;
        }
    }
    if (*port <= 0) {
        fprintf(stderr, "Invalid port number\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int main(int ac, char **av)
{
    server_t *server = malloc(sizeof(server_t));
    int port;
    char *path_map;
    int retval;
    bool debug_mode;

    if (parse_args(ac, av, &port, &path_map, &debug_mode) == 84) {
        return 84;
    }
    server->mode_debug = debug_mode;
    retval = setup_server(server, port, path_map);
    if (retval != 0)
        return retval;

    if (loop_main(retval, server) != 0)
        return loop_main(retval, server);

    printf("%s", server->map_data);
    close(server->socket_fd);
    free(server->root_dir);
    free(server->clients);
    free(server->fds);

    return 0;
}
