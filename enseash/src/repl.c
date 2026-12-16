
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "repl.h"
#include "display.h"

int last_status = 0;
int last_signal = 0;

void read_new_command(char *buffer_command)
{
    int total_bytes_read = read(STDIN_FILENO, buffer_command, MAX_COMMAND_LENGTH - 1);

    if (total_bytes_read == -1)
    {
        perror("Error reading command line");
        return;
    }

    if (total_bytes_read == 0)
        exit(EXIT_SUCCESS);

    buffer_command[total_bytes_read] = '\0';
    buffer_command[strcspn(buffer_command, "\n")] = '\0';

    if (strcmp(buffer_command, "exit") == 0)
        {
        display_bye_prompt();
        exit(EXIT_SUCCESS);
        }
    if (strlen(buffer_command) == 0)
        return;

    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork");
        return;
    }

    if (pid == 0)
    {
        execlp(buffer_command, buffer_command, (char *)NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    }

    int status;
    waitpid(pid, &status, 0);

    if (WIFEXITED(status))
    {
        last_status = WEXITSTATUS(status);
        last_signal = 0;
    }
    else if (WIFSIGNALED(status))
    {
        last_signal = WTERMSIG(status);
    }
}
