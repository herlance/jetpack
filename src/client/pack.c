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
    game->texture_bg = sfTexture_createFromFile("assets/images/background.png", NULL);
    sfSprite_setTexture(game->sprite_bg, game->texture_bg, sfTrue);
    sfSprite_setPosition(game->sprite_bg, (sfVector2f){0, -500});
    sfSprite_setScale(game->sprite_bg, (sfVector2f){2, 5});
    game->music = sfMusic_createFromFile("assets/song/theme.ogg");
    sfMusic_setLoop(game->music, sfTrue);
    sfMusic_play(game->music);
}

void init_player_droit(jet_t *player)
{
    player->texture_droit = sfTexture_createFromFile("assets/images/player_sprite_sheet.png",
    NULL);
    player->sprite_droit = sfSprite_create();
    sfSprite_setTexture(player->sprite_droit, player->texture_droit, sfTrue);
    player->velocity = (sfVector2f){0, 0};
    player->frame_rect = (sfIntRect){0, 0, 128, 128};
    player->position_droit = (sfVector2f){0.0f, 700.0f};
    player->speed = 0.0f;
    player->current_frame = 1;
    player->frame_duration = 15.5f;
    player->elapsed_time = 0.0f;
    sfSprite_setPosition(player->sprite_droit, player->position_droit);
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
        player->frame_rect.left = (player->current_frame * player->frame_rect.width);
        sfSprite_setTextureRect(player->sprite_droit, player->frame_rect);
    }
}

void manage_view_map(jet_t *d)
{
    if (d->map_pos.x > -1510)
        d->map_pos.x -= 10;
    if (d->map_pos.x > 0.0)
        d->map_pos.x = 0.0;
    sfSprite_setPosition(d->sprite_bg,
    (sfVector2f){d->map_pos.x, -500});
}  

void events(jet_t *game)
{
    while (sfRenderWindow_pollEvent(game->window, &game->event))
        if (game->event.type == sfEvtClosed || 
            (game->event.type == sfEvtKeyPressed && game->event.key.code == sfKeyEscape))
                sfRenderWindow_close(game->window);
}

void init_game_components(jet_t *game)
{
    game->clock = sfClock_create();
    init_player_droit(game);
}

void game_loop(jet_t *game)
{
    sfEvent event;
    float delta_time;
    
    init_game_components(game);
    while (sfRenderWindow_isOpen(game->window)) {
        events(game);
        manage_view_map(game);
        delta_time = sfTime_asMilliseconds(sfClock_restart(game->clock));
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
    sfSprite_destroy(game->sprite_droit);
    sfTexture_destroy(game->texture_bg);
    sfTexture_destroy(game->texture_droit);
    sfMusic_stop(game->music);
    sfMusic_destroy(game->music);
    sfClock_destroy(game->clock);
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


// #include "../../include/jetpack.h"
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h> // pour memset

// void set_window(jet_t *game)
// {
//     sfVideoMode mode = {1920, 1080, 32};
//     game->window = sfRenderWindow_create(mode, "JETPACK", sfClose, NULL);
//     if (!game->window) {
//         fprintf(stderr, "Erreur : création de la fenêtre échouée\n");
//         exit(84);
//     }
//     sfRenderWindow_setFramerateLimit(game->window, 60);
//     game->view = sfView_create();
//     game->map_pos = (sfVector2f){0, 0};
// }

// void set_texture(jet_t *game)
// {
//     game->sprite_bg = sfSprite_create();
//     game->texture_bg = sfTexture_createFromFile("assets/images/background.png", NULL);
//     if (!game->sprite_bg || !game->texture_bg) {
//         fprintf(stderr, "Erreur : chargement du fond échoué\n");
//         exit(84);
//     }
//     sfSprite_setTexture(game->sprite_bg, game->texture_bg, sfTrue);
//     sfSprite_setPosition(game->sprite_bg, (sfVector2f){0, -500});
//     sfSprite_setScale(game->sprite_bg, (sfVector2f){2, 5});

//     game->music = sfMusic_createFromFile("assets/song/theme.ogg");
//     if (!game->music) {
//         fprintf(stderr, "Erreur : chargement de la musique échoué\n");
//         exit(84);
//     }
//     sfMusic_setLoop(game->music, sfTrue);
//     sfMusic_play(game->music);
// }

// void init_player(jet_t *game)
// {
//     game->texture_droit = sfTexture_createFromFile("assets/images/player_sprite_sheet.png", NULL);
//     if (!game->texture_droit) {
//         fprintf(stderr, "Erreur : chargement de la texture joueur échoué\n");
//         exit(84);
//     }
//     game->sprite_droit = sfSprite_create();
//     if (!game->sprite_droit) {
//         fprintf(stderr, "Erreur : création du sprite joueur échouée\n");
//         exit(84);
//     }
//     sfSprite_setTexture(game->sprite_droit, game->texture_droit, sfTrue);

//     game->velocity = (sfVector2f){0, 0};
//     game->position_droit = (sfVector2f){0.0f, 700.0f};
//     game->frame_rect = (sfIntRect){0, 0, 128, 128};
//     game->speed = 400.0f;
//     game->current_frame = 1;
//     game->frame_duration = 0.15f; // en secondes
//     game->elapsed_time = 0.0f;

//     sfSprite_setPosition(game->sprite_droit, game->position_droit);
//     sfSprite_setTextureRect(game->sprite_droit, game->frame_rect);
// }

// void update_player(jet_t *game, float time)
// {
//     game->position_droit.x += game->velocity.x * game->speed * time;
//     game->position_droit.y += game->velocity.y * game->speed * time;
//     sfSprite_setPosition(game->sprite_droit, game->position_droit);

//     game->elapsed_time += time;
//     if (game->elapsed_time >= game->frame_duration) {
//         game->elapsed_time -= game->frame_duration;
//         game->current_frame = (game->current_frame + 1) % 4;
//         game->frame_rect.left = game->current_frame * game->frame_rect.width;
//         sfSprite_setTextureRect(game->sprite_droit, game->frame_rect);
//     }
// }

// void manage_view_map(jet_t *game)
// {
//     if (game->map_pos.x > -1510)
//         game->map_pos.x -= 10;
//     if (game->map_pos.x > 0.0)
//         game->map_pos.x = 0.0;
//     sfSprite_setPosition(game->sprite_bg, (sfVector2f){game->map_pos.x, -500});
// }

// void events(jet_t *game)
// {
//     while (sfRenderWindow_pollEvent(game->window, &game->event)) {
//         if (game->event.type == sfEvtClosed ||
//             (game->event.type == sfEvtKeyPressed && game->event.key.code == sfKeyEscape))
//             sfRenderWindow_close(game->window);
//         // gestion simple : flèches pour se déplacer
//         if (game->event.type == sfEvtKeyPressed) {
//             if (game->event.key.code == sfKeyRight)
//                 game->velocity.x = 1;
//             else if (game->event.key.code == sfKeyLeft)
//                 game->velocity.x = -1;
//             else if (game->event.key.code == sfKeyUp)
//                 game->velocity.y = -1;
//             else if (game->event.key.code == sfKeyDown)
//                 game->velocity.y = 1;
//         }
//         if (game->event.type == sfEvtKeyReleased) {
//             if (game->event.key.code == sfKeyRight || game->event.key.code == sfKeyLeft)
//                 game->velocity.x = 0;
//             if (game->event.key.code == sfKeyUp || game->event.key.code == sfKeyDown)
//                 game->velocity.y = 0;
//         }
//     }
// }

// void init_game(jet_t *game)
// {
//     set_window(game);
//     set_texture(game);
//     game->clock = sfClock_create();
//     init_player(game);
// }

// void game_loop(jet_t *game)
// {
//     float delta_time;

//     while (sfRenderWindow_isOpen(game->window)) {
//         events(game);
//         manage_view_map(game);

//         sfTime delta = sfClock_restart(game->clock);
//         delta_time = sfTime_asSeconds(delta);

//         update_player(game, delta_time);

//         sfRenderWindow_clear(game->window, sfBlack);
//         sfRenderWindow_drawSprite(game->window, game->sprite_bg, NULL);
//         sfRenderWindow_drawSprite(game->window, game->sprite_droit, NULL);
//         sfRenderWindow_display(game->window);
//     }
// }

// void destroy_window(jet_t *game)
// {
//     sfRenderWindow_destroy(game->window);
//     sfSprite_destroy(game->sprite_bg);
//     sfSprite_destroy(game->sprite_droit);
//     sfTexture_destroy(game->texture_bg);
//     sfTexture_destroy(game->texture_droit);
//     sfMusic_stop(game->music);
//     sfMusic_destroy(game->music);
//     sfClock_destroy(game->clock);
//     sfView_destroy(game->view);
// }

// int main(void)
// {
//     jet_t game;
//     memset(&game, 0, sizeof(jet_t));

//     init_game(&game);
//     game_loop(&game);
//     destroy_window(&game);

//     return 0;
// }
