/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet1.c
*/

#include "../../include/client.h"

void update_player_droit(jet_t *player, float time)
{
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
        player->current_frame1 = (player->current_frame1 + 1) % 6;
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
}

void start_game(jet_t game)
{
    set_window(&game);
    set_texture(&game);
    init_game_t(&game);
    game_loop(&game);
    close(game.sock);
    destroy_window(&game);
}

int main(int ac, char **av)
{
    jet_t game;

    if (ac <= 4 && ac > 5) {
        fprintf(stderr, "Usage: %s -h <ip> -p <port> [-d]\n", av[0]);
        return 84;
    }
    game.sock = 0;
    game.sock = connect_client((av[2]), atoi(av[4]));
    if (game.sock < 0 || game.sock == 84)
        return 84;
    start_game(game);
    return 0;
}
