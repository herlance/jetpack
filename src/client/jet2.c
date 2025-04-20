/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet2.c
*/

#include "../../include/client.h"

void net_suit(int id, int x, int y, jet_t *game)
{
    pthread_mutex_lock(&game->lock);
    if (id == game->player_id) {
        game->position.x = x;
        game->position.y = y;
    }
    pthread_mutex_unlock(&game->lock);
}

void *network_thread(void *arg)
{
    jet_t *game = (jet_t *)arg;
    char buffer[1024];
    ssize_t n;
    int id;
    int x;
    int y;

    while (1) {
        n = read(game->sock, buffer, sizeof(buffer) - 1);
        if (n <= 0)
            break;
        buffer[n] = '\0';
        if (strncmp(buffer, "UPDATE_POS", 10) == 0) {
            sscanf(buffer, "UPDATE_POS %d %d %d", &id, &x, &y);
            net_suit(id, x, y, game);
        }
    }
    return NULL;
}

void start_game(jet_t game)
{
    pthread_t net_thread;

    set_window(&game);
    set_texture(&game);
    init_game_t(&game);
    pthread_create(&net_thread, NULL, network_thread, &game);
    game_loop(&game);
    pthread_join(net_thread, NULL);
    close(game.sock);
    destroy_window(&game);
    pthread_mutex_destroy(&game.lock);
}

int main(int ac, char **av)
{
    jet_t game;

    if (ac != 3) {
        fprintf(stderr, "Usage: %s <ip> <port>\n", av[0]);
        return 84;
    }
    game.sock = 0;
    pthread_mutex_init(&game.lock, NULL);
    game.sock = connect_client((av[1]), atoi(av[2]));
    if (game.sock < 0 || game.sock == 84)
        return 84;
    start_game(game);
    return 0;
}
