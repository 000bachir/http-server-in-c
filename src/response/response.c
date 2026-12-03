#include "response.h"
#include "../utils/http.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *status_line_error = "HTTP/1.1 500 Internal Server Error\r\n\r\n";

const http_status_entry http_statuses[HTTP_STATUS_COUNT] = {
    {HTTP_OK, "OK"},
    {HTTP_NOT_FOUND, "NOT FOUND"},
    {HTTP_INTERNAL_SERVER_ERROR, "Internal Server Error"}};

static void set_http_headers(http_response *response, const char *headers);

void print_hex(const char *str, size_t len) {
  for (size_t i = 0; i < len; i++) {
    printf("%02x", str[i]);
  }
  printf("\n");
}

void debug_response(http_response *response) {
  printf("Version: %s\t", response->version);
  print_hex(response->version, strlen(response->version));
  printf("Status: %d %s\t", response->status.code, response->status.reason);
  print_hex(response->status.reason, strlen(response->status.reason));
  printf("Headers:\t");
  for (int i = 0; i < response->header_count; i++) {
    printf("%s: %s\t", response->headers[i].name, response->headers[i].value);
    print_hex(response->headers[i].name, strlen(response->headers[i].name));
  }
  printf("Body: %s\t", response->body);
  print_hex(response->body, response->body_length);
}
char *build_http_response(const char *version, http_status_code code,
                          const char *body, size_t length,
                          const char *headers) {
  http_response *response = malloc(sizeof(http_response));
  if (!response) {
    fprintf(stderr, "Error : Unable to allocate memory for response\n");
    return NULL;
  };
  init_http_response(response, version);
  set_http_status(response, code);
  if (headers) {
    set_http_headers(response, headers);
  };
  if (body) {
    set_http_body(response, body, length);
  };
  char *response_str = format_http_response(response);

#ifdef DEBUG
  printf("===Response===\n");
  debug_response(response);
  printf("===Response===\n");
#endif

  cleanup_http_response(response);
  return response_str;
};

void init_http_response(http_response *response, const char *version) {
  if (response) {
    response->version = version ? strdup(version) : strdup("HTTP/1.1");
    response->status = http_statuses[0];
    response->header_count = 0;
    response->body = NULL;
    response->body_length = 0;
  }
}
void cleanup_http_response(http_response *response) {
  if (response) {
    if (response->version) {
      free((void *)response->version);
      response->version = NULL;
    }

    for (int i = 0; i < response->header_count; i++) {
      if (response->headers[i].name) {
        free((void *)response->headers[i].name);
        response->headers[i].name = NULL;
      }
      if (response->headers[i].value) {
        free((void *)response->headers[i].value);
        response->headers[i].value = NULL;
      }
    }
  }
  response->header_count = 0;
  if (response->body) {
    free(response->body);
    response->body = NULL;
    response->body_length = 0;
  }
}

void set_http_status(http_response *response, http_status_code code) {
  assert(response);
  response->status.code = code;
  response->status.reason = find_http_status(code)->reason;
};

const http_status_entry *find_http_status(http_status_code code) {
  for (size_t i = 0; i < HTTP_STATUS_COUNT; i++) {
    if (http_statuses[i].code == code) {
      return &http_statuses[i];
    };
  };
  return NULL;
};
int add_http_header(http_response *response, const char *name,
                    const char *value) {
  if (response && response->header_count < HTTP_MAX_HEADERS) {
    response->headers[response->header_count].name = strdup(name);
    response->headers[response->header_count].value = strdup(value);
    if (response->headers[response->header_count].name &&
        response->headers[response->header_count].value) {
      response->header_count++;
      return 0;
    };
  } else {
    fprintf(stderr, "Error: Unable to allocate memory for header\n");
    return -1;
  }
  fprintf(stderr, "Error: Exceeded maximum headers or null response\n");
  return -1;
}
