/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** valide_param
*/

#include "../inc/my_server.h"

static int validate_network_params(parse_params_t *params)
{
    if (params->port <= 0 || params->port > 65535) {
        fprintf(stderr, "Error: Invalid port number\n");
        return 84;
    }
    if (params->width <= 0 || params->height <= 0) {
        fprintf(stderr, "Error: Invalid world dimensions\n");
        return 84;
    }
    return 1;
}

static int validate_game_params(parse_params_t *params)
{
    if (params->nb_teams <= 0) {
        fprintf(stderr, "Error: At least one team is required\n");
        return 84;
    }
    if (params->clients_per_team <= 0) {
        fprintf(stderr, "Error: Invalid number of clients per team\n");
        return 84;
    }
    if (params->freq <= 0) {
        fprintf(stderr, "Error: Invalid frequency\n");
        return 84;
    }
    return 1;
}

int validate_params(parse_params_t *params)
{
    int result;

    result = validate_network_params(params);
    if (result != 1)
        return result;
    return validate_game_params(params);
}
