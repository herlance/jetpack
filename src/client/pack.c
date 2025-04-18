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
    game->view = sfView_create();
    game->map_pos = (sfVector2f){0, 0};
}

void set_texture(jet_t *game)
{
    game->sprite_bg = sfSprite_create();
    game->sprite_bgd = sfSprite_create();
    game->texture_bg = sfTexture_createFromFile("assets/images/bg.png",
        NULL);
    game->texture_bgd = sfTexture_createFromFile("assets/images/bg.png",
        NULL);
    sfSprite_setTexture(game->sprite_bg, game->texture_bg, sfTrue);
    sfSprite_setScale(game->sprite_bg, (sfVector2f){2, 5});
    sfSprite_setTexture(game->sprite_bgd, game->texture_bgd, sfTrue);
    sfSprite_setScale(game->sprite_bgd, (sfVector2f){2, 5});
    game->music = sfMusic_createFromFile("assets/song/theme.ogg");
    sfMusic_setLoop(game->music, sfTrue);
    sfMusic_play(game->music);
}

void init_player_droit(jet_t *player)
{
    player->texp = sfTexture_createFromFile("assets/images/psheet.png",
    NULL);
    player->sprite_droit = sfSprite_create();
    sfSprite_setTexture(player->sprite_droit, player->texp, sfTrue);
    player->velocity = (sfVector2f){0, 0};
    player->position_droit = (sfVector2f){200.0f, 700.0f};
    player->frame_rect = (sfIntRect){0, 0, 140, 128};
    player->speed = 0.0f;
    player->current_frame = 1;
    player->frame_duration = 0.15f;
    player->elapsed_time = 0.0f;
    sfSprite_setPosition(player->sprite_droit, player->position_droit);
    sfSprite_setTextureRect(player->sprite_droit, player->frame_rect);
}

void update_player_droit(jet_t *player, float time)
{
    player->position_droit.x += player->velocity.x * player->speed * time;
    player->position_droit.y += player->velocity.y * player->speed * time;
    sfSprite_setPosition(player->sprite_droit, player->position_droit);
    player->elapsed_time += time;
    if (player->elapsed_time >= player->frame_duration) {
        player->elapsed_time -= player->frame_duration;
        player->current_frame = (player->current_frame + 1) % 4;
        player->frame_rect.left = (player->current_frame *
            player->frame_rect.width);
        sfSprite_setTextureRect(player->sprite_droit, player->frame_rect);
    }
}

void manage_view_map(jet_t *d)
{
    if (d->map_pos.x > -2000)
        d->map_pos.x -= 10;
    if (d->map_pos.x > 0.0)
        d->map_pos.x = 0.0;
    sfSprite_setPosition(d->sprite_bg,
    (sfVector2f){d->map_pos.x, -500});
}
