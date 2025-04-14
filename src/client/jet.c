/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet.c
*/

#include "../../include/jetpack.h"
#include <stdio.h>
#include <stdlib.h>

void loop_s(sfEvent event, jet_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.type == sfEvtClosed ||
            (event.type == sfEvtKeyPressed &&
                event.key.code == sfKeyEscape)) {
            sfRenderWindow_close(game->window);
        }
    }
}
