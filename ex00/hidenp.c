#include <stdio.h>
#include <stdbool.h>
#include <string.h>

int hidenp(char* param_1, char* param_2)
{
    while(*param_1 && *param_2) {
        if (*param_1 == *param_2) {
            param_1++;
        }
        param_2++;
    }
    return !*param_1;
}