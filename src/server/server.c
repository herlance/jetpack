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
    int players = 0;

    printf("Serveur démarré. En attente de joueurs...\n");
    while (players < 2) {
    fd = accept_client(server_fd);
    if (fd < 0) {
    return 84;
    }
    clients[players].fd = fd;
    clients[players].id = players;
    send_waiting(fd);
    printf("Client %d connecté.\n", (players + 1));
    players++;
    if (players < 2) {
    printf("En attente d'un deuxième joueur...\n");
    }
    }
    printf("Deux joueurs connectés. Le jeu peut commencer !\n");
    return 0;
}

void start_game(client_t *clients, char *filename)
{
    player_t players[MAX_CLIENTS];
    coo_t coo;
    int i = 0;

    coo.map = get_map(filename);
    for (i; i < MAX_CLIENTS; i++) {
        send_game_started(clients[i].fd);
        players[i] = init_palyer(players[i], i);
    }
    coo.lines = nb_lines(parse(filename));
    coo.cols = nb_cols(parse(filename));
    game_start(players, clients, coo);
}
