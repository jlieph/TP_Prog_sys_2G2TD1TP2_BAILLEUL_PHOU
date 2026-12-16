#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "display.h"
#include "repl.h"
#include "return.h"

int main()
{  
    char *commandline = calloc(MAX_COMMAND_LENGTH, sizeof(char));
    if (commandline == NULL)
    {
        perror("calloc"); 
        return EXIT_FAILURE;
    }
    display_welcome_prompt();
    display_prompt();
    read_new_command(commandline);
    while (1)
    {   
        if (last_signal != 0)
            printf("enseash [sign:%d|%ld ms] %% ", last_signal, execution_time);
        else
            printf("enseash [exit:%d|%ld ms] %% ", last_status,execution_time);
        fflush(stdout);
        read_new_command(commandline);
        
    }

    free(commandline);
    return EXIT_SUCCESS;

}


