#include "http.h"
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/socket.h>

static const char* guess_ctype(const char* p){
  const char* dot=strrchr(p,'.');
  if(!dot) return "text/plain; charset=utf-8";
  if(!strcmp(dot,".html")) return "text/html; charset=utf-8";
  if(!strcmp(dot,".css"))  return "text/css";
  if(!strcmp(dot,".js"))   return "application/javascript";
  if(!strcmp(dot,".png"))  return "image/png";
  if(!strcmp(dot,".jpg")||!strcmp(dot,".jpeg")) return "image/jpeg";
  return "text/plain; charset=utf-8";
}

int http_parse_request(int fd, http_req* r){
  char buf[2048]; int n=recv(fd,buf,sizeof(buf)-1,0); if(n<=0) return -1;
  buf[n]=0;
  // very small parser: METHOD SP PATH?QUERY SP HTTP/1.1
  sscanf(buf,"%7s %255s", r->method, r->path);
  // split query
  char* q=strchr(r->path,'?');
  if(q){ strncpy(r->query, q+1, sizeof(r->query)-1); *q='\0'; }
  else r->query[0]='\0';
  return 0;
}

void http_send(int fd,int status,const char* st,const char* ctype,
               const char* body,size_t blen){
  char hdr[512];
  int n=snprintf(hdr,sizeof(hdr),
    "HTTP/1.1 %d %s\r\n"
    "Content-Type: %s\r\n"
    "Content-Length: %zu\r\n"
    "Connection: close\r\n\r\n",
    status, st, ctype, blen);
  send(fd,hdr,n,0);
  if(body && blen) send(fd,body,blen,0);
}

void http_send_file(int fd, const char* rel){
  char path[512]; snprintf(path,sizeof(path),"public/%s", rel);
  int f=open(path,O_RDONLY);
  if(f<0){ const char* m="Not Found"; http_send(fd,404,"Not Found","text/plain",m,strlen(m)); return; }
  struct stat st; fstat(f,&st);
  char hdr[512];
  int n=snprintf(hdr,sizeof(hdr),
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: %s\r\n"
    "Content-Length: %zu\r\n"
    "Connection: close\r\n\r\n",
    guess_ctype(path), (size_t)st.st_size);
  send(fd,hdr,n,0);
  off_t off=0; char buf[8192];
  for(;;){
    ssize_t rd=read(f,buf,sizeof(buf)); if(rd<=0) break;
    send(fd,buf,rd,0);
  }
  close(f);
}
