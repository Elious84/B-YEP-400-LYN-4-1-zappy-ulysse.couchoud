/*
** EPITECH PROJECT, 2024
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** Include.h
*/

/*
** EPITECH PROJECT, 2025
** B-NWP-400-LYN-4-1-myftp-elias.pujol-hering
** File description:
** my_ftp.h
*/

#ifndef MY_FTP_H_
    #define MY_FTP_H_
    #define TCP_BUFFER_SIZE 4096

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <sys/stat.h>
    #include <poll.h>
    #include <unistd.h>
    #include <stdbool.h>
    #include <errno.h>
    #include <signal.h>
    #include <ctype.h>
    #include <time.h>
    #include <dirent.h>
    #include <fcntl.h>
#define MAX_PLAYERS 4

typedef struct client_s {
    int control_fd;
    int is_logged_in;
    int data_fd;
    int data_socket;
    char *command;
    struct sockaddr_in data_addr;
    char *buffer;
    char *username;
    int x;
    int y;
    int alive;
    int id;
    char **map_parsed;
    int map_lines;
    int map_cols;
    int col_index;
    char **map_client;
    int current_column;
    int total_columns;
    int nb_coins;
    bool ready;
    bool check;
    char tcp_buffer[TCP_BUFFER_SIZE];
    size_t tcp_buffer_len;
    int  all_ready;
} client_t;

typedef struct server_s {
    int port;
    char *root_dir;
    int socket_fd;
    int nb_clients;
    int x;
    int y;
    client_t *clients;
    struct pollfd *fds;
    size_t map_size;
    int all_live;
    char *map_data;
    bool mode_debug;
    int  nb_ready_game;
} server_t;

void remove_client(server_t *server, int client_index);
void client_request(server_t *server, int client_index);
void write_clients(client_t *client, int code, char *message);
void new_connection_client(server_t *server);
void handle_dele(server_t *server, client_t *client, char *arg);
void close_data_connection(client_t *client);
int setup_data_connection(server_t *server, client_t *client);
int setup_server(server_t *server, int port, char *path);
void send_response(client_t *client, int code, char *message);
void handle_new_connection(server_t *server);
bool checknumber(const char *chaine);

#endif /* MY_FTP_H_ */
