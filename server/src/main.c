/*
** EPITECH PROJECT, 2025
** B-YEP-400-LYN-4-1-zappy-ulysse.couchoud
** File description:
** main - Version corrigée
*/

#include "../inc/my_server.h"

void print_usage(void)
{
    printf(
        "USAGE: ./zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq\n");
    printf("    port        port number\n");
    printf("    width       width of the world\n");
    printf("    height      height of the world\n");
    printf("    nameX       name of the team X\n");
    printf("    clientsNb   number of authorized clients per team\n");
    printf(
        "    freq        reciprocal of time unit for execution of actions\n");
}

int parse_teams(char **av, int start, int end, char ***team_names,
    int *nb_teams)
{
    *nb_teams = end - start;
    if (*nb_teams <= 0 || *nb_teams > MAX_TEAMS) {
        fprintf(stderr, "Error: Invalid number of teams\n");
        return 84;
    }
    *team_names = malloc(sizeof(char *) * (*nb_teams + 1));
    if (!*team_names) {
        perror("malloc");
        return 84;
    }
    for (int i = 0; i < *nb_teams; i++) {
        (*team_names)[i] = strdup(av[start + i]);
        if (!(*team_names)[i]) {
            for (int j = 0; j < i; j++)
                free((*team_names)[j]);
            free(*team_names);
            return 84;
        }
    }
    (*team_names)[*nb_teams] = NULL;

    return 0;
}

int parse_args(int ac, char **av, int *port, int *width, int *height,
    char ***team_names, int *nb_teams, int *clients_per_team, int *freq)
{
    if (ac < 2) {
        print_usage();
        return 84;
    }

    *port = 0;
    *width = 0;
    *height = 0;
    *team_names = NULL;
    *nb_teams = 0;
    *clients_per_team = 0;
    *freq = 100;

    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "-p") == 0 && i + 1 < ac) {
            *port = atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-x") == 0 && i + 1 < ac) {
            *width = atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-y") == 0 && i + 1 < ac) {
            *height = atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-n") == 0) {
            int start = i + 1;
            while (i + 1 < ac && av[i + 1][0] != '-')
                i++;
            if (parse_teams(av, start, i + 1, team_names, nb_teams) != 0)
                return 84;
        } else if (strcmp(av[i], "-c") == 0 && i + 1 < ac) {
            *clients_per_team = atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "-f") == 0 && i + 1 < ac) {
            *freq = atoi(av[i + 1]);
            i++;
        } else if (strcmp(av[i], "help") == 0) {
            print_usage();
            return 0;
        } else {
            fprintf(stderr, "Error: Unknown option %s\n", av[i]);
            print_usage();
            return 84;
        }
    }
    if (*port <= 0 || *port > 65535) {
        fprintf(stderr, "Error: Invalid port number\n");
        return 84;
    }
    if (*width <= 0 || *height <= 0) {
        fprintf(stderr, "Error: Invalid world dimensions\n");
        return 84;
    }
    if (*nb_teams <= 0) {
        fprintf(stderr, "Error: At least one team is required\n");
        return 84;
    }
    if (*clients_per_team <= 0) {
        fprintf(stderr, "Error: Invalid number of clients per team\n");
        return 84;
    }
    if (*freq <= 0) {
        fprintf(stderr, "Error: Invalid frequency\n");
        return 84;
    }
    return 1;
}

void cleanup_args(char **team_names, int nb_teams)
{
    if (team_names) {
        for (int i = 0; i < nb_teams; i++) {
            if (team_names[i])
                free(team_names[i]);
        }
        free(team_names);
    }
}

int main(int ac, char **av)
{
    int port, width, height, nb_teams, clients_per_team, freq;
    char **team_names;
    server_t server;
    int ret;

    ret = parse_args(ac, av, &port, &width, &height, &team_names, &nb_teams,
        &clients_per_team, &freq);

    if (ret == 0) {
        cleanup_args(team_names, nb_teams);
        return 0;
    }
    if (ret == 84) {
        cleanup_args(team_names, nb_teams);
        return 84;
    }

    printf("Starting Zappy server on port %d\n", port);
    printf("World size: %dx%d\n", width, height);
    printf("Teams: ");
    for (int i = 0; i < nb_teams; i++) {
        printf("%s%s", team_names[i], (i < nb_teams - 1) ? ", " : "");
    }
    printf("\n");
    printf("Clients per team: %d\n", clients_per_team);
    printf("Frequency: %d\n", freq);

    ret = setup_server(&server, port, width, height, team_names, nb_teams,
        clients_per_team, freq);

    if (ret == 0) {
        run_server(&server);
    }

    cleanup_args(team_names, nb_teams);
    return ret;
}