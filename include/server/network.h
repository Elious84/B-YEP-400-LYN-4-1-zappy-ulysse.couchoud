// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#pragma once
#include <poll.h>

#define MAX_CONNECTIONS 128

int setup_server_socket(int port);
int accept_new_client(int server_fd);
int handle_client(int client_fd);