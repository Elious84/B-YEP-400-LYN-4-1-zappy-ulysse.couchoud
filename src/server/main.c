// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "server.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    struct server_config config = {0};
    if (parse_args(argc, argv, &config) != 0) {
        fprintf(stderr, "Invalid arguments.\n");
        return 84;
    }
    return server_run(&config);
}