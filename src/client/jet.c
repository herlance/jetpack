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
        manage_view_map(game);
        delta_time = sfTime_asSeconds(sfClock_restart(game->clock));
        // Nettoyage + fond
        sfRenderWindow_clear(game->window, sfBlack);
        sfRenderWindow_drawSprite(game->window, game->sprite_bg, NULL);
        sfRenderWindow_drawSprite(game->window, game->sprite_coin, NULL);
        // Décollage
        if (sfKeyboard_isKeyPressed(sfKeySpace) && !game->isFlying && game->position_droit.y >= 700.0f) {
            game->velocityY = -800.0f;
            game->isFlying = sfTrue;
        }

        // Gestion du vol
        if (game->isFlying) {
            game->velocityY += game->gravity * delta_time;
            game->position_droit.y += game->velocityY * delta_time;

            update_player_vol(game, delta_time);
            sfSprite_setPosition(game->sprite_vol, game->position_droit);
            sfRenderWindow_drawSprite(game->window, game->sprite_vol, NULL);

            // Atterrissage
            if (game->position_droit.y >= 700.0f) {
                game->position_droit.y = 700.0f;
                game->velocityY = 0.0f;
                game->isFlying = sfFalse;
            }
        }
        else {
            // Mise à jour des états spéciaux
            game->isCrouching = sfKeyboard_isKeyPressed(sfKeyA);
            game->isElectrocuted = sfKeyboard_isKeyPressed(sfKeyE);

            if (game->isElectrocuted) {
                update_player_elec(game, delta_time);
                sfSprite_setPosition(game->sprite_elec, game->position_droit);
                sfRenderWindow_drawSprite(game->window, game->sprite_elec, NULL);
            }
            else if (game->isCrouching) {
                update_player_down(game, delta_time);
                sfSprite_setPosition(game->sprite_down, game->position_droit);
                sfRenderWindow_drawSprite(game->window, game->sprite_down, NULL);
            }
            else {
                update_player_droit(game, delta_time);
                sfSprite_setPosition(game->sprite_droit, game->position_droit);
                sfRenderWindow_drawSprite(game->window, game->sprite_droit, NULL);
            }
        }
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
