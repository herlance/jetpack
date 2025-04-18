#include "my_protocol.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void message_sender(int fd, const char *msg)
{
    dprintf(fd, "%s\n", msg);
}

bool starts_with(const char *str, const char *prefix)
{
    return strncmp(str, prefix, strlen(prefix)) == 0;
}

void send_waiting(int fd)
{
    message_sender(fd, "WAITING_FOR_PLAYERS");
}

void send_game_started(int fd)
{
    message_sender(fd, "GAME_STARTED");
}

void send_game_over(int fd)
{
    message_sender(fd, "GAME_OVER");
}

void send_player_dead(int fd, int player_id)
{
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "PLAYER_DEAD %d", player_id);
    message_sender(fd, buffer);
}

void send_coin_collected(int fd, int player_id, int score)
{
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "COIN_COLLECTED %d %d", player_id, score);
    message_sender(fd, buffer);
}

void send_update_pos(int fd, int player_id, int x, int y)
{
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "UPDATE_POS %d %d %d", player_id, x, y);
    message_sender(fd, buffer);
}

void send_sync(int fd, int p1_x, int p1_y, int p2_x, int p2_y)
{
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "SYNC %d %d %d %d", p1_x, p1_y, p2_x, p2_y);
    message_sender(fd, buffer);
}

bool parse_action_jump(const char *msg)
{
    return starts_with(msg, "ACTION JUMP");
}

bool parse_action_coin(const char *msg)
{
    return starts_with(msg, "ACTION COIN");
}

bool parse_action_collision(const char *msg)
{
    return starts_with(msg, "ACTION COLLISION");
}
