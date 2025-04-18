/*
** EPITECH PROJECT, 2025
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** my.h
*/
// protocole.h

#ifndef PROTOCOLE_H
#define PROTOCOLE_H

#include <stdbool.h>

void send_waiting(int fd);
void send_game_started(int fd);
void send_game_over(int fd);
void send_player_dead(int fd, int player_id);
void send_coin_collected(int fd, int player_id, int score);
void send_update_pos(int fd, int player_id, int x, int y);
void send_sync(int fd, int p1_x, int p1_y, int p2_x, int p2_y);

bool parse_action_jump(const char *msg);
bool parse_action_coin(const char *msg);
bool parse_action_collision(const char *msg);

void message_sender(int fd, const char *msg);
bool starts_with(const char *str, const char *start);

#endif
