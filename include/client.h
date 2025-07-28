/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jetpack.h
*/

#ifndef JETPACK_H
    #define JETPACK_H
    #define MAP_WIDTH 100
    #define MAP_HEIGHT 30

    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>
    #include <SFML/Audio.h>
    #include <stdbool.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <string.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>

typedef struct jet_s {
    sfEvent event;
    sfRenderWindow *window;
    sfView *view;
    sfEvent newEvent;
    sfIntRect rect0;
    sfSprite *sprite0;
    sfSprite *sprite1;
    sfTexture *texture;
    sfTexture *texture0;
    sfTexture *texture1;
    sfIntRect rect;
    sfClock *clock;
    sfTime time;
    sfVector2f move;
    sfVector2f position;
    int frame;
    sfSprite *sprite_bg;
    sfTexture *texture_bg;
    sfSprite *sprite_coin;
    sfTexture *texc;
    sfSprite *sprite_droit;
    sfTexture *texp;
    sfSprite *sprite_haut;
    sfTexture *texture_haut;
    sfTexture *texture_obstacle;
    sfSprite *sprite_obstacle;
    sfMusic *music;
    sfVector2f map_pos;
    sfVector2f map_pos1;
    sfMusic* newMusic;
    sfVector2f velocity;
    sfVector2f velocity1;
    sfVector2f position_droit;
    sfVector2f position_coin;
    float speed;
    sfIntRect frame_rect;
    sfIntRect frame_rect1;
    int current_frame;
    int current_frame1;
    float frame_duration;
    float frame_duration1;
    float elapsed_time;
    float elapsed_time1;
    sfSprite **coins;
    sfVector2f *coin_positions;
    int coin_count;
    int sock;
    int player_id;
    sfIntRect frame_rect_vol;
    int current_frame_vol;
    float elapsed_time_vol;
    float frame_duration_vol;
    sfSprite *sprite_vol;
    sfBool isFlying;
    float velocityY;
    float gravity;
    // Ligne 3 — abaissement
    sfSprite *sprite_down;
    sfIntRect frame_rect_down;
    int current_frame_down;
    float elapsed_time_down;
    float frame_duration_down;
    sfBool isCrouching;

    // Ligne 4 — électrocution
    sfSprite *sprite_elec;
    sfIntRect frame_rect_elec;
    int current_frame_elec;
    float elapsed_time_elec;
    float frame_duration_elec;
    sfBool isElectrocuted;

} jet_t;

void pos(jet_t *player);
void update(jet_t *player, float time);
void set_window(jet_t *game);
void load_map(jet_t *game, const char *filename);
void update_game_state(jet_t *game);
void game_loop(jet_t *game);
void destroy_window(jet_t *game);
void set_texture(jet_t *game);
void events(jet_t *game);
void init_game_t(jet_t *game);
void game_loop(jet_t *game);
void destroy_window(jet_t *game);
void init_player_droit(jet_t *player);
//void init_player_droit1(jet_t *player);
void update_player_droit(jet_t *player, float time);
void manage_view_map(jet_t *d);
int connect_client(char *ip, int port);
void net_suit(int id, int x, int y, jet_t *game);
void update_player_vol(jet_t *player, float time);
void update_player_down(jet_t *player, float time);
void update_player_elec(jet_t *player, float time);
#endif
