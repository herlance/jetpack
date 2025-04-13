/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jetpack.c
*/

#include "../../include/jetpack.h"
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>

void set_window(jet_t *game)
{
    sfVideoMode mode = {1920, 1080, 32};
    game->window = sfRenderWindow_create(mode, "JETPACK", sfClose, NULL);
    sfRenderWindow_setFramerateLimit(game->window, 60);
    game->view = sfView_create();
}

void set_texture(jet_t *game)
{
    game->texture_bg = sfTexture_createFromFile("assets/images/background.png", NULL);
    game->sprite_bg = sfSprite_create();
    sfSprite_setTexture(game->sprite_bg, game->texture_bg, sfTrue);
}

void game_loop(jet_t *game)
{
    while (sfRenderWindow_isOpen(game->window)) {
        sfEvent event;
        while (sfRenderWindow_pollEvent(game->window, &event)) {
            if (event.type == sfEvtClosed || 
                (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)) {
                sfRenderWindow_close(game->window);
            }
        }
        set_texture(game);
        sfRenderWindow_clear(game->window, sfBlack);
        sfSprite_setScale(game->sprite_bg, (sfVector2f){3, 5});
        sfSprite_setPosition(game->sprite_bg, (sfVector2f){0, -500});
        sfRenderWindow_drawSprite(game->window, game->sprite_bg, NULL);
        sfRenderWindow_display(game->window);
    }
}

void destroy_window(jet_t *game)
{
    sfTexture_destroy(game->texture_bg);
    sfSprite_destroy(game->sprite_bg);
    sfRenderWindow_destroy(game->window);
}

int main(void)
{
    jet_t game;

    set_window(&game);
    set_texture(&game);
    game_loop(&game);
    destroy_window(&game);
    return 0;
}
