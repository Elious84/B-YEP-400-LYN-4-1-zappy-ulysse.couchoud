/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** parsing_arg
*/

#include "../inc/my_server.h"

void print_usage(void)
{
    printf("USAGE: ./zappy_server -p port -x width -y height ");
    printf("-n name1 name2 ... -c clientsNb -f freq\n");
    printf("    port        port number\n");
    printf("    width       width of the world\n");
    printf("    height      height of the world\n");
    printf("    nameX       name of the team X\n");
    printf("    clientsNb   number of authorized clients per team\n");
    printf("    freq        reciprocal of time unit for execution ");
    printf("of actions\n");
}

static int parse_teams(char **av, int start, int end, parse_params_t *params)
{
    params->nb_teams = end - start;
    if (params->nb_teams <= 0) {
        fprintf(stderr, "Error: At least one team name is required\n");
        return 84;
    }
    return allocate_team_names(av, start, params);
}

static int handle_option_p(char **av, int ac, int *i, int *port)
{
    if (*i + 1 >= ac) {
        fprintf(stderr, "Error: -p requires a port number\n");
        return 84;
    }
    *port = atoi(av[*i + 1]);
    if (*port <= 0) {
        fprintf(stderr, "Error: Port must be a positive number\n");
        return 84;
    }
    (*i)++;
    return 1;
}

static int handle_option_x(char **av, int ac, int *i, int *width)
{
    if (*i + 1 >= ac) {
        fprintf(stderr, "Error: -x requires a width value\n");
        return 84;
    }
    *width = atoi(av[*i + 1]);
    if (*width <= 0) {
        fprintf(stderr, "Error: Width must be a positive number\n");
        return 84;
    }
    (*i)++;
    return 1;
}

static int handle_option_y(char **av, int ac, int *i, int *height)
{
    if (*i + 1 >= ac) {
        fprintf(stderr, "Error: -y requires a height value\n");
        return 84;
    }
    *height = atoi(av[*i + 1]);
    if (*height <= 0) {
        fprintf(stderr, "Error: Height must be a positive number\n");
        return 84;
    }
    (*i)++;
    return 1;
}

static int handle_option_c(char **av, int ac, int *i, int *clients_per_team)
{
    if (*i + 1 >= ac) {
        fprintf(stderr, "Error: -c requires a number of clients\n");
        return 84;
    }
    *clients_per_team = atoi(av[*i + 1]);
    if (*clients_per_team <= 0) {
        fprintf(stderr,
            "Error: Number of clients must be a positive number\n");
        return 84;
    }
    (*i)++;
    return 1;
}

static int handle_option_f(char **av, int ac, int *i, int *freq)
{
    if (*i + 1 >= ac) {
        fprintf(stderr, "Error: -f requires a frequency value\n");
        return 84;
    }
    *freq = atoi(av[*i + 1]);
    if (*freq <= 0) {
        fprintf(stderr, "Error: Frequency must be a positive number\n");
        return 84;
    }
    (*i)++;
    return 1;
}

static int handle_option_n(char **av, int ac, int *i,
    parse_params_t *params)
{
    int start = *i + 1;

    if (start >= ac) {
        fprintf(stderr, "Error: -n requires at least one team name\n");
        return 84;
    }
    while (*i + 1 < ac && av[*i + 1][0] != '-')
        (*i)++;
    if (parse_teams(av, start, *i + 1, params)
        != 0)
        return 84;
    return 1;
}

int parse_single_option(char **av, int ac, int *i, parse_params_t *params)
{
    if (strcmp(av[*i], "-p") == 0)
        return handle_option_p(av, ac, i, &params->port);
    if (strcmp(av[*i], "-x") == 0)
        return handle_option_x(av, ac, i, &params->width);
    if (strcmp(av[*i], "-y") == 0)
        return handle_option_y(av, ac, i, &params->height);
    if (strcmp(av[*i], "-c") == 0)
        return handle_option_c(av, ac, i, &params->clients_per_team);
    if (strcmp(av[*i], "-f") == 0)
        return handle_option_f(av, ac, i, &params->freq);
    if (strcmp(av[*i], "-n") == 0)
        return handle_option_n(av, ac, i,
            params);
    if (strcmp(av[*i], "-h") == 0 || strcmp(av[*i], "--help") == 0) {
        print_usage();
        return 0;
    }
    fprintf(stderr, "Error: Unknown option %s\n", av[*i]);
    print_usage();
    return 84;
}
