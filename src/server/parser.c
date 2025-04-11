/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** parser.c
*/

#include "../../include/my.h"

char *parse(char *filename)
{
    char *str = malloc(sizeof(char) * MAP_SIZE);
    int fd = open(filename, O_RDONLY);
    int rd = read(fd, str, MAP_SIZE);

    return str;
    free(str);
}

char **get_map(char *filename)
{
    char *str = parse(filename);
    char **tab = my_str_to_word_array(str);

    return tab;
}
