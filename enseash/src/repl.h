
#ifndef REPL_H
#define REPL_H

#define MAX_COMMAND_LENGTH 1028

extern int last_status;
extern int last_signal;
extern long execution_time;

void read_new_command(char *buffer);
void execute_command(char **args);

#endif

