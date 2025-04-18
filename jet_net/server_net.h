#pragma once

#define MAX_CLIENTS 2
int init_server(int port);
int accept_client(int server_fd);
