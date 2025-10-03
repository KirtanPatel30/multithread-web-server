#include "server.h"
#include "threadpool.h"
#include "router.h"
#include "ratelimit.h"

#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

static server_t* G=0;
static tpool_t pool;

static void sigint(int _){ (void)_; if(G){ G->running=0; close(G->listen_fd); } }

typedef struct { server_t* s; int fd; char ip[64]; } jobarg;

static void serve_one(void* a){
  jobarg* ja=(jobarg*)a;
  __sync_add_and_fetch(&ja->s->active_workers,1);
  handle_client(ja->s, ja->fd, ja->ip);
  __sync_sub_and_fetch(&ja->s->active_workers,1);
  free(ja);
}

int server_listen(server_t* s, int port){
  s->port=port; s->running=1; s->total_requests=0; s->active_workers=0; s->start_time=time(NULL);
  rl_init(8,4.0); // 8 burst, ~4 req/sec refill per IP

  s->listen_fd = socket(AF_INET,SOCK_STREAM,0);
  int opt=1; setsockopt(s->listen_fd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

  struct sockaddr_in addr={0};
  addr.sin_family=AF_INET; addr.sin_addr.s_addr=htonl(INADDR_ANY); addr.sin_port=htons(port);
  if(bind(s->listen_fd,(struct sockaddr*)&addr,sizeof(addr))<0) return -1;
  if(listen(s->listen_fd,1024)<0) return -1;

  return 0;
}

void server_run(server_t* s){
  signal(SIGINT,sigint); G=s;
  tpool_init(&pool, 8);

  printf("Listening on http://localhost:%d\n", s->port);
  while(s->running){
    struct sockaddr_in cli; socklen_t cl=sizeof(cli);
    int cfd=accept(s->listen_fd,(struct sockaddr*)&cli,&cl);
    if(cfd<0){ if(!s->running) break; continue; }
    char ip[64]; inet_ntop(AF_INET,&cli.sin_addr,ip,sizeof(ip));

    jobarg* ja=malloc(sizeof(jobarg));
    ja->s=s; ja->fd=cfd; strncpy(ja->ip,ip,sizeof(ja->ip)-1); ja->ip[63]=0;
    tpool_submit(&pool, serve_one, ja);
  }
  tpool_shutdown(&pool);
}

void server_stop(server_t* s){ s->running=0; close(s->listen_fd); }
