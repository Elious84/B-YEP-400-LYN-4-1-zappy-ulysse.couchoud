/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** alloce_teams
*/


#include "../inc/my_server.h"

static void free_allocated_names(char **team_names, int count)
{
    for (int j = 0; j < count; j++)
        free(team_names[j]);
    free(team_names);
}

static int allocate_single_name(char **av, int start, int i,
    parse_params_t *params)
{
    params->team_names[i] = strdup(av[start + i]);
    if (!params->team_names[i]) {
        free_allocated_names(params->team_names, i);
        params->team_names = NULL;
        return 84;
    }
    return 0;
}

int allocate_team_names(char **av, int start, parse_params_t *params)
{
    params->team_names = malloc(sizeof(char *) * (params->nb_teams + 1));
    if (!params->team_names) {
        perror("malloc");
        return 84;
    }
    for (int i = 0; i < params->nb_teams; i++) {
        if (allocate_single_name(av, start, i, params) != 0)
            return 84;
    }
    params->team_names[params->nb_teams] = NULL;
    return 0;
}
