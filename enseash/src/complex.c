#include <string.h>
#include "complex.h"

void break_complex_command(char *buffer, char **args)
{
    int i = 0;
    char *token = strtok(buffer, " \t"); //split complex command into tokens based on spaces and tabs

    //Store each token in the args array until the end of the complex command 
    while (token != NULL && i < MAX_ARGS - 1) 
    {
        args[i] = token; 
        i++;
        token = strtok(NULL, " \t"); // Get the next token
    }

    args[i] = NULL; // Null-terminate the args array to indicate the end of the arguments
}