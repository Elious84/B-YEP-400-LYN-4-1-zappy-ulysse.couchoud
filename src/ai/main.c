// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "ai.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    if (ai_init(argc, argv) != 0) {
        fprintf(stderr, "Failed to initialize AI\n");
        return 84;
    }

    int result = ai_run();

    ai_cleanup();
    return result;
}