#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char* my_strip(char* param_1) {
    // Initial setup
    const char delim[2] = " ";
    char *word;
    // Allocate memory for the result to avoid strcat on NULL or unallocated memory
    char* result = malloc(strlen(param_1 + 1));
    if (result == NULL) {
        return NULL;
    }
    *result = '\0';

    while (*param_1 == ' ' || *param_1 == '\t') {
        param_1++;
    }

    word = strtok(param_1, delim);
    while (word != NULL) {
        if (*result != '\0'){
            strcat(result, " ");
        }
        strcat(result, word);
    word = strtok(NULL, delim);
    }
    return result;
}