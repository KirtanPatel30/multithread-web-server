#include "threadpool.h"
#include <stdlib.h>

static void* worker(void* arg){
  tpool_t* p=(tpool_t*)arg;
  for(;;){
    pthread_mutex_lock(&p->mu);
    while(!p->stop && p->head==NULL) pthread_cond_wait(&p->cv,&p->mu);
    if(p->stop && p->head==NULL){ pthread_mutex_unlock(&p->mu); break; }
    job_t* j=p->head; p->head=j->next; if(!p->head) p->tail=NULL;
    pthread_mutex_unlock(&p->mu);
    j->fn(j->arg);
    free(j);
  }
  return NULL;
}

int tpool_init(tpool_t* p,int n){
  p->nthreads=n; p->head=p->tail=NULL; p->stop=0;
  pthread_mutex_init(&p->mu,NULL); pthread_cond_init(&p->cv,NULL);
  p->threads=calloc(n,sizeof(pthread_t));
  for(int i=0;i<n;i++) pthread_create(&p->threads[i],NULL,worker,p);
  return 0;
}

void tpool_submit(tpool_t* p, work_fn fn, void* arg){
  job_t* j=malloc(sizeof(job_t)); j->fn=fn; j->arg=arg; j->next=NULL;
  pthread_mutex_lock(&p->mu);
  if(p->tail) p->tail->next=j; else p->head=j; p->tail=j;
  pthread_cond_signal(&p->cv);
  pthread_mutex_unlock(&p->mu);
}

void tpool_shutdown(tpool_t* p){
  pthread_mutex_lock(&p->mu); p->stop=1; pthread_cond_broadcast(&p->cv); pthread_mutex_unlock(&p->mu);
  for(int i=0;i<p->nthreads;i++) pthread_join(p->threads[i],NULL);
  free(p->threads);
  // drain remaining jobs (should be none)
  while(p->head){ job_t* j=p->head; p->head=j->next; free(j); }
  pthread_mutex_destroy(&p->mu); pthread_cond_destroy(&p->cv);
}
