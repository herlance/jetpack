##
## EPITECH PROJECT, 2024
## B-NWP-400-COT-4-1-jetpack-feller.agla
## File description:
## Makefile
##

SRV_SRC = $(wildcard *.c)
CLI_SRC = $(wildcard *.c)

SRV_OBJ= jetpack_server
CLI_OBJ = jetpack_client

all: server client

server:
	$(CC) $(CFLAGS) -o $(SRV_OBJ) $(SRV_SRC) -lcsfml-graphics -lcsfml-window -lcsfml-system

client:
	$(CC) $(CFLAGS) -o $(CLI_OBJ) $(CLI_SRC) -lcsfml-graphics -lcsfml-window -lcsfml-system

clean:
	rm -f $(SRV_OBJ) $(CLI_OBJ)

fclean: clean

re: fclean all
