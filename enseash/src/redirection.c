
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
        if (strcmp(args[i], "<") == 0)
        {
            if (args[i + 1] == NULL)
            {
                fprintf(stderr, "Missing input file\n");
                exit(EXIT_FAILURE);
            }

            int fd = open(args[i + 1], O_RDONLY);

            if (fd == -1)
            {
                perror("open input");
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDIN_FILENO);
            close(fd);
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

            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        else
        {
            i++;
            continue;
        }

        int j = i;
        while (args[j + 2] != NULL)
        {
            args[j] = args[j + 2];
            j++;
        }
        args[j] = NULL;
    }
}
