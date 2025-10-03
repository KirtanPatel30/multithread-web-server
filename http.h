#ifndef HTTP_H
#define HTTP_H
#include <stddef.h>

typedef struct {
  char method[8];
  char path[256];
  char query[256];
  char ip[64];
} http_req;

int  http_parse_request(int fd, http_req* out); // returns 0 ok, -1 error
void http_send(int fd, int status, const char* status_text,
               const char* ctype, const char* body, size_t blen);
void http_send_file(int fd, const char* path); // from ./public/
#endif
