#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "server_net.h"
#include "my_protocol.h"

#define MAX_CLIENTS 2

typedef struct {
    int fd;
    int id;
} client_t;

void usage(const char *str)
{
    fprintf(stderr, "Usage: %s -p <port> -m <map_file>\n", str);
    exit(84);
}

void parse_args(int ac, char **av, int *port, char **map_path)
{
    for (int i = 1; i < ac; i++) {
        if (strcmp(av[i], "-p") == 0 && i + 1 < ac)
            *port = atoi(av[i++]);
        else if (strcmp(av[i], "-m") == 0 && i + 1 < ac)
            *map_path = av[i++];
        else
            usage(av[0]);
    }

    if (*port == 0 || *map_path == NULL)
        usage(av[0]);
}

int accept_players(int server_fd, client_t *clients)
{
    printf("Serveur démarré. En attente de joueurs...\n");

    for (int i = 0; i < MAX_CLIENTS; i++) {
        int fd = accept_client(server_fd);
        if (fd < 0) {
            perror("Erreur lors de l'acceptation d'un client");
            return 84;
        }

        clients[i].fd = fd;
        clients[i].id = i;
        send_waiting(fd);
        printf("Client %d connecté.\n", i + 1);
    }
    return 0;
}

void start_game(client_t *clients)
{
    for (int i = 0; i < MAX_CLIENTS; i++)
        send_game_started(clients[i].fd);
}

void closer(client_t *clients, int server_fd)
{
    for (int i = 0; i < MAX_CLIENTS; i++)
        close(clients[i].fd);
    close(server_fd);
}

int main(int ac, char **av)
{
    int port = 0;
    char *map_path = NULL;

    parse_args(ac, av, &port, &map_path);
    int server_fd = init_server(port);
    if (server_fd < 0)
        return 84;
    client_t clients[MAX_CLIENTS];
    if (accept_players(server_fd, clients) < 0)
        return 84;

    start_game(clients);

    printf("Game can start !\n"); //pas forcé cette ligne
    // Ici tu vas ajouter le chargement de la map + boucle de jeu
    closer(clients, server_fd);
    return 0;
}
