/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** server.c
*/

#include "../../include/server.h"

void usage(const char *str)
{
    fprintf(stderr, "Usage: %s -p <port> -m <map_file>\n", str);
    exit(84);
}

void parse_args(int ac, char **av, int *port, char **map_path)
{
    if (ac == 5 && strcmp(av[1], "-p") == 0)
        *port = atoi(av[2]);
    if (ac == 5 && strcmp(av[3], "-m") == 0)
        *map_path = av[4];
    if (*port == 0 || *map_path == NULL)
        usage(av[0]);
}

int accept_players(int server_fd, client_t *clients)
{
    int fd = 0;

    printf("Serveur démarré. En attente de joueurs...\n");
    for (int i = 0; i < MAX_CLIENTS; i++) {
        fd = accept_client(server_fd);
        if (fd < 0) {
            perror("Erreur lors de l'acceptation d'un client");
            return 84;
        }
        clients[i].fd = fd;
        clients[i].id = i;
        send_waiting(fd);
        printf("Client %d connecté.\n", i + 1);
    }
    return 0;
}

void start_game(client_t *clients, char *filename)
{
    player_t players[MAX_CLIENTS];
    coo_t coo;

    coo.map = get_map(filename);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        send_game_started(clients[i].fd);
        players[i] = init_palyer(players[i], i);
    }
    coo.lines = nb_lines(parse(filename));
    coo.cols = nb_cols(parse(filename));
    game_start(players, clients, coo);
}

int main(int ac, char **av)
{
    int port = 0;
    char *map_path = NULL;
    client_t clients[MAX_CLIENTS];
    int server_fd = init_server(port);

    parse_args(ac, av, &port, &map_path);
    if (server_fd < 0)
    return 84;
    if (accept_players(server_fd, clients) < 0)
    return 84;
    start_game(clients, map_path);
    printf("Game can start !\n");
    for (int i = 0; i < MAX_CLIENTS; i++)
        close(clients[i].fd);
    close(server_fd);
    return 0;
}
