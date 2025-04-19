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
    game->view = sfView_createFromRect((sfFloatRect){0, 0, 1920, 1080});
    sfRenderWindow_setView(game->window, game->view);
    game->map_pos = (sfVector2f){0, 0};
}

void set_texture(jet_t *game)
{
    game->sprite_bg = sfSprite_create();
    game->texture_bg = sfTexture_createFromFile("assets/images/bg1.png", NULL);
    sfSprite_setTexture(game->sprite_bg, game->texture_bg, sfTrue);
    sfSprite_setScale(game->sprite_bg, (sfVector2f){2, 2});
    game->music = sfMusic_createFromFile("assets/song/theme.ogg");
    sfMusic_setLoop(game->music, sfTrue);
    sfMusic_play(game->music);
}

void init_player_droit(jet_t *player)
{
    player->sprite_coin = sfSprite_create();
    player->sprite_droit = sfSprite_create();
    player->texp = sfTexture_createFromFile("assets/images/psheet.png", NULL);
    player->texture_coin =
    sfTexture_createFromFile("assets/images/coins_sprite_sheet.png", NULL);
    sfSprite_setTexture(player->sprite_coin, player->texture_coin, sfTrue);
    sfSprite_setTexture(player->sprite_droit, player->texp, sfTrue);
    sfSprite_setScale(player->sprite_coin, (sfVector2f){0.5, 0.5});
    player->velocity = (sfVector2f){0, 0};
    player->velocity1 = (sfVector2f){0, 0};
    player->position_droit = (sfVector2f){200.0f, 700.0f};
    player->position_coin = (sfVector2f){200.0f, 200.0f};
    player->frame_rect = (sfIntRect){0, 0, 140, 128};
    player->frame_rect1 = (sfIntRect){0, 0, 190, 190};
    pos(player);
}

void pos(jet_t *player)
{
    player->speed = 300.0f;
    player->current_frame = 0;
    player->current_frame1 = 0;
    player->frame_duration = 0.15f;
    player->frame_duration1 = 0.10f;
    player->elapsed_time = 0.0f;
    player->elapsed_time1 = 1.0f;
    sfSprite_setPosition(player->sprite_droit, player->position_droit);
    sfSprite_setPosition(player->sprite_coin, player->position_coin);
    sfSprite_setTextureRect(player->sprite_droit, player->frame_rect);
    sfSprite_setTextureRect(player->sprite_coin, player->frame_rect1);
}

int main(void)
{
    jet_t game;

    set_window(&game);
    init_player_droit(&game);
    set_texture(&game);
    init_game_t(&game);
    game_loop(&game);
    destroy_window(&game);
    return 0;
}
