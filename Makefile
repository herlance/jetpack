##
## EPITECH PROJECT, 2024
## B-NWP-400-COT-4-1-jetpack-feller.agla
## File description:
## Makefile
##

CC      = gcc
CFLAGS  = -Wall -Wextra -Werror
LDFLAGS = -lcsfml-graphics -lcsfml-window -lcsfml-system

SRV_SRC = $(wildcard *.c)
CLI_SRC = $(wildcard *.c)

SRV_OBJ= jetpack_server
CLI_OBJ = jetpack_client

all: server client

server:
	$(CC) $(CFLAGS) -o $(SRV_OBJ) $(SRV_SRC) $(LDFLAGS)

client:
	$(CC) $(CFLAGS) -o $(CLI_OBJ) $(CLI_SRC) $(LDFLAGS)

clean:
	rm -f $(SRV_BIN) $(CLI_OBJ)

fclean: clean

re: fclean all
