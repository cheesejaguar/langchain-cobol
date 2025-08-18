/*
 * JSON Bridge Implementation for LangChain COBOL Edition
 * "Because even COBOL deserves to parse JSON (reluctantly)"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <json-c/json.h>
#include "json_bridge.h"

/* Error message buffer */
static char error_message[256] = {0};

/* Helper to clear trailing spaces (COBOL loves spaces) */
static void trim_spaces(char *str) {
    if (!str) return;
    int len = strlen(str);
    while (len > 0 && str[len-1] == ' ') {
        str[--len] = '\0';
    }
}

/* Helper to handle JSON paths with array indices */
static struct json_object* navigate_path(struct json_object *root, const char *path) {
    if (!root || !path) return NULL;
    
    struct json_object *current = root;
    char path_copy[MAX_JSON_PATH];
    strncpy(path_copy, path, MAX_JSON_PATH - 1);
    path_copy[MAX_JSON_PATH - 1] = '\0';
    
    char *token = strtok(path_copy, ".");
    while (token && current) {
        /* Check for array index notation like "choices[0]" */
        char *bracket = strchr(token, '[');
        if (bracket) {
            *bracket = '\0';
            bracket++;
            char *end_bracket = strchr(bracket, ']');
            if (end_bracket) {
                *end_bracket = '\0';
                int index = atoi(bracket);
                
                /* Get the array */
                if (strlen(token) > 0) {
                    json_object_object_get_ex(current, token, &current);
                }
                
                /* Get array element */
                if (current && json_object_is_type(current, json_type_array)) {
                    current = json_object_array_get_idx(current, index);
                } else {
                    return NULL;
                }
            }
        } else {
            /* Regular object field */
            json_object_object_get_ex(current, token, &current);
        }
        
        token = strtok(NULL, ".");
    }
    
    return current;
}

/*
 * Parse a JSON string
 * Welcome to the 21st century, COBOL!
 */
int json_parse(const char *json_string, long *handle) {
    error_message[0] = '\0';
    
    if (!json_string || !handle) {
        strcpy(error_message, "Invalid parameters - even JSON needs valid input");
        return JSON_ERROR_PARSE;
    }
    
    /* Parse the JSON (COBOL meets modern data formats) */
    struct json_object *parsed = json_tokener_parse(json_string);
    
    if (!parsed) {
        strcpy(error_message, "Failed to parse JSON - check your curly braces");
        return JSON_ERROR_PARSE;
    }
    
    /* Return handle as a long (COBOL can handle longs) */
    *handle = (long)parsed;
    
    return JSON_SUCCESS;
}

/*
 * Free a parsed JSON object
 * Memory management, COBOL style
 */
void json_free(long handle) {
    if (handle) {
        struct json_object *obj = (struct json_object *)handle;
        json_object_put(obj);
    }
}

/*
 * Get a string value from JSON
 * Extract text for COBOL's CHARACTER fields
 */
int json_get_string(long handle, const char *path, char *value, int value_size) {
    error_message[0] = '\0';
    
    if (!handle || !path || !value) {
        strcpy(error_message, "Invalid parameters for json_get_string");
        return JSON_ERROR_UNKNOWN;
    }
    
    /* Clear the output buffer (COBOL style - fill with spaces) */
    memset(value, ' ', value_size);
    value[value_size - 1] = '\0';
    
    struct json_object *root = (struct json_object *)handle;
    struct json_object *target = navigate_path(root, path);
    
    if (!target) {
        snprintf(error_message, sizeof(error_message), 
                 "Path not found: %s", path);
        return JSON_ERROR_NOT_FOUND;
    }
    
    if (!json_object_is_type(target, json_type_string)) {
        strcpy(error_message, "Value is not a string");
        return JSON_ERROR_TYPE;
    }
    
    const char *str = json_object_get_string(target);
    int len = strlen(str);
    
    if (len >= value_size) {
        len = value_size - 1;
    }
    
    memcpy(value, str, len);
    /* COBOL expects space-padded strings */
    
    return JSON_SUCCESS;
}

/*
 * Get a number value from JSON
 * For COBOL's COMP-2 fields
 */
int json_get_number(long handle, const char *path, double *value) {
    error_message[0] = '\0';
    
    if (!handle || !path || !value) {
        strcpy(error_message, "Invalid parameters for json_get_number");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *root = (struct json_object *)handle;
    struct json_object *target = navigate_path(root, path);
    
    if (!target) {
        snprintf(error_message, sizeof(error_message), 
                 "Path not found: %s", path);
        return JSON_ERROR_NOT_FOUND;
    }
    
    if (json_object_is_type(target, json_type_double) || 
        json_object_is_type(target, json_type_int)) {
        *value = json_object_get_double(target);
        return JSON_SUCCESS;
    }
    
    strcpy(error_message, "Value is not a number");
    return JSON_ERROR_TYPE;
}

/*
 * Get an integer value from JSON
 * For COBOL's COMP-3 fields
 */
int json_get_int(long handle, const char *path, int *value) {
    error_message[0] = '\0';
    
    if (!handle || !path || !value) {
        strcpy(error_message, "Invalid parameters for json_get_int");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *root = (struct json_object *)handle;
    struct json_object *target = navigate_path(root, path);
    
    if (!target) {
        snprintf(error_message, sizeof(error_message), 
                 "Path not found: %s", path);
        return JSON_ERROR_NOT_FOUND;
    }
    
    if (json_object_is_type(target, json_type_int)) {
        *value = json_object_get_int(target);
        return JSON_SUCCESS;
    }
    
    strcpy(error_message, "Value is not an integer");
    return JSON_ERROR_TYPE;
}

/*
 * Get a boolean value from JSON
 * True becomes 1, False becomes 0 (COBOL style)
 */
int json_get_boolean(long handle, const char *path, int *value) {
    error_message[0] = '\0';
    
    if (!handle || !path || !value) {
        strcpy(error_message, "Invalid parameters for json_get_boolean");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *root = (struct json_object *)handle;
    struct json_object *target = navigate_path(root, path);
    
    if (!target) {
        snprintf(error_message, sizeof(error_message), 
                 "Path not found: %s", path);
        return JSON_ERROR_NOT_FOUND;
    }
    
    if (json_object_is_type(target, json_type_boolean)) {
        *value = json_object_get_boolean(target) ? 1 : 0;
        return JSON_SUCCESS;
    }
    
    strcpy(error_message, "Value is not a boolean");
    return JSON_ERROR_TYPE;
}

/*
 * Get array length
 * So COBOL can PERFORM VARYING through JSON arrays
 */
int json_get_array_length(long handle, const char *path, int *length) {
    error_message[0] = '\0';
    
    if (!handle || !path || !length) {
        strcpy(error_message, "Invalid parameters for json_get_array_length");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *root = (struct json_object *)handle;
    struct json_object *target = navigate_path(root, path);
    
    if (!target) {
        snprintf(error_message, sizeof(error_message), 
                 "Path not found: %s", path);
        return JSON_ERROR_NOT_FOUND;
    }
    
    if (!json_object_is_type(target, json_type_array)) {
        strcpy(error_message, "Value is not an array");
        return JSON_ERROR_TYPE;
    }
    
    *length = json_object_array_length(target);
    return JSON_SUCCESS;
}

/*
 * Create a new JSON object
 * COBOL creating JSON - what a time to be alive
 */
int json_create_object(long *handle) {
    error_message[0] = '\0';
    
    if (!handle) {
        strcpy(error_message, "Invalid handle parameter");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *obj = json_object_new_object();
    if (!obj) {
        strcpy(error_message, "Failed to create JSON object - out of memory?");
        return JSON_ERROR_UNKNOWN;
    }
    
    *handle = (long)obj;
    return JSON_SUCCESS;
}

/*
 * Create a new JSON array
 * Arrays in COBOL? Arrays in JSON? Why not both?
 */
int json_create_array(long *handle) {
    error_message[0] = '\0';
    
    if (!handle) {
        strcpy(error_message, "Invalid handle parameter");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *arr = json_object_new_array();
    if (!arr) {
        strcpy(error_message, "Failed to create JSON array");
        return JSON_ERROR_UNKNOWN;
    }
    
    *handle = (long)arr;
    return JSON_SUCCESS;
}

/*
 * Add a string to a JSON object
 * MOVE WS-VALUE TO JSON-FIELD (sort of)
 */
int json_add_string(long handle, const char *key, const char *value) {
    error_message[0] = '\0';
    
    if (!handle || !key || !value) {
        strcpy(error_message, "Invalid parameters for json_add_string");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *obj = (struct json_object *)handle;
    
    /* Trim spaces from COBOL strings */
    char clean_key[MAX_JSON_KEY];
    char clean_value[MAX_JSON_VALUE];
    
    strncpy(clean_key, key, MAX_JSON_KEY - 1);
    clean_key[MAX_JSON_KEY - 1] = '\0';
    trim_spaces(clean_key);
    
    strncpy(clean_value, value, MAX_JSON_VALUE - 1);
    clean_value[MAX_JSON_VALUE - 1] = '\0';
    trim_spaces(clean_value);
    
    json_object_object_add(obj, clean_key, json_object_new_string(clean_value));
    
    return JSON_SUCCESS;
}

/*
 * Add a number to a JSON object
 */
int json_add_number(long handle, const char *key, double value) {
    error_message[0] = '\0';
    
    if (!handle || !key) {
        strcpy(error_message, "Invalid parameters for json_add_number");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *obj = (struct json_object *)handle;
    
    char clean_key[MAX_JSON_KEY];
    strncpy(clean_key, key, MAX_JSON_KEY - 1);
    clean_key[MAX_JSON_KEY - 1] = '\0';
    trim_spaces(clean_key);
    
    json_object_object_add(obj, clean_key, json_object_new_double(value));
    
    return JSON_SUCCESS;
}

/*
 * Add an integer to a JSON object
 */
int json_add_int(long handle, const char *key, int value) {
    error_message[0] = '\0';
    
    if (!handle || !key) {
        strcpy(error_message, "Invalid parameters for json_add_int");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *obj = (struct json_object *)handle;
    
    char clean_key[MAX_JSON_KEY];
    strncpy(clean_key, key, MAX_JSON_KEY - 1);
    clean_key[MAX_JSON_KEY - 1] = '\0';
    trim_spaces(clean_key);
    
    json_object_object_add(obj, clean_key, json_object_new_int(value));
    
    return JSON_SUCCESS;
}

/*
 * Add a boolean to a JSON object
 */
int json_add_boolean(long handle, const char *key, int value) {
    error_message[0] = '\0';
    
    if (!handle || !key) {
        strcpy(error_message, "Invalid parameters for json_add_boolean");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *obj = (struct json_object *)handle;
    
    char clean_key[MAX_JSON_KEY];
    strncpy(clean_key, key, MAX_JSON_KEY - 1);
    clean_key[MAX_JSON_KEY - 1] = '\0';
    trim_spaces(clean_key);
    
    json_object_object_add(obj, clean_key, json_object_new_boolean(value));
    
    return JSON_SUCCESS;
}

/*
 * Add an object to another object
 * Nested JSON from COBOL - we've gone too far
 */
int json_add_object(long parent_handle, const char *key, long child_handle) {
    error_message[0] = '\0';
    
    if (!parent_handle || !key || !child_handle) {
        strcpy(error_message, "Invalid parameters for json_add_object");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *parent = (struct json_object *)parent_handle;
    struct json_object *child = (struct json_object *)child_handle;
    
    char clean_key[MAX_JSON_KEY];
    strncpy(clean_key, key, MAX_JSON_KEY - 1);
    clean_key[MAX_JSON_KEY - 1] = '\0';
    trim_spaces(clean_key);
    
    /* Increment reference count before adding */
    json_object_get(child);
    json_object_object_add(parent, clean_key, child);
    
    return JSON_SUCCESS;
}

/*
 * Add an item to a JSON array
 */
int json_array_add(long array_handle, long item_handle) {
    error_message[0] = '\0';
    
    if (!array_handle || !item_handle) {
        strcpy(error_message, "Invalid parameters for json_array_add");
        return JSON_ERROR_UNKNOWN;
    }
    
    struct json_object *array = (struct json_object *)array_handle;
    struct json_object *item = (struct json_object *)item_handle;
    
    if (!json_object_is_type(array, json_type_array)) {
        strcpy(error_message, "Handle is not an array");
        return JSON_ERROR_TYPE;
    }
    
    /* Increment reference count before adding */
    json_object_get(item);
    json_object_array_add(array, item);
    
    return JSON_SUCCESS;
}

/*
 * Convert JSON object to string
 * So COBOL can send JSON to the cloud
 */
int json_to_string(long handle, char *output, int output_size, int pretty) {
    error_message[0] = '\0';
    
    if (!handle || !output) {
        strcpy(error_message, "Invalid parameters for json_to_string");
        return JSON_ERROR_UNKNOWN;
    }
    
    /* Clear output buffer (COBOL style) */
    memset(output, ' ', output_size);
    output[output_size - 1] = '\0';
    
    struct json_object *obj = (struct json_object *)handle;
    
    const char *json_str;
    if (pretty) {
        json_str = json_object_to_json_string_ext(obj, 
            JSON_C_TO_STRING_PRETTY | JSON_C_TO_STRING_SPACED);
    } else {
        json_str = json_object_to_json_string(obj);
    }
    
    if (!json_str) {
        strcpy(error_message, "Failed to convert JSON to string");
        return JSON_ERROR_UNKNOWN;
    }
    
    int len = strlen(json_str);
    if (len >= output_size) {
        strcpy(error_message, "JSON string too large for buffer");
        return JSON_ERROR_SIZE;
    }
    
    memcpy(output, json_str, len);
    
    return JSON_SUCCESS;
}

/*
 * Get error message
 * When JSON fails, COBOL wants to know why
 */
const char* json_get_error_message(void) {
    if (strlen(error_message) == 0) {
        return "No error - JSON and COBOL are friends now";
    }
    return error_message;
}