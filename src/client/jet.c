/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet.c
*/

#include "../../include/jetpack.h"


void events(jet_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &game->event))
        if (game->event.type == sfEvtClosed ||
            (game->event.type == sfEvtKeyPressed &&
                game->event.key.code == sfKeyEscape))
                sfRenderWindow_close(game->window);
}

void init_game_t(jet_t *game)
{
    game->clock = sfClock_create();
    init_player_droit(game);
}

void game_loop(jet_t *game)
{
    sfEvent event;
    float delta_time;

    while (sfRenderWindow_isOpen(game->window)) {
        events(game);
        manage_view_map(game);
        delta_time = sfTime_asSeconds(sfClock_restart(game->clock));
        update_player_droit(game, delta_time);
        sfRenderWindow_clear(game->window, sfBlack);
        sfRenderWindow_drawSprite(game->window, game->sprite_bg, NULL);
        sfRenderWindow_drawSprite(game->window, game->sprite_droit, NULL);
        sfRenderWindow_display(game->window);
    }
}

void destroy_window(jet_t *game)
{
    sfRenderWindow_destroy(game->window);
    sfSprite_destroy(game->sprite_bg);
    sfSprite_destroy(game->sprite_bgd);
    sfSprite_destroy(game->sprite_droit);
    sfTexture_destroy(game->texture_bg);
    sfTexture_destroy(game->texture_bgd);
    sfTexture_destroy(game->texp);
    sfMusic_stop(game->music);
    sfMusic_destroy(game->music);
    sfClock_destroy(game->clock);
    sfView_destroy(game->view);
}

int main(void)
{
    jet_t game;

    set_window(&game);
    set_texture(&game);
    init_game_t(&game);
    game_loop(&game);
    destroy_window(&game);
    return 0;
}
