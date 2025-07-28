/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** main_srv.c
*/

#include "../../include/server.h"

int main(int ac, char **av)
{
    int port = 0;
    int i = 0;
    char *map_path = NULL;
    client_t clients[MAX_CLIENTS];
    int server_fd = 0;

    parse_args(ac, av, &port, &map_path);
    server_fd = init_server(port);
    if (server_fd < 0)
    return 84;
    if (accept_players(server_fd, clients) < 0)
    return 84;
    start_game(clients, map_path);
    printf("Game can start !\n");
    for (i; i < MAX_CLIENTS; i++)
        close(clients[i].fd);
    close(server_fd);
    return 0;
}
