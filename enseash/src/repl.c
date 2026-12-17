
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "repl.h"
#include "display.h"
#include "return.h"
#include "complex.h"



void read_new_command(char *buffer_command)
{
    int total_bytes_read = read(STDIN_FILENO, buffer_command, MAX_COMMAND_LENGTH - 1); #reading of the command

    if (total_bytes_read == -1) 
    {
        perror("Error reading command line");
        return;
    }

    if (total_bytes_read == 0)
        exit(EXIT_SUCCESS);

    buffer_command[total_bytes_read] = '\0'; // Null-terminate the string
    buffer_command[strcspn(buffer_command, "\n")] = '\0'; // Remove the newline character

    if (strcmp(buffer_command, "exit") == 0) // Check for exit command
        {
        display_bye_prompt();
        exit(EXIT_SUCCESS);
        }
    if (strlen(buffer_command) == 0)
        return;

    precedent(buffer_command);

}
