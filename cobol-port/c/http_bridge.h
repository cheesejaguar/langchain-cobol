/*
 * HTTP Bridge for LangChain COBOL Edition
 * "Bridging the 65-year technology gap, one CALL at a time"
 * 
 * This header defines the C functions that COBOL will call to perform
 * HTTP operations. Because COBOL predates the Internet by about 30 years,
 * we need to teach it about this newfangled HTTP thing.
 */

#ifndef HTTP_BRIDGE_H
#define HTTP_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum sizes for COBOL compatibility (nice round COBOL-friendly numbers) */
#define MAX_URL_LENGTH      256
#define MAX_HEADER_LENGTH   512
#define MAX_BODY_LENGTH     8192
#define MAX_RESPONSE_LENGTH 16384

/* Status codes that COBOL can understand */
#define HTTP_SUCCESS        0
#define HTTP_ERROR_INIT     1
#define HTTP_ERROR_NETWORK  2
#define HTTP_ERROR_TIMEOUT  3
#define HTTP_ERROR_AUTH     4
#define HTTP_ERROR_UNKNOWN  99

/*
 * Initialize the HTTP library
 * Call this once at program start (like COBOL's INITIALIZE)
 */
int http_initialize(void);

/*
 * Cleanup the HTTP library
 * Call this at program end (like COBOL's STOP RUN)
 */
void http_cleanup(void);

/*
 * Perform an HTTP GET request
 * 
 * Parameters (all are COBOL-compatible fixed-length strings):
 * - url: The URL to fetch (null-terminated or space-padded)
 * - headers: Optional headers in "Key: Value\nKey: Value" format
 * - response: Buffer to receive the response
 * - response_size: Size of the response buffer
 * 
 * Returns: HTTP_SUCCESS or error code
 */
int http_get(const char *url, 
             const char *headers,
             char *response, 
             int response_size);

/*
 * Perform an HTTP POST request
 * 
 * Parameters:
 * - url: The URL to post to
 * - headers: Headers (must include Content-Type)
 * - body: The request body (usually JSON for our AI calls)
 * - response: Buffer to receive the response
 * - response_size: Size of the response buffer
 * 
 * Returns: HTTP_SUCCESS or error code
 */
int http_post(const char *url,
              const char *headers,
              const char *body,
              char *response,
              int response_size);

/*
 * Set authentication header (for API keys)
 * This is separate because COBOL doesn't do string concatenation well
 * 
 * Parameters:
 * - auth_type: "Bearer" or "Basic"
 * - auth_value: The token or encoded credentials
 * - headers: Buffer to receive the formatted header
 * - headers_size: Size of the headers buffer
 */
int http_set_auth(const char *auth_type,
                  const char *auth_value,
                  char *headers,
                  int headers_size);

/*
 * Get the last HTTP status code
 * Useful for COBOL programs that need to check specific status codes
 */
int http_get_status_code(void);

/*
 * Get a human-readable error message
 * Because COBOL programmers deserve helpful error messages too
 */
const char* http_get_error_message(void);

#ifdef __cplusplus
}
#endif

#endif /* HTTP_BRIDGE_H */