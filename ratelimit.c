#include "ratelimit.h"
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>

#define MAX_BUCKETS 1024
static bucket_t buckets[MAX_BUCKETS];
static int CAP=5;            // burst
static double REFILL=2.5;    // tokens/sec (≈5 req / 2 sec)

static double now_sec(){
  struct timeval tv; gettimeofday(&tv,NULL);
  return tv.tv_sec + tv.tv_usec/1e6;
}

static int idx_for(const char* ip){
  unsigned long h=5381; for(const char* p=ip;*p;p++) h=((h<<5)+h)+*p;
  return (int)(h % MAX_BUCKETS);
}

void rl_init(int capacity, double refill){
  CAP=capacity; REFILL=refill;
  memset(buckets,0,sizeof(buckets));
}

int rl_allow(const char* ip){
  int i=idx_for(ip);
  bucket_t* b=&buckets[i];
  double t=now_sec();
  if(strcmp(b->ip,ip)!=0){ strncpy(b->ip,ip,sizeof(b->ip)-1); b->tokens=CAP; b->last=t; }

  // refill
  double elapsed=t-b->last;
  b->tokens += elapsed*REFILL;
  if(b->tokens>CAP) b->tokens=CAP;
  b->last=t;

  if(b->tokens>=1.0){ b->tokens-=1.0; return 1; }
  return 0;
}
