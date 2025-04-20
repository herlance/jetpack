/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet.c
*/

#include "../../include/client.h"

void send_jump_action(int sock)
{
    char *jump_message = "ACTION JUMP";

    send(sock, jump_message, strlen(jump_message), 0);
}

void events(jet_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &game->event)) {
        if (game->event.type == sfEvtClosed ||
            (game->event.type == sfEvtKeyPressed &&
                game->event.key.code == sfKeyEscape)) {
            sfRenderWindow_close(game->window);
        }
        if (game->event.type == sfEvtKeyPressed
            && game->event.key.code == sfKeySpace) {
            send_jump_action(game->sock);
        }
    }
}

void init_game_t(jet_t *game)
{
    game->clock = sfClock_create();
    init_player_droit(game);
}

void game_loop(jet_t *game)
{
    float delta_time;

    while (sfRenderWindow_isOpen(game->window)) {
        events(game);
        pthread_mutex_lock(&game->lock);
        pthread_mutex_unlock(&game->lock);
        manage_view_map(game);
        delta_time = sfTime_asSeconds(sfClock_restart(game->clock));
        update_player_droit(game, delta_time);
        sfRenderWindow_clear(game->window, sfBlack);
        sfRenderWindow_drawSprite(game->window, game->sprite_bg, NULL);
        sfRenderWindow_drawSprite(game->window, game->sprite_coin, NULL);
        sfRenderWindow_drawSprite(game->window, game->sprite_droit, NULL);
        sfRenderWindow_display(game->window);
    }
}

void destroy_window(jet_t *game)
{
    sfRenderWindow_destroy(game->window);
    sfSprite_destroy(game->sprite_bg);
    sfSprite_destroy(game->sprite_droit);
    sfSprite_destroy(game->sprite_coin);
    sfTexture_destroy(game->texc);
    sfTexture_destroy(game->texture_bg);
    sfTexture_destroy(game->texp);
    sfMusic_stop(game->music);
    sfMusic_destroy(game->music);
    sfClock_destroy(game->clock);
    sfView_destroy(game->view);
}
