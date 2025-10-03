#ifndef THREADPOOL_H
#define THREADPOOL_H
#include <pthread.h>

typedef void (*work_fn)(void*);

typedef struct job {
  work_fn fn;
  void* arg;
  struct job* next;
} job_t;

typedef struct {
  pthread_t* threads;
  int nthreads;

  job_t* head; job_t* tail;
  pthread_mutex_t mu;
  pthread_cond_t  cv;
  int stop;
} tpool_t;

int  tpool_init(tpool_t* p, int nthreads);
void tpool_submit(tpool_t* p, work_fn fn, void* arg);
void tpool_shutdown(tpool_t* p);

#endif
