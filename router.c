#include "router.h"
#include "ratelimit.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

static long fib(int n){ if(n<=1) return n; long a=0,b=1; for(int i=2;i<=n;i++){ long c=a+b; a=b; b=c;} return b; }

static const char* getq(const char* query,const char* key){
  static char val[64];
  val[0]=0;
  const char* p=query;
  size_t klen=strlen(key);
  while(p && *p){
    const char* eq=strchr(p,'=');
    const char* amp=strchr(p,'&');
    if(!eq) break;
    if(amp && amp<eq){ p=amp+1; continue; }
    if((size_t)(eq-p)==klen && strncmp(p,key,klen)==0){
      size_t vlen = amp? (size_t)(amp-eq-1) : strlen(eq+1);
      if(vlen>=sizeof(val)) vlen=sizeof(val)-1;
      memcpy(val,eq+1,vlen); val[vlen]=0; return val;
    }
    p = amp? amp+1 : NULL;
  }
  return "";
}

void handle_client(server_t* s, int fd, const char* ip){
  http_req r; memset(&r,0,sizeof(r));
  strncpy(r.ip,ip,sizeof(r.ip)-1);
  if(http_parse_request(fd,&r)!=0){ close(fd); return; }

  if(!rl_allow(ip)){
    const char* body="Too Many Requests\n";
    http_send(fd,429,"Too Many Requests","text/plain",body,strlen(body));
    close(fd); return;
  }

  __sync_add_and_fetch(&s->total_requests,1);

  if(!strcmp(r.method,"GET") && (!strcmp(r.path,"/") || !strcmp(r.path,"/index"))){
    http_send_file(fd,"index.html");
  }
  else if(!strcmp(r.method,"GET") && !strcmp(r.path,"/hello")){
    const char* body="Hello from your multithreaded C server 👋\n";
    http_send(fd,200,"OK","text/plain",body,strlen(body));
  }
  else if(!strcmp(r.method,"GET") && !strncmp(r.path,"/static/",8)){
    http_send_file(fd, r.path+8);
  }
  else if(!strcmp(r.method,"GET") && !strcmp(r.path,"/compute")){
    const char* task=getq(r.query,"task");
    if(strcmp(task,"fib")==0){
      int n=atoi(getq(r.query,"n"));
      if(n<0||n>92){ const char* b="n must be 0..92\n"; http_send(fd,400,"Bad Request","text/plain",b,strlen(b)); }
      else{
        long f=fib(n);
        char buf[128]; int len=snprintf(buf,sizeof(buf),"fib(%d)=%ld\n",n,f);
        http_send(fd,200,"OK","text/plain",buf,len);
      }
    } else {
      const char* b="unknown task\n"; http_send(fd,400,"Bad Request","text/plain",b,strlen(b));
    }
  }
  else if(!strcmp(r.method,"GET") && !strcmp(r.path,"/metrics")){
    time_t now=time(NULL); long up=(long)(now - s->start_time);
    char buf[256];
    int len=snprintf(buf,sizeof(buf),
      "uptime_seconds %ld\n"
      "total_requests %llu\n",
      up, (unsigned long long)s->total_requests);
    http_send(fd,200,"OK","text/plain",buf,len);
  }
  else{
    const char* body="Not Found\n";
    http_send(fd,404,"Not Found","text/plain",body,strlen(body));
  }
  close(fd);
}
