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
    player.y = 0;
    player.id = i;
    player.state = true;
    player.flying = false;
    player.score = 0;
    player.filename = filename;
    return player;
}

void game_prim(player_t player, int lines, int cols, char **map)
{
    while (player.state && player.x < cols) {
        if (player.flying && player.y > 0)
            player.y -= 1;
        if (!player.flying && player.y < lines - 1)
            player.y += 1;
        player.x++;
        if (player.y >= lines || player.x >= cols)
            break;
        if (map[player.y][player.x] == 'c') {
            player.score += 10;
        }
        if (map[player.y][player.x] == 'e') {
            player.state = false;
            break;
        }
        if (player.x == cols - 1) {
            player.state = false;
        }
    }
}

void init_game(player_t player)
{
    char **map = get_map(player.filename);
    int lines = nb_lines(parse(player.filename));
    int cols = nb_cols(parse(player.filename));

    game_prim(player, lines, cols, map);
}

void check_player(char *str)
{
    player_t player[2];
    int i = 0;

    for (; i < 2; i++) {
        player[i] = init_palyer(player[i], str, i);
        if (player[i].state == true) {
            init_game(player[i]);
        }
    }
}
