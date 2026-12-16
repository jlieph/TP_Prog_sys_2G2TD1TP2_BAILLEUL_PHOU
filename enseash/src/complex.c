#include <string.h>
#include "complex.h"

void complex_command(char *buffer, char **args)
{
    int i = 0;
    char *token = strtok(buffer, " \t");

    while (token != NULL && i < MAX_ARGS - 1)
    {
        args[i] = token;
        i++;
        token = strtok(NULL, " \t");
    }

    args[i] = NULL;
}