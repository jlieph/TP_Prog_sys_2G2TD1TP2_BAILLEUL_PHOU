
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "display.h"
#include "repl.h"
#include "precedent.h"


int main()
{
    char *commandline = calloc(MAX_COMMAND_LENGTH, sizeof(char)); // Allocate memory for the command line buffer

    if (commandline == NULL)
    {
        perror("calloc");
        return EXIT_FAILURE;
    }

    display_welcome_prompt();
    display_prompt(); // enseash %

    read_new_command(commandline); // Read the first command and execute it

    while (1)
    {
        // Return to the prompt after executing the command
        if (last_signal != 0)
            printf("enseash [sign:%d|%ld ms] %% ", last_signal, execution_time);
        else
            printf("enseash [exit:%d|%ld ms] %% ", last_status, execution_time);

        fflush(stdout);

        read_new_command(commandline); // Read and execute the next command
    }

    free(commandline); // Deallocate the memory for the command line buffer

    return EXIT_SUCCESS;
}



