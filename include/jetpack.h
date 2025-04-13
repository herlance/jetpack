/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jetpack.h
*/

#ifndef JETPACK_H
    #define JETPACK_H
    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>
    #include <SFML/Audio.h>
    #include <stdbool.h>
    #include <stdlib.h>
    
    typedef struct player_s {
        sfSprite *sprite;
        sfTexture *texture;
        sfVector2f pos;
        sfVector2f velocity;
        sfVector2f gravity;
        int score;
        bool alive;
    } player_t;

    typedef struct map_s {
        char **grid;
        int width;
        int height;
    } map_t;
    
    typedef struct jet_s {
        sfRenderWindow *window;
        sfView *view;
        sfTexture *texture_bg;
        sfSprite *sprite_bg;
        sfSprite *sprite;
        sfTexture *texture_coin;
        sfSprite *sprite_coin;
        sfTexture *texture_obstacle;
        sfSprite *sprite_obstacle;
        player_t player1;
        player_t player2;
        map_t map;
        sfMusic *music;
        sfVector2f map_pos;
        sfMusic* newMusic;
    } jet_t;
    
    void set_window(jet_t *game);
    void set_player(player_t *player, const char *texture_path);
    void load_map(jet_t *game, const char *filename);
    void update_game_state(jet_t *game);
    void game_loop(jet_t *game);
    void destroy_window(jet_t *game);
#endif
