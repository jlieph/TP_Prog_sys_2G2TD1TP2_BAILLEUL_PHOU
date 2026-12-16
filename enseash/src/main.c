#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "display.h"
#include "repl.h"

int main()
{  
    char *commandline = malloc(MAX_COMMAND_LENGTH);
    if (commandline == NULL)
    {
        perror("malloc");
        return EXIT_FAILURE;
    }
    display_welcome_prompt();
    display_prompt();
    read_new_command(commandline);
    while (1)
    {   
        if (last_signal != 0)
            printf("enseash [sign:%d] %% ", last_signal);
        else
            printf("enseash [exit:%d] %% ", last_status);
        fflush(stdout);
        read_new_command(commandline);
        
    }

    free(commandline);
    return EXIT_SUCCESS;

}


