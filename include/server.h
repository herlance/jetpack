/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** my.h
*/

#ifndef _MY_H
    #define _MY_H
    #define MAP_SIZE 1000
    #define MAX_CLIENTS 150
    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <string.h>
    #include <fcntl.h>
    #include <stdbool.h>
    #include <SFML/Graphics.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include "client.h"

typedef struct {
    int fd;
    int id;
    char *buffer;
} client_t;

typedef struct coo {
    char **map;
    int lines;
    int cols;
} coo_t;

typedef struct sync_s {
    int fd;
    int p1_x;
    int p1_y;
    int p2_x;
    int p2_y;
} sync_t;

typedef struct player_s {
    int id;
    int x;
    int y;
    int score;
    bool state;
    bool flying;
    char *filename;
    client_t clients;
} player_t;

char *parse(char *filename);
int nb_lines(char const *str);
int nb_cols(char const *str);
char **my_str_to_word_array(char const *buffer);
char **get_map(char *filename);
player_t init_palyer(player_t player, int i);
void init_game(player_t player);
void check_player(char *str);
void game_start(player_t *players, client_t *clients, coo_t coo);
void game_prim(player_t *players, client_t *clients, coo_t coo, int i);
void send_waiting(int fd);
void send_game_started(int fd);
void send_game_over(int fd);
void send_player_dead(int fd, int player_id);
void send_coin_collected(int fd, int player_id, int score);
void send_update_pos(int fd, int player_id, int x, int y);
void send_sync(sync_t *sync);
bool parse_action_jump(const char *msg);
bool parse_action_coin(const char *msg);
bool parse_action_collision(const char *msg);
void message_sender(int fd, const char *msg);
bool starts_with(const char *str, const char *start);
int init_server(int port);
int accept_players(int server_fd, client_t *clients);
int accept_client(int server_fd);
void handle_client(int client_fd);
void *client_handler(void *arg);
void parse_args(int ac, char **av, int *port, char **map_path);
void usage(const char *str);
void start_game(client_t *clients, char *filename);

#endif
