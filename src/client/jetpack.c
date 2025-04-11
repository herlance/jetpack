/*
** EPITECH PROJECT, 2024
** B-NWP-400-COT-4-1-jetpack-feller.agla
** File description:
** main.c
*/

#include "../../include/my.h"


void closed(sfRenderWindow *window, sfEvent event)
{
    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
    }
}

int main(int ac, char **av)
{
    sfEvent event;
    sfVideoMode mode = {1920, 1080, 128};
    sfRenderWindow *window = sfRenderWindow_create
        (mode, "JETPACK", sfResize | sfClose, NULL);

    if (!window) {
        printf("Erreur lors de la création de la fenêtre SFML\n");
        return 1;
    }
    while (sfRenderWindow_isOpen(window)) {
        closed(window, event);
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_display(window);
    }
    sfRenderWindow_destroy(window);
    return 0;
}
