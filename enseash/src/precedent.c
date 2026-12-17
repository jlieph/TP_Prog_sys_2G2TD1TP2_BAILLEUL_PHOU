
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "repl.h"
#include "display.h"
#include "precedent.h"
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include "complex.h"
#include "redirection.h"

#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "repl.h"
#include "display.h"
#include "precedent.h"
#include <sys/types.h>
#include <time.h>
#include "complex.h"
#include "redirection.h"

void precedent_command(pid_t pid)
{
    int status;

    waitpid(pid, &status, 0); // Wait for the child process to finish and get its status

    if (WIFEXITED(status)) // Child exited normally
    {
        last_status = WEXITSTATUS(status); // Get the exit status of the child process
        last_signal = 0;
    }
    else if (WIFSIGNALED(status)) // Child was terminated by a signal
    {
        last_signal = WTERMSIG(status); // Get the number of the signal that terminated the child process
    }
}
