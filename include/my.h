/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** my.h
*/

#ifndef _MY_H
    #define _MY_H
    #define MAP_SIZE 1000
    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <string.h>
    #include <fcntl.h>
    #include <stdbool.h>
    #include <SFML/Graphics.h>
    #include <stdio.h>
    #include "jetpack.h"

typedef struct player_s {
    int id;
    int x;
    int y;
    int score;
    bool state;
    bool flying;
    char *filename;
} player_t;

char *parse(char *filename);
int nb_lines(char const *str);
int nb_cols(char const *str);
char **my_str_to_word_array(char const *buffer);
char **get_map(char *filename);
player_t init_palyer(player_t player, char *filename, int i);
void init_game(player_t player);
void check_player(char *str);
void game_prim(player_t player, int lines, int cols, char **map);

#endif
