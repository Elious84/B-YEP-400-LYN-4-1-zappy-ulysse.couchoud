// NOTE : THIS IS A SKELETON !
// DO NOT USE THIS FILE AS A REFERENCE
// NOR USE IT AS A TEMPLATE

#include "gui/gui.hpp"
#include <iostream>
#include <string>

void printUsage() {
    std::cout << "USAGE: ./zappy_gui -p port -h machine" << std::endl;
    std::cout << "\tport\t\tport number" << std::endl;
    std::cout << "\tmachine\t\thostname of the server" << std::endl;
}

int main(int argc, char** argv) {
    if (argc != 5) {
        printUsage();
        return 84;
    }

    std::string host = "localhost";
    int port = 0;

    // Parse arguments
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-p" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "-h" && i + 1 < argc) {
            host = argv[++i];
        }
    }

    if (port <= 0) {
        std::cerr << "Error: Invalid port number" << std::endl;
        return 84;
    }

    try {
        gui gui_client(host, port);
        gui_client.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}