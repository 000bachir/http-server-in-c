#ifndef RESPONSE_H
#define RESPONSE_H
#include "../utils/http.h"
#include <stddef.h>

typedef enum {
  HTTP_OK = 200,
  HTTP_NOT_FOUND = 404,
  HTTP_INTERNAL_SERVER_ERROR = 500
} http_status_code;

typedef struct {
  http_status_code code;
  const char *reason;
} http_status_entry;

typedef struct {
  const char *name;
  const char *value;
} http_header;

typedef struct {
  const char *version;
  http_status_entry status;
  http_header headers[HTTP_MAX_HEADERS];
  int header_count;
  char *body;
  size_t body_length;
} http_response;

extern const http_status_entry http_statuses[HTTP_STATUS_COUNT];

char *build_http_response(const char *version, http_status_code code,
                          const char *body, size_t length, const char *headers);

void init_http_response(http_response *response, const char *version);

void cleanup_http_response(http_response *response);

void set_http_status(http_response *response, http_status_code code);
const http_status_entry *find_http_status(http_status_code code);

int add_http_header(http_response *response, const char *name,
                    const char *value);
void set_http_body(http_response *response, const char *body, size_t length);
char *format_http_response(const http_response *response);
const http_status_entry *find_http_status(http_status_code code);

#endif RESPONSE_H
