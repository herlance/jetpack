/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jetpack.c
*/

#include "../../include/jetpack.h"
#include <stdio.h>
#include <stdlib.h>

void set_window(jet_t *game)
{
    sfVideoMode mode = {1920, 1080, 32};
    game->window = sfRenderWindow_create(mode, "JETPACK", sfClose, NULL);
    sfRenderWindow_setFramerateLimit(game->window, 60);
}

void set_texture(jet_t *game)
{
    game->sprite_bg = sfSprite_create();
    game->texture_bg = sfTexture_createFromFile("assets/images/background.png", NULL);
    sfSprite_setTexture(game->sprite_bg, game->texture_bg, sfTrue);
    game->music = sfMusic_createFromFile("assets/song/theme.ogg");
    sfMusic_setLoop(game->music, sfTrue);
    sfMusic_play(game->music);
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
        sfRenderWindow_clear(game->window, sfBlack);
        sfSprite_setScale(game->sprite_bg, (sfVector2f){3, 5});
        sfSprite_setPosition(game->sprite_bg, (sfVector2f){0, -500});
        sfRenderWindow_drawSprite(game->window, game->sprite_bg, NULL);
        sfRenderWindow_display(game->window);
    }
}

void destroy_window(jet_t *game)
{
    sfMusic_stop(game->music);
    sfMusic_destroy(game->music);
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
