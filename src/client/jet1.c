/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet1.c
*/

#include "../../include/jetpack.h"

void update_player_droit(jet_t *player, float time)
{
    player->position_droit.x += player->velocity.x * player->speed * time;
    player->position_droit.y += player->velocity.y * player->speed * time;
    player->position_coin.x += player->velocity1.x * player->speed * time;
    player->position_coin.y += player->velocity1.y * player->speed * time;
    sfSprite_setPosition(player->sprite_droit, player->position_droit);
    sfSprite_setPosition(player->sprite_coin, player->position_coin);
    player->elapsed_time += time;
    if (player->elapsed_time >= player->frame_duration) {
        player->elapsed_time -= player->frame_duration;
        player->current_frame = (player->current_frame + 1) % 4;
        player->frame_rect.left = player->current_frame *
        player->frame_rect.width;
        sfSprite_setTextureRect(player->sprite_droit, player->frame_rect);
    }
    update(player, time);
}

void update(jet_t *player, float time)
{
    player->elapsed_time1 += time;
    if (player->elapsed_time1 >= player->frame_duration1) {
        player->elapsed_time1 -= player->frame_duration1;
        player->current_frame1 = (player->current_frame1 + 1) % 7;
        player->frame_rect1.left = player->current_frame1 *
        player->frame_rect1.width;
        sfSprite_setTextureRect(player->sprite_coin, player->frame_rect1);
    }
}

void manage_view_map(jet_t *d)
{
    if (d->map_pos.x > -14000.1f)
        d->map_pos.x -= 10.0f;
    if (d->map_pos.x > 0.0f)
        d->map_pos.x = 0.0f;
    sfSprite_setPosition(d->sprite_bg, (sfVector2f){d->map_pos.x, -200});
    if (d->map_pos1.x > -16000.1f)
    d->map_pos1.x -= 10.0f;
    if (d->map_pos1.x > 0.0f)
    d->map_pos1.x = 0.0f;
    sfSprite_setPosition(d->sprite_coin, (sfVector2f){d->map_pos1.x, -200});
}
