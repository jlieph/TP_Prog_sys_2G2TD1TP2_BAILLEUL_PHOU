
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>
#include "repl.h"
#include "display.h"
#include "precedent.h"
#include "complex.h"
#include "redirection.h"

int last_signal = 0;
int last_status = 0;
long execution_time = 0;

void read_new_command(char *buffer_command)
{
    int total_bytes_read = read(STDIN_FILENO, buffer_command, MAX_COMMAND_LENGTH - 1); //reading of the command

    if (total_bytes_read == -1)
    {
        perror("Error reading command line");
        return;
    }

    buffer_command[total_bytes_read] = '\0'; // Null-terminate the string
    buffer_command[strcspn(buffer_command, "\n")] = '\0'; // Remove the newline character so command is identified correctly

    if ((total_bytes_read == 0) || (strcmp(buffer_command, "exit") == 0)) // Check for command exit or ctrl+d
    {
        display_bye_prompt();
        exit(EXIT_SUCCESS);
    }

    if (strlen(buffer_command) == 0)
        return;

    // Complex command
    char *args[MAX_ARGS];
    break_complex_command(buffer_command, args);

    execute_command(args); // Execute the command
}

void execute_command(char **args)
{
    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start); // Measure start time

    pid_t pid = fork();

    if (pid == -1) // Fork failed
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) // Child process
    {
        handle_redirections(args);

        execvp(args[0], args); // Execute simple or complex command

        perror("execvp");
        exit(EXIT_FAILURE);
    }

    // Parent process
    precedent_command(pid); // Wait for the child process to end and get its status

    clock_gettime(CLOCK_MONOTONIC, &end); // Measure end time

    // Calculate execution time in milliseconds
    execution_time = (end.tv_sec - start.tv_sec) * 1000
                   + (end.tv_nsec - start.tv_nsec) / 1000000;
}
