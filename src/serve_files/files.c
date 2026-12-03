#include <limits.h>
#include <linux/limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

#define PUBLIC_DIR "public"

static const char *get_mime_type(const char *path) {
  const char *extension = strchr(path, '.');
  if (!extension)
    return "application/octet-stream";
  if (!strcasecmp(extension, ".html") || !strcasecmp(extension, ".htm")) {
    return "text/html; charset=UTF-8";
  };
  if (!strcasecmp(extension, ".css")) {
    return "text/html; charset=UTF-8";
  };
  if (!strcasecmp(extension, ".js")) {
    return "application/javascript";
  };
  if (!strcasecmp(extension, ".json")) {
    return "application/json";
  }
  if (!strcasecmp(extension, ".png")) {
    return "image/png";
  }

  if (!strcasecmp(extension, ".jpeg") || !strcasecmp(extension, ".jpg")) {
    return "image/jpeg";
  };
  if (!strcasecmp(extension, ".gif")) {
    return "image/gif";
  }
  if (!strcasecmp(extension, ".svg")) {
    return "image/svg+xml";
  }
  if (!strcasecmp(extension, ".ico")) {
    return "image/x-icon";
  }
  if (!strcasecmp(extension, ".txt")) {
    return "text/plain";
  }
  return "application/octet-stream";
};

static int send_all(int fd, const char *data, size_t len) {
  size_t sent = 0;
  while (sent < len) {
    ssize_t n = send(fd, data + sent, len - sent, MSG_NOSIGNAL);
    if (n <= 0)
      return -1;
    sent += (size_t)n;
  }
  return 0;
};

void serve_static(int client_fd, const char *url_path) {
  char clean[256];
  strncpy(clean, url_path, sizeof(clean) - 1);
  clean[sizeof(clean) - 1] = '\0';

  char *q = strchr(clean, '?');
  if (q)
    *q = '\0';

  if (strcmp(clean, "/") == 0)
    strcpy(clean, "/index.html");
  char full_path[PATH_MAX];

  snprintf(full_path, sizeof(full_path), "%s%s", PUBLIC_DIR, clean);
  char root[PATH_MAX], resolved[PATH_MAX];
  if (!realpath(PUBLIC_DIR, root) || !realpath(full_path, resolved)) {
    send_response(client_fd, 404, "NOT found", "text/plain", "404 Not found");
    return;
  }

  size_t root_len = strlen(root);
  if (strncmp(resolved, root, root_len) != 0 || resolved[root_len] != '/') {
    send_response(client_fd, 403, "Forbidden", "text/plain", "403 Forbidden");
  }
}
