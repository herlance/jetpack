/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** jet_game.c
*/

#include "../../include/server.h"

bool parse_action_coin(const char *msg)
{
    return starts_with(msg, "ACTION COIN");
}

bool parse_action_collision(const char *msg)
{
    return starts_with(msg, "ACTION COLLISION");
}

player_t init_palyer(player_t player, int i)
{
    player.x = 0;
    player.y = 0;
    player.id = i;
    player.state = true;
    player.flying = false;
    player.score = 0;
    return player;
}

void game_prim(player_t *players, client_t *clients, coo_t coo, int i)
{
    if (players[i].flying && players[i].y > 0)
        players[i].y--;
    else if (!players[i].flying && players[i].y < coo.lines - 1)
        players[i].y++;
    if (players[i].x < 0)
        players[i].x = 0;
    if (players[i].x >= coo.cols)
        players[i].x = coo.cols - 1;
    if (coo.map[players[i].y][players[i].x] == 'c') {
        players[i].score += 10;
        send_coin_collected(clients[i].fd, players[i].id, players[i].score);
    }
    if (coo.map[players[i].y][players[i].x] == 'e') {
        players[i].state = false;
        send_player_dead(clients[0].fd, players[i].id);
        send_player_dead(clients[1].fd, players[i].id);
    }
    send_update_pos(clients[0].fd, players[i].id, players[i].x, players[i].y);
    send_update_pos(clients[1].fd, players[i].id, players[i].x, players[i].y);
}

void game_start(player_t *players, client_t *clients, coo_t coo)
{
    while (players[0].state && players[1].state) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (parse_action_jump(clients->buffer)) {
                players[i].flying = true;
            }
            game_prim(players, clients, coo, i);
        }
        if (players[0].x >= coo.cols || players[1].x >= coo.cols) {
            send_game_over(clients[0].fd);
            send_game_over(clients[1].fd);
            break;
        }
        usleep(100000);
    }
}
