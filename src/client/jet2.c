/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet2.c
*/

#include "../../include/client.h"

void start_game(jet_t game)
{
    set_window(&game);
    set_texture(&game);
    init_game_t(&game);
    game_loop(&game);
    close(game.sock);
    destroy_window(&game);
}

int main(int ac, char **av)
{
    jet_t game;

    if (ac <= 4 && ac > 5) {
        fprintf(stderr, "Usage: %s -h <ip> -p <port> [-d]\n", av[0]);
        return 84;
    }
    game.sock = 0;
    game.sock = connect_client((av[2]), atoi(av[4]));
    if (game.sock < 0 || game.sock == 84)
        return 84;
    start_game(game);
    return 0;
}
