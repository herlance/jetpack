/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** my_protocol.c
*/

#include "../../include/server.h"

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
