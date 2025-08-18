/*
 * JSON Bridge for LangChain COBOL Edition
 * "Teaching COBOL about this newfangled JSON thing the kids are using"
 * 
 * This bridge allows COBOL programs to parse and generate JSON,
 * a data format invented 40 years after COBOL. Time travel!
 */

#ifndef JSON_BRIDGE_H
#define JSON_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum sizes (COBOL likes fixed sizes) */
#define MAX_JSON_LENGTH     16384
#define MAX_JSON_PATH       256
#define MAX_JSON_VALUE      4096
#define MAX_JSON_KEY        128

/* Status codes */
#define JSON_SUCCESS        0
#define JSON_ERROR_PARSE    1
#define JSON_ERROR_NOT_FOUND 2
#define JSON_ERROR_TYPE     3
#define JSON_ERROR_SIZE     4
#define JSON_ERROR_UNKNOWN  99

/* JSON value types (for COBOL to understand) */
#define JSON_TYPE_NULL      0
#define JSON_TYPE_BOOLEAN   1
#define JSON_TYPE_NUMBER    2
#define JSON_TYPE_STRING    3
#define JSON_TYPE_ARRAY     4
#define JSON_TYPE_OBJECT    5

/*
 * Parse a JSON string
 * Returns a handle that COBOL can use to reference the parsed JSON
 * 
 * Parameters:
 * - json_string: The JSON string to parse
 * - handle: Output - a handle to the parsed JSON object
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_parse(const char *json_string, long *handle);

/*
 * Free a parsed JSON object
 * Because even COBOL needs to free memory sometimes
 * 
 * Parameters:
 * - handle: The JSON object handle to free
 */
void json_free(long handle);

/*
 * Get a string value from JSON
 * Uses a simple path notation: "field" or "field.subfield"
 * 
 * Parameters:
 * - handle: The parsed JSON handle
 * - path: Path to the value (e.g., "choices[0].message.content")
 * - value: Buffer to receive the string value
 * - value_size: Size of the value buffer
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_get_string(long handle, const char *path, char *value, int value_size);

/*
 * Get a number value from JSON
 * 
 * Parameters:
 * - handle: The parsed JSON handle
 * - path: Path to the value
 * - value: Output - the numeric value
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_get_number(long handle, const char *path, double *value);

/*
 * Get an integer value from JSON
 * For COBOL's COMP-3 fields
 * 
 * Parameters:
 * - handle: The parsed JSON handle
 * - path: Path to the value
 * - value: Output - the integer value
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_get_int(long handle, const char *path, int *value);

/*
 * Get a boolean value from JSON
 * Returns 1 for true, 0 for false (COBOL style)
 * 
 * Parameters:
 * - handle: The parsed JSON handle
 * - path: Path to the value
 * - value: Output - 1 for true, 0 for false
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_get_boolean(long handle, const char *path, int *value);

/*
 * Get array length
 * So COBOL can PERFORM VARYING over JSON arrays
 * 
 * Parameters:
 * - handle: The parsed JSON handle
 * - path: Path to the array
 * - length: Output - the array length
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_get_array_length(long handle, const char *path, int *length);

/*
 * Create a new JSON object
 * Returns a handle for building JSON
 * 
 * Parameters:
 * - handle: Output - handle to the new JSON object
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_create_object(long *handle);

/*
 * Create a new JSON array
 * 
 * Parameters:
 * - handle: Output - handle to the new JSON array
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_create_array(long *handle);

/*
 * Add a string to a JSON object
 * 
 * Parameters:
 * - handle: The JSON object handle
 * - key: The field name
 * - value: The string value
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_add_string(long handle, const char *key, const char *value);

/*
 * Add a number to a JSON object
 * 
 * Parameters:
 * - handle: The JSON object handle
 * - key: The field name
 * - value: The numeric value
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_add_number(long handle, const char *key, double value);

/*
 * Add an integer to a JSON object
 * 
 * Parameters:
 * - handle: The JSON object handle
 * - key: The field name
 * - value: The integer value
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_add_int(long handle, const char *key, int value);

/*
 * Add a boolean to a JSON object
 * 
 * Parameters:
 * - handle: The JSON object handle
 * - key: The field name
 * - value: 1 for true, 0 for false
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_add_boolean(long handle, const char *key, int value);

/*
 * Add an object to another object
 * For building nested JSON (COBOL doing nested structures!)
 * 
 * Parameters:
 * - parent_handle: The parent JSON object
 * - key: The field name
 * - child_handle: The child JSON object to add
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_add_object(long parent_handle, const char *key, long child_handle);

/*
 * Add an item to a JSON array
 * 
 * Parameters:
 * - array_handle: The JSON array handle
 * - item_handle: The item to add
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_array_add(long array_handle, long item_handle);

/*
 * Convert JSON object to string
 * So COBOL can send it over HTTP
 * 
 * Parameters:
 * - handle: The JSON object handle
 * - output: Buffer to receive the JSON string
 * - output_size: Size of the output buffer
 * - pretty: 1 for pretty printing, 0 for compact
 * 
 * Returns: JSON_SUCCESS or error code
 */
int json_to_string(long handle, char *output, int output_size, int pretty);

/*
 * Get error message
 * When JSON parsing fails, COBOL needs to know why
 */
const char* json_get_error_message(void);

#ifdef __cplusplus
}
#endif

#endif /* JSON_BRIDGE_H */