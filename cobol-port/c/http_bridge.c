/*
 * HTTP Bridge Implementation for LangChain COBOL Edition
 * "Making HTTP requests like it's 1959 (but actually 2024)"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "http_bridge.h"

/* Global CURL handle (because COBOL thinks globally) */
static CURL *curl = NULL;
static int last_status_code = 0;
static char error_message[256] = {0};

/* Structure to hold response data */
struct ResponseData {
    char *data;
    size_t size;
    size_t max_size;
};

/*
 * Callback function for CURL to write response data
 * COBOL doesn't do callbacks, but C does them for COBOL
 */
static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct ResponseData *mem = (struct ResponseData *)userp;
    
    /* Check if we have room (COBOL loves fixed buffers) */
    if (mem->size + realsize > mem->max_size - 1) {
        realsize = mem->max_size - mem->size - 1;
    }
    
    if (realsize > 0) {
        memcpy(&(mem->data[mem->size]), contents, realsize);
        mem->size += realsize;
        mem->data[mem->size] = '\0';
    }
    
    return size * nmemb; /* Return original size to keep CURL happy */
}

/*
 * Initialize the HTTP library
 * Like COBOL's INITIALIZE, but for the Internet age
 */
int http_initialize(void) {
    /* Initialize CURL globally (once per program run) */
    curl_global_init(CURL_GLOBAL_ALL);
    
    /* Create a CURL handle */
    curl = curl_easy_init();
    if (!curl) {
        strcpy(error_message, "Failed to initialize CURL - even C can't save COBOL now");
        return HTTP_ERROR_INIT;
    }
    
    /* Set some sensible defaults */
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "LangChain-COBOL/1.0 (Y2K Compliant)");
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L); /* 30 seconds, like a mainframe timeout */
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L); /* Follow redirects */
    
    return HTTP_SUCCESS;
}

/*
 * Cleanup the HTTP library
 * Because even COBOL knows to clean up after itself
 */
void http_cleanup(void) {
    if (curl) {
        curl_easy_cleanup(curl);
        curl = NULL;
    }
    curl_global_cleanup();
}

/*
 * Trim trailing spaces (COBOL loves space-padded strings)
 */
static void trim_spaces(char *str) {
    if (!str) return;
    
    int len = strlen(str);
    while (len > 0 && (str[len-1] == ' ' || str[len-1] == '\n' || str[len-1] == '\r')) {
        str[--len] = '\0';
    }
}

/*
 * Perform an HTTP GET request
 * Teaching COBOL to GET data from the Internet
 */
int http_get(const char *url, const char *headers, char *response, int response_size) {
    if (!curl) {
        strcpy(error_message, "HTTP not initialized - call http_initialize first");
        return HTTP_ERROR_INIT;
    }
    
    /* Clear previous error */
    error_message[0] = '\0';
    last_status_code = 0;
    
    /* Setup response buffer */
    struct ResponseData resp_data;
    resp_data.data = response;
    resp_data.size = 0;
    resp_data.max_size = response_size;
    response[0] = '\0';
    
    /* Copy and trim URL (COBOL might send space-padded strings) */
    char clean_url[MAX_URL_LENGTH];
    strncpy(clean_url, url, MAX_URL_LENGTH - 1);
    clean_url[MAX_URL_LENGTH - 1] = '\0';
    trim_spaces(clean_url);
    
    /* Set URL */
    curl_easy_setopt(curl, CURLOPT_URL, clean_url);
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
    
    /* Set headers if provided */
    struct curl_slist *header_list = NULL;
    if (headers && strlen(headers) > 0) {
        char headers_copy[MAX_HEADER_LENGTH];
        strncpy(headers_copy, headers, MAX_HEADER_LENGTH - 1);
        headers_copy[MAX_HEADER_LENGTH - 1] = '\0';
        
        /* Parse headers (newline separated) */
        char *header = strtok(headers_copy, "\n");
        while (header) {
            trim_spaces(header);
            if (strlen(header) > 0) {
                header_list = curl_slist_append(header_list, header);
            }
            header = strtok(NULL, "\n");
        }
        
        if (header_list) {
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header_list);
        }
    }
    
    /* Set write callback */
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&resp_data);
    
    /* Perform the request (this is where COBOL meets the Internet) */
    CURLcode res = curl_easy_perform(curl);
    
    /* Get HTTP status code */
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    last_status_code = (int)http_code;
    
    /* Clean up headers */
    if (header_list) {
        curl_slist_free_all(header_list);
    }
    
    /* Check for errors */
    if (res != CURLE_OK) {
        snprintf(error_message, sizeof(error_message), 
                 "HTTP GET failed: %s", curl_easy_strerror(res));
        return HTTP_ERROR_NETWORK;
    }
    
    if (http_code >= 400) {
        snprintf(error_message, sizeof(error_message), 
                 "HTTP error %ld - Your mainframe request was rejected", http_code);
        return HTTP_ERROR_NETWORK;
    }
    
    return HTTP_SUCCESS;
}

/*
 * Perform an HTTP POST request
 * Because even COBOL needs to POST to APIs now
 */
int http_post(const char *url, const char *headers, const char *body, 
              char *response, int response_size) {
    if (!curl) {
        strcpy(error_message, "HTTP not initialized - call http_initialize first");
        return HTTP_ERROR_INIT;
    }
    
    /* Clear previous error */
    error_message[0] = '\0';
    last_status_code = 0;
    
    /* Setup response buffer */
    struct ResponseData resp_data;
    resp_data.data = response;
    resp_data.size = 0;
    resp_data.max_size = response_size;
    response[0] = '\0';
    
    /* Copy and trim URL */
    char clean_url[MAX_URL_LENGTH];
    strncpy(clean_url, url, MAX_URL_LENGTH - 1);
    clean_url[MAX_URL_LENGTH - 1] = '\0';
    trim_spaces(clean_url);
    
    /* Copy and trim body */
    char clean_body[MAX_BODY_LENGTH];
    strncpy(clean_body, body, MAX_BODY_LENGTH - 1);
    clean_body[MAX_BODY_LENGTH - 1] = '\0';
    trim_spaces(clean_body);
    
    /* Set URL and POST data */
    curl_easy_setopt(curl, CURLOPT_URL, clean_url);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, clean_body);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, strlen(clean_body));
    
    /* Set headers */
    struct curl_slist *header_list = NULL;
    
    /* Always set Content-Type for POST */
    header_list = curl_slist_append(header_list, "Content-Type: application/json");
    
    /* Add custom headers if provided */
    if (headers && strlen(headers) > 0) {
        char headers_copy[MAX_HEADER_LENGTH];
        strncpy(headers_copy, headers, MAX_HEADER_LENGTH - 1);
        headers_copy[MAX_HEADER_LENGTH - 1] = '\0';
        
        char *header = strtok(headers_copy, "\n");
        while (header) {
            trim_spaces(header);
            if (strlen(header) > 0 && strncmp(header, "Content-Type:", 13) != 0) {
                header_list = curl_slist_append(header_list, header);
            }
            header = strtok(NULL, "\n");
        }
    }
    
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, header_list);
    
    /* Set write callback */
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&resp_data);
    
    /* Perform the request (COBOL calling OpenAI - what a time to be alive) */
    CURLcode res = curl_easy_perform(curl);
    
    /* Get HTTP status code */
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    last_status_code = (int)http_code;
    
    /* Clean up headers */
    if (header_list) {
        curl_slist_free_all(header_list);
    }
    
    /* Check for errors */
    if (res != CURLE_OK) {
        snprintf(error_message, sizeof(error_message), 
                 "HTTP POST failed: %s", curl_easy_strerror(res));
        return HTTP_ERROR_NETWORK;
    }
    
    if (http_code == 401) {
        strcpy(error_message, "Authentication failed - check your API key");
        return HTTP_ERROR_AUTH;
    }
    
    if (http_code >= 400) {
        snprintf(error_message, sizeof(error_message), 
                 "HTTP error %ld - The future rejected your COBOL request", http_code);
        return HTTP_ERROR_NETWORK;
    }
    
    return HTTP_SUCCESS;
}

/*
 * Set authentication header
 * Because API keys are the punch cards of the cloud era
 */
int http_set_auth(const char *auth_type, const char *auth_value, 
                  char *headers, int headers_size) {
    /* Clear the headers buffer */
    memset(headers, ' ', headers_size);
    headers[headers_size - 1] = '\0';
    
    /* Format the authorization header */
    char auth_header[MAX_HEADER_LENGTH];
    snprintf(auth_header, sizeof(auth_header), 
             "Authorization: %s %s", auth_type, auth_value);
    
    /* Copy to output buffer (COBOL-style space padding) */
    int len = strlen(auth_header);
    if (len >= headers_size) {
        len = headers_size - 1;
    }
    
    memcpy(headers, auth_header, len);
    
    return HTTP_SUCCESS;
}

/*
 * Get the last HTTP status code
 * So COBOL can check if the Internet said yes or no
 */
int http_get_status_code(void) {
    return last_status_code;
}

/*
 * Get a human-readable error message
 * Because COBOL error messages should be helpful
 */
const char* http_get_error_message(void) {
    if (strlen(error_message) == 0) {
        return "No error - your COBOL is talking to the cloud!";
    }
    return error_message;
}