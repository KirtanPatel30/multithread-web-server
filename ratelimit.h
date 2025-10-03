#ifndef RATELIMIT_H
#define RATELIMIT_H
#include <time.h>

typedef struct {
  char ip[64];
  double tokens;
  double last; // seconds
} bucket_t;

void rl_init(int capacity, double refill_per_sec);
int  rl_allow(const char* ip); // returns 1 if allowed, 0 if rate-limited

#endif
