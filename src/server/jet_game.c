/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet_game.c
*/

#include "../../include/my.h"

player_t init_palyer(player_t player, char *filename, int i)
{
    player.x = 0;
    player.y = 1;
    player.id = i;
    player.status = true;
    player.flying = false;
    player.score = 0;
    player.filename = filename;
    return player;
}

void init_game(player_t player)
{
    char **map = get_map(player.filename);
    int lines = nb_lines(parse(player.filename));
    int cols = nb_cols(parse(player.filename));

    if (player.flying) {
        if (player.y > 0)
            player.y -= 1;
    } else {
        if (player.y < lines - 1)
            player.y += 1;
    }
    if (player.x < cols - 1)
        player.x++;
    if (map[player.x][player.y] == 'c')
        player.score++;
    if (map[player.x][player.y] == 'e')
        player.status = false;
    if (player.x >= cols - 1) {
        player.status = false;
    }
}

void check_player(char *str)
{
    player_t player[2];
    int i = 0;

    for (; i < 2; i++) {
        player[i] = init_palyer(player[i], str, i);
        if (player[i].status == true) {
            init_game(player[i]);
        }
    }
}
