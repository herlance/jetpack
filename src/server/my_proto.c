/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** my_proto.c
*/
#include "../../include/server.h"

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

void send_sync(sync_t *sync)
{
    char buffer[128];

    snprintf(buffer, sizeof(buffer), "SYNC %d %d %d %d",
    sync->p1_x, sync->p1_y, sync->p2_x, sync->p2_y);
    message_sender(sync->fd, buffer);
}

bool parse_action_jump(const char *msg)
{
    return starts_with(msg, "ACTION JUMP");
}
