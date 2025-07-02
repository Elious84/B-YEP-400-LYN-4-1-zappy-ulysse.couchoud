/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** cleanup_arg
*/

#include "../inc/my_server.h"


void print_server_config(parse_params_t *params)
{
    printf("Starting Zappy server on port %d\n", params->port);
    printf("World size: %dx%d\n", params->width, params->height);
    printf("Teams: ");
    for (int i = 0; i < params->nb_teams; i++) {
        printf("%s", params->team_names[i]);
        if (i < params->nb_teams - 1)
            printf(", ");
    }
    printf("\n");
    printf("Clients per team: %d\n", params->clients_per_team);
    printf("Frequency: %d\n", params->freq);
}

void init_params(parse_params_t *params)
{
    params->port = 0;
    params->width = 0;
    params->height = 0;
    params->team_names = NULL;
    params->nb_teams = 0;
    params->clients_per_team = 0;
    params->freq = 100;
}

void cleanup_args(char **team_names, int nb_teams)
{
    if (team_names == NULL)
        return;
    for (int i = 0; i < nb_teams; i++) {
        if (team_names[i] != NULL)
            free(team_names[i]);
    }
    free(team_names);
}
