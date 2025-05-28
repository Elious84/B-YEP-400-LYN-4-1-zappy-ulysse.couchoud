// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <poll.h>

static void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq\n", prog_name);
    fprintf(stderr, "  -p port: port number\n");
    fprintf(stderr, "  -x width: world width\n");
    fprintf(stderr, "  -y height: world height\n");
    fprintf(stderr, "  -n name1 name2 ...: team names\n");
    fprintf(stderr, "  -c clientsNb: number of clients authorized per team\n");
    fprintf(stderr, "  -f freq: reciprocal of time unit for execution of actions\n");
}

int parse_args(int argc, char **argv, struct server_config *config) {
    int opt;
    int team_count = 0;

    // Set default values
    config->port = 4242;
    config->width = 10;
    config->height = 10;
    config->clients_per_team = 3;
    config->freq = 100;
    config->team_count = 0;

    while ((opt = getopt(argc, argv, "p:x:y:n:c:f:")) != -1) {
        switch (opt) {
            case 'p':
                config->port = atoi(optarg);
                break;
            case 'x':
                config->width = atoi(optarg);
                break;
            case 'y':
                config->height = atoi(optarg);
                break;
            case 'n':
                // Handle team names
                while (optind < argc && argv[optind][0] != '-') {
                    if (team_count >= MAX_TEAMS) {
                        fprintf(stderr, "Too many teams (maximum %d)\n", MAX_TEAMS);
                        return -1;
                    }
                    if (strlen(argv[optind]) >= MAX_TEAM_NAME) {
                        fprintf(stderr, "Team name too long (maximum %d characters)\n", MAX_TEAM_NAME - 1);
                        return -1;
                    }
                    strncpy(config->team_names[team_count], argv[optind], MAX_TEAM_NAME - 1);
                    config->team_names[team_count][MAX_TEAM_NAME - 1] = '\0';
                    team_count++;
                    optind++;
                }
                optind--; // Adjust for the next getopt call
                break;
            case 'c':
                config->clients_per_team = atoi(optarg);
                break;
            case 'f':
                config->freq = atoi(optarg);
                break;
            default:
                print_usage(argv[0]);
                return -1;
        }
    }

    config->team_count = team_count;

    // Validate configuration
    if (config->port <= 0 || config->width <= 0 || config->height <= 0 ||
        config->clients_per_team <= 0 || config->freq <= 0 || config->team_count == 0) {
        fprintf(stderr, "Invalid configuration values\n");
        print_usage(argv[0]);
        return -1;
    }

    return 0;
}

int server_run(struct server_config *config) {
    printf("Server running on port %d, map %dx%d\n", config->port, config->width, config->height);
    printf("Teams: ");
    for (int i = 0; i < config->team_count; i++) {
        printf("%s%s", config->team_names[i], i < config->team_count - 1 ? ", " : "\n");
    }
    printf("Clients per team: %d, Frequency: %d\n", config->clients_per_team, config->freq);

    // Create game map
    struct map *game_map = map_create(config->width, config->height);
    if (!game_map) return 84;
    map_spawn_resources(game_map);

    // Setup server socket
    int server_fd = setup_server_socket(config->port);
    if (server_fd < 0) {
        fprintf(stderr, "Failed to setup server socket\n");
        map_destroy(game_map);
        return 84;
    }

    // Main game loop
    struct pollfd fds[MAX_CONNECTIONS];
    int nfds = 1;
    fds[0].fd = server_fd;
    fds[0].events = POLLIN;

    printf("Server ready for connections...\n");

    while (1) {
        int ready = poll(fds, nfds, 1000 / config->freq);
        if (ready < 0) {
            perror("poll");
            break;
        }

        // Check for new connections
        if (fds[0].revents & POLLIN) {
            int client_fd = accept_new_client(server_fd);
            if (client_fd >= 0 && nfds < MAX_CONNECTIONS) {
                fds[nfds].fd = client_fd;
                fds[nfds].events = POLLIN;
                nfds++;
                printf("New client connected (fd: %d)\n", client_fd);
            }
        }

        // Handle existing clients
        for (int i = 1; i < nfds; i++) {
            if (fds[i].revents & POLLIN) {
                if (handle_client(fds[i].fd) < 0) {
                    close(fds[i].fd);
                    fds[i] = fds[nfds - 1];
                    nfds--;
                    i--;
                }
            }
        }
    }

    // Cleanup
    for (int i = 0; i < nfds; i++) {
        close(fds[i].fd);
    }
    map_destroy(game_map);
    return 0;
}