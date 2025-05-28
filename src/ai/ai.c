// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "ai.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

static struct ai_state state = {0};
static int server_fd = -1;

static void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s -p port -n name -h machine\n", prog_name);
    fprintf(stderr, "  -p port: port number\n");
    fprintf(stderr, "  -n name: team name\n");
    fprintf(stderr, "  -h machine: machine name (localhost by default)\n");
}

int ai_init(int argc, char **argv) {
    int opt;
    int port = 4242;
    char *host = "localhost";

    while ((opt = getopt(argc, argv, "p:n:h:")) != -1) {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                break;
            case 'n':
                state.team_name = strdup(optarg);
                break;
            case 'h':
                host = optarg;
                break;
            default:
                print_usage(argv[0]);
                return -1;
        }
    }

    if (!state.team_name) {
        fprintf(stderr, "Team name is required\n");
        print_usage(argv[0]);
        return -1;
    }

    printf("Connecting to server %s:%d as team %s\n", host, port, state.team_name);

    // Initialize state
    state.level = 1;
    state.x = 0;
    state.y = 0;
    state.orientation = 0;
    state.is_alive = true;
    memset(state.inventory, 0, sizeof(state.inventory));
    memset(state.vision, 0, sizeof(state.vision));

    // Connect to server
    if (ai_connect_to_server(host, port) < 0) {
        fprintf(stderr, "Failed to connect to server\n");
        return -1;
    }

    return 0;
}

int ai_connect_to_server(const char *host, int port) {
    struct sockaddr_in addr = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return -1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &addr.sin_addr) <= 0) {
        perror("inet_pton");
        return -1;
    }

    printf("Attempting to connect to %s:%d...\n", host, port);
    if (connect(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return -1;
    }

    printf("Connected successfully\n");

    // Send team name
    printf("Sending team name: %s\n", state.team_name);
    if (ai_send_command(state.team_name) < 0) {
        perror("send");
        return -1;
    }

    return 0;
}

int ai_send_command(const char *cmd) {
    if (server_fd < 0) return -1;
    return send(server_fd, cmd, strlen(cmd), 0);
}

int ai_read_response(char *buffer, int size) {
    if (server_fd < 0) return -1;
    return recv(server_fd, buffer, size - 1, 0);
}

int ai_handle_response(const char *response) {
    if (!response) return -1;

    // Handle different response types
    if (strncmp(response, "dead", 4) == 0) {
        state.is_alive = false;
        return 0;
    }

    // TODO: Handle other response types
    // For now, just print the response
    printf("Received: %s\n", response);

    return 0;
}

int ai_think(void) {
    // TODO: Implement decision making logic
    return 0;
}

int ai_choose_action(void) {
    // TODO: Implement action selection based on current state
    return 0;
}

int ai_update_state(void) {
    char buffer[1024];
    int bytes = ai_read_response(buffer, sizeof(buffer));

    if (bytes <= 0) {
        if (bytes == 0) {
            printf("Server closed connection\n");
        } else {
            perror("recv");
        }
        return -1;
    }

    buffer[bytes] = '\0';
    return ai_handle_response(buffer);
}

int ai_run(void) {
    printf("Starting AI main loop...\n");
    while (state.is_alive) {
        if (ai_update_state() < 0) break;
        if (ai_think() < 0) break;
        if (ai_choose_action() < 0) break;
        usleep(100000); // 100ms delay
    }
    return 0;
}

void ai_cleanup(void) {
    if (server_fd >= 0) {
        close(server_fd);
        server_fd = -1;
    }
    free(state.team_name);
}