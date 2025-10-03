#ifndef ROUTER_H
#define ROUTER_H
#include "server.h"
#include "http.h"

void handle_client(server_t* s, int client_fd, const char* client_ip);

#endif
