#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef STRUCT_STRING_ARRAY
#define STRUCT_STRING_ARRAY
typedef struct s_string_array
{
    int size;
    char** array;
} string_array;
#endif

string_array* my_split(char* param_1, char* param_2) {
    // Preliminary checks for null pointers and empty separator
    if (param_1 == NULL || param_2 == NULL || *param_2 == '\0') {
        return NULL;
    }

    // Count the substrings to determine the size of the array needed
    int substrings = 1; // There's at least one substring
    for (char* temp = param_1; *temp; temp++) {
        if (*temp == *param_2 && *(temp + 1) != '\0' && *(temp + 1) != *param_2) {
            substrings++; // Increment for each separator that doesn't lead to an empty string
        }
    }

    // Allocate memory for the string_array structure and its contents
    string_array* result = (string_array*)malloc(sizeof(string_array));
    if (!result) return NULL; // Check for allocation failure

    result->array = (char**)malloc(sizeof(char*) * substrings);
    if (!result->array) {
        free(result); // Clean up on failure
        return NULL;
    }
    result->size = substrings;

    // Allocate and fill substrings
    char* start = param_1; // Start of current substring
    int index = 0; // Index in result->array
    char* substring; // Pointer for each substring
    for (char* temp = param_1; ; temp++) {
        if (*temp == *param_2 || *temp == '\0') {
            // Calculate substring length
            int length = temp - start;
            if (length > 0) { // Avoid creating empty strings
                substring = (char*)malloc(length + 1); // +1 for null terminator
                if (!substring) {
                    // Handle allocation failure: clean up previously allocated memory
                    while (--index >= 0) {
                        free(result->array[index]);
                    }
                    free(result->array);
                    free(result);
                    return NULL;
                }
                // Copy characters to substring
                for (int i = 0; i < length; i++) {
                    substring[i] = start[i];
                }
                substring[length] = '\0'; // Null-terminate the substring
                result->array[index++] = substring; // Store in the result array
            }
            if (*temp == '\0') break; // End of the input string
            start = temp + 1; // Move to the start of the next substring
        }
    }

    return result;
}

