#include "../utils/http.h"
#include <stddef.h>

#ifndef RESPONSE_H
#define RESPONSE_H

// Defines the HTTP status codes supported by our server.
// Each status code represents the result of an HTTP request.
typedef enum {
  HTTP_OK = 200,                   // Request completed successfully.
  HTTP_NOT_FOUND = 404,            // Requested resource was not found.
  HTTP_INTERNAL_SERVER_ERROR = 500 // Something went wrong on the server.
} http_status_code;

// Represents an HTTP status code and its corresponding reason phrase.
// Example: 200 -> "OK", 404 -> "Not Found".
typedef struct {
  http_status_code code; // Numeric HTTP status code.
  const char *reason;    // Human-readable description of the status code.
} http_status_entry;

// Represents a single HTTP header.
// Example: Content-Type: application/json
typedef struct {
  const char *name;  // Header name (e.g., "Content-Type").
  const char *value; // Header value (e.g., "application/json").
} http_header;

// Represents a complete HTTP response.
// This structure stores all the information needed to send a response
// from our server back to the client.
typedef struct {
  const char *version;      // HTTP version (e.g., "HTTP/1.1").
  http_status_entry status; // Response status code and reason phrase.
  http_header
      headers[HTTP_MAX_HEADERS]; // Array containing HTTP response headers.
  int header_count;              // Number of headers currently stored.
  char *body;                    // Pointer to the response body.
  size_t body_length;            // Length of the response body in bytes.
} http_response;

// Stores the supported HTTP status codes and their reason phrases.
// The actual array is defined in a .c source file.
extern const http_status_entry http_statuses[HTTP_STATUS_COUNT];

// Builds a complete HTTP response as a formatted string.
// Takes the HTTP version, status code, response body, body length,
// and additional headers as arguments.
char *build_http_response(const char *version, http_status_code code,
                          const char *body, size_t length, const char *headers);

// Initializes an HTTP response structure with the given HTTP version.
// Prepares the structure before adding its status, headers, and body.
void init_http_response(http_response *response, const char *version);

// Releases resources allocated for an HTTP response.
// Should be called when the response is no longer needed.
void cleanup_http_response(http_response *response);

// Sets the status code of an existing HTTP response.
void set_http_status(http_response *response, http_status_code code);

// Searches for an HTTP status code in the supported status table.
// Returns a pointer to the matching entry, or NULL if it is not found.
const http_status_entry *find_http_status(http_status_code code);

// Adds a new header to an HTTP response.
// Example: add_http_header(response, "Content-Type", "text/html").
int add_http_header(http_response *response, const char *name,
                    const char *value);

// Sets the response body and its length.
void set_http_body(http_response *response, const char *body, size_t length);

// Converts an HTTP response structure into a properly formatted HTTP response
// string.
char *format_http_response(const http_response *response);

// Returns the matching HTTP status entry.
// Note: This declaration is already present above, so it is duplicated.
const http_status_entry *find_http_status(http_status_code code);

#endif // RESPONSE_H
