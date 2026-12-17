
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "redirection.h"

void handle_redirections(char **args)
{
    int i = 0;

    while (args[i] != NULL)
    {
        // Handle redirection to stdin and stdout
        if (strcmp(args[i], "<") == 0)
        {
            if (args[i + 1] == NULL)
            {
                fprintf(stderr, "Missing input file\n");
                exit(EXIT_FAILURE);
            }

            int fd = open(args[i + 1], O_RDONLY); // Open the input file for reading only

            if (fd == -1)
            {
                perror("open input");
                exit(EXIT_FAILURE);
            }

            if (dup2(fd, STDIN_FILENO) == -1) // for "<"
            {
                perror("dup2 input");
                close(fd);
                exit(EXIT_FAILURE);
            }

            close(fd); // Close the file descriptor after redirection
        }
        else if (strcmp(args[i], ">") == 0)
        {
            if (args[i + 1] == NULL)
            {
                fprintf(stderr, "Missing output file\n");
                exit(EXIT_FAILURE);
            }

            int fd = open(args[i + 1],
                          O_WRONLY | O_CREAT | O_TRUNC,
                          0644);

            if (fd == -1)
            {
                perror("open output");
                exit(EXIT_FAILURE);
            }

            if (dup2(fd, STDOUT_FILENO) == -1) // for ">"
            {
                perror("dup2 output");
                close(fd);
                exit(EXIT_FAILURE);
            }

            close(fd);
        }

        // Remove the redirection operators and file names from the args array to avoid passing them to execvp
        if (strcmp(args[i], "<") == 0 || strcmp(args[i], ">") == 0)
        {
            int j = i;

            while (args[j + 2] != NULL)
            {
                args[j] = args[j + 2];
                j++; // Move to the next argument
            }

            args[j] = NULL;
        }
        else
        {
            i++;
        }
    }
}

