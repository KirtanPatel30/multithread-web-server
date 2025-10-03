#ifndef SERVER_H
#define SERVER_H
#include <stdint.h>
#include <time.h>

typedef struct {
  int listen_fd;
  int port;
  int running;
  time_t start_time;
  volatile uint64_t total_requests;
  volatile int active_workers;
} server_t;

int  server_listen(server_t* s, int port);
void server_run(server_t* s);
void server_stop(server_t* s);

#endif
