/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla [WSL : Ubuntu]
** File description:
** my_str_to_word_array.c
*/

#include "../../include/server.h"

int nb_lines(char const *str)
{
    int x = 0;
    int y = 0;

    for (; str[x] != '\0'; x++) {
        if (str[x] == '\n')
            y++;
    }
    return y;
}

int nb_cols(char const *str)
{
    int i = 0;

    for (; str[i] != '\n'; i++);
    return i;
}

char **my_str_to_word_array(char const *buffer)
{
    int x = 0;
    int y = 0;
    int cols = nb_cols(buffer);
    int lines = nb_lines(buffer);
    char **tab = malloc(sizeof(char *) * (lines + 1));

    for (int i = 0; i < lines + 1; i++) {
        tab[i] = malloc(sizeof(char) * (cols + 1));
    }
    for (int i = 0; buffer[i] != '\0'; i++)
        if (buffer[i] != '\n') {
            tab[x][y] = buffer[i];
            y++;
        } else {
            tab[x][y] = '\0';
            x++;
            y = 0;
        }
    tab[x] = NULL;
    return tab;
}
