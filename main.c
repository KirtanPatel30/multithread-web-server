#include "server.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc,char**argv){
  int port = (argc>1)? atoi(argv[1]) : 8080;
  server_t s;
  if(server_listen(&s,port)<0){ perror("listen"); return 1; }
  server_run(&s);
  puts("\nGraceful shutdown complete.");
  return 0;
}
