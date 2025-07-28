##
## EPITECH PROJECT, 2024
## B-NWP-400-COT-4-1-jetpack-feller.agla
## File description:
## Makefile
##

SRV_SRC = $(wildcard src/server/*.c)

CLI_SRC =  $(wildcard src/client/*.c)

SRV_OBJ= jetpack_server
CLI_OBJ = jetpack_client
LIBS = -lcsfml-audio -lcsfml-graphics -lcsfml-window -lcsfml-system -g3 -lm

all: server client

server:
	$(CC) $(CFLAGS) -o $(SRV_OBJ) $(SRV_SRC) $(LIBS)

client:
	$(CC) $(CFLAGS) -o $(CLI_OBJ) $(CLI_SRC) $(LIBS)

clean:
	rm -f $(SRV_OBJ) $(CLI_OBJ)

fclean: clean

re: fclean all
