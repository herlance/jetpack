/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jetpack.c
*/

#include "../../include/client.h"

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
    player->sprite_vol = sfSprite_create();

    player->texp = sfTexture_createFromFile("assets/images/psheet.png", NULL);
    player->texc = sfTexture_createFromFile("assets/images/csheet.png", NULL);

    sfSprite_setTexture(player->sprite_coin, player->texc, sfTrue);
    sfSprite_setTexture(player->sprite_droit, player->texp, sfTrue);
    sfSprite_setTexture(player->sprite_vol, player->texp, sfTrue);

    sfSprite_setScale(player->sprite_coin, (sfVector2f){0.2f, 0.2f});
    sfSprite_setScale(player->sprite_droit, (sfVector2f){1.0f, 1.0f});
    sfSprite_setScale(player->sprite_vol, sfSprite_getScale(player->sprite_droit));

    player->position_droit = (sfVector2f){200.0f, 700.0f};
    player->position_coin = (sfVector2f){200.0f, 200.0f};

    player->velocity = (sfVector2f){0.0f, 0.0f};
    player->velocity1 = (sfVector2f){0.0f, 0.0f};

    player->gravity = 900.0f;
    player->velocityY = 0.0f;
    player->isFlying = sfFalse;

    player->frame_rect = (sfIntRect){0, 0, 140, 128};
    player->frame_rect1 = (sfIntRect){0, 0, 190, 190};

    player->frame_rect_vol = (sfIntRect){0, 128, 138, 128};
    sfSprite_setTextureRect(player->sprite_vol, player->frame_rect_vol);
    sfSprite_setPosition(player->sprite_vol, player->position_droit);

    player->current_frame_vol = 0;
    player->elapsed_time_vol = 1.0f;
    player->frame_duration_vol = 0.15f;

     // Sprite abaissement
    player->sprite_down = sfSprite_create();
    sfSprite_setTexture(player->sprite_down, player->texp, sfTrue);
    sfSprite_setScale(player->sprite_down, sfSprite_getScale(player->sprite_droit));
   player->frame_rect_down = (sfIntRect){0, 256, 110, 128};
    sfSprite_setTextureRect(player->sprite_down, player->frame_rect_down);
    player->current_frame_down = 0;
    player->elapsed_time_down = 0.0f;
    player->frame_duration_down = 0.15f;
    player->isCrouching = sfFalse;

    // Sprite électrocution
    player->sprite_elec = sfSprite_create();
    sfSprite_setTexture(player->sprite_elec, player->texp, sfTrue);
    sfSprite_setScale(player->sprite_elec, sfSprite_getScale(player->sprite_droit));
    player->frame_rect_elec = (sfIntRect){0, 384, 126, 128};
    sfSprite_setTextureRect(player->sprite_elec, player->frame_rect_elec);
    player->current_frame_elec = 0;
    player->elapsed_time_elec = 0.0f;
    player->frame_duration_elec = 0.15f;
    player->isElectrocuted = sfFalse;

    pos(player);
}

void update_player_down(jet_t *player, float time)
{
    sfSprite_setPosition(player->sprite_down, player->position_droit);
    player->elapsed_time_down += time;
    if (player->elapsed_time_down >= player->frame_duration_down) {
        player->elapsed_time_down -= player->frame_duration_down;
        player->current_frame_down = (player->current_frame_down + 1) % 4;
        player->frame_rect_down.left = player->current_frame_down * 126;
        sfSprite_setTextureRect(player->sprite_down, player->frame_rect_down);
    }
}

void update_player_elec(jet_t *player, float time)
{
    sfSprite_setPosition(player->sprite_elec, player->position_droit);
    player->elapsed_time_elec += time;
    if (player->elapsed_time_elec >= player->frame_duration_elec) {
        player->elapsed_time_elec -= player->frame_duration_elec;
        player->current_frame_elec = (player->current_frame_elec + 1) % 4;
        player->frame_rect_elec.left = player->current_frame_elec * 126;
        sfSprite_setTextureRect(player->sprite_elec, player->frame_rect_elec);
    }
}

void update_player_vol(jet_t *player, float time)
{
    player->elapsed_time_vol += time;
    if (player->elapsed_time_vol >= player->frame_duration_vol) {
        player->elapsed_time_vol -= player->frame_duration_vol;
        player->current_frame_vol = (player->current_frame_vol + 1) % 4;
        player->frame_rect_vol.left = player->current_frame_vol * player->frame_rect_vol.width;
        sfSprite_setTextureRect(player->sprite_vol, player->frame_rect_vol);
    }
}

void pos(jet_t *player)
{
    player->current_frame = 0;
    player->current_frame1 = 0;
    player->frame_duration = 0.15f;
    player->frame_duration1 = 0.10f;
    player->elapsed_time = 1.0f;
    player->elapsed_time1 = 1.0f;
    sfSprite_setPosition(player->sprite_droit, player->position_droit);
    sfSprite_setPosition(player->sprite_coin, player->position_coin);
}
