
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "repl.h"
#include "display.h"
#include "return.h"
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include "complex.h"


int last_signal = 0;
int last_status = 0;
long execution_time = 0;


void precedent(char *buffer_command)
{   
    int complex = (strchr(buffer_command, ' ') != NULL);
    char *args[MAX_ARGS];
    
    if (complex)
        complex_command(buffer_command, args);

    
    
    struct timespec start;
    struct timespec end;
    clock_gettime(CLOCK_MONOTONIC,&start); 
    
    pid_t pid = fork();
    
    if (pid == -1) // Fork failed
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid == 0) // Child process
    {   if (complex)
            execvp(args[0], args);
        else
            execlp(buffer_command, buffer_command, (char *)NULL);

        perror("exec");
        exit(EXIT_FAILURE);
    }

    // Parent process
    int status;
    waitpid(pid, &status, 0);
    clock_gettime(CLOCK_MONOTONIC,&end);
    
    execution_time = (end.tv_sec - start.tv_sec) * 1000
               + (end.tv_nsec - start.tv_nsec) / 1000000;

    if (WIFEXITED(status)) // Child exited normally
    {
        last_status = WEXITSTATUS(status);
        last_signal = 0; // Get the exit status of the child process
    }
    else if (WIFSIGNALED(status)) // Child was terminated by a signal
    {
        last_signal = WTERMSIG(status); // Get the signal number of the child process
    }


}
