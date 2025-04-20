/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** server_net.c
*/

#include "../../include/server.h"

int init_server(int port)
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(port)
    };

    if (server_fd < 0)
        return 84;
    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
        return 84;
    if (listen(server_fd, MAX_CLIENTS) < 0)
        return 84;
    return server_fd;
}

int accept_client(int server_fd)
{
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);
    int client_fd = accept(server_fd,
        (struct sockaddr *)&client_addr, &addrlen);

    if (client_fd < 0) {
        perror("Erreur d'acceptation du client");
        return -1;
    }
    return client_fd;
}
