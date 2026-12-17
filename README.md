# TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU

# ENSEA IN THE SHELL - Lab 

### Some simple rules

- We do not use `printf`, `system`.
- As asked, we create one file per question.
- We use WSL for the lab.

We create a micro shell called `enseash` in order to run several commands.

### Organisation of the project

```bash
mkdir -p enseash/src enseash/logs enseash/bin
```

It creates empty folders:  
-> `src` for the code  
-> `logs` for the log files  
-> `bin` for the compiled program

# For all questions

Main file for the tests: [`main.c`](enseash/src/main.c).  

In order to compile our files with WSL we have to use:

```bash
gcc -Wall -Wextra -o bin/enseash src/nameofthefile
```
To display we use the following line:

```bash
./bin/enseash
```

## Question 1: Display of a welcome message followed by a simple prompt

Corresponding files : [`display.c`](enseash/src/display.c)
[`display.h`](enseash/src/display.h)

We display a welcome message followed by a simple prompt.

We decide to divise our code into two files: a  `display.c` file that contains the `display_welcome_prompt` and a `display.h`.

This is the welcome prompt:

```bash
$ ./enseash
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'. 
enseash %
```

##### <u> Important part of the code: </u>

In the `display.c` file we define theses functions:

```bash
void display_welcome_prompt(){}
void display_prompt(){}
```
It uses the following macro defined in the file `display.h`, which contains the welcome message.
```bash
WELCOME_PROMPT "Bienvenue dans le Shell ENSEA. \n Pour quitter, tapez 'exit'. \n "*
PROMPT "enseash % "
```

Finally, in the `main.c` file, we call the function:
```bash
display_welcome_prompt();
display_prompt();
```

##### <u> Results: </u>

We obtain the following result:

![Result question 1](images/q1.jpeg)

```bash
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$  gcc -Wall -Wextra -o bin/enseash src/main.c src/display.c
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$ ./bin/enseash

Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %
```

It worked.

## Question 2: REPL

Corresponding files: [`repl.c`](enseash/src/repl.c)
[`repl.h`](enseash/src/repl.h)

- a) Reading of the command
- b) Execution of a simple command (without argument)
- c) Return to prompt `enseash %`

`fortune` is a module that selects random quotes from a data base.
To install `fortune`, we write in the terminal the following lines:
```bash
sudo apt update
sudo apt install fortune-mod
```
##### <u> Important part of the code: </u>

In the `repl.c` file, we use the followings functions:

```bash
void read_new_command(char *buffer_command){}
void execute_command(char **args){}
```
This line reads the command:
```bash
int total_bytes_read = read(STDIN_FILENO, buffer_command, MAX_COMMAND_LENGTH - 1);
```
It sends back the number of bytes that were read.

This line executes the command:
```bash
execvp(args[0], args);
```

The prompt is displayed the same way as the welcome prompt, it is written in `display.c` and `display.h`.

```bash
void display_prompt() # in display.c
PROMPT "enseash % " # in display.h
```
##### <u> Results: </u>

Now we use our codes.

We obtain a quote and a date if we write `fortune` or `date` in the terminal:

![Result question 2](images/q2.jpeg)

```bash
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$  ./bin/enseash
Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %  Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %  fortune
Q:      What's a light-year?
A:      One-third less calories than a regular year.
enseash % date
Mon Dec 14 16:38:35 CET 2026
enseash %
```


## Question 3: Exit of the shell with "`exit`" or < ctrl >+d

Corresponding files: [`repl.c`](enseash/src/repl.c)
[`repl.h`](enseash/src/repl.h)

##### <u> Important part of the code: </u>

- We have to put a condition on the word `exit` so that it closes the shell the same way as the control.
This condition is given by this line in `repl.c`:
```bash
if ((total_bytes_read == 0) || (strcmp(buffer_command, "exit") == 0)) // Check for command exit or ctrl+d
```

- The bye prompt is made the same way as the two others in `display.h` and `display.c`, and then it is tested in the `main.c`.

##### <u> Results: </u>


We are able to exit via `Ctrl+d` and by writing exit and display a "Bye bye ..." message. We are progressing in the establishment of our shell.
We obtain this result:

![Result question 3](images/q3.jpeg)

``` bash
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$  ./bin/enseash
Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %  Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %  exit
Bye bye ...
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$
```

We had a little problem to commit on github so we recloned the repository at another place on the computer, the path will eventually change in the following questions for the results.

## Question 4: Display of the return (or signal) code from the preceding command

Corresponding files: [`precedent.c`](enseash/src/precedent.c)
[`precedent.h`](enseash/src/precedent.h)

Now we try to get the return code (or signal) of the preceding command.

##### <u> Important part of the code: </u>

We establish in the `return.c` file this following function:
```bash
void precedent(char *buffer_command){}
```

We need to get the state of the kid:

```bash
int status;
waitpid(pid, &status, 0); // Wait for the child process to finish and get its statu

```
We have to distinguish two cases:
- normal end
- killed by a signal
```bash
if (WIFEXITED(status))    // normal end
{
    last_status = WEXITSTATUS(status);
    last_signal = 0;
}
else if (WIFSIGNALED(status))  //killed by a signal
{
    last_signal = WTERMSIG(status);
}
```

##### <u> Results: </u>

We obtain `[exit:0]` for `True` meaning that it terminated without any error and `[exit:1]` for `False` meaning it exited with an error. The parent tells that the kid still lives.

![Result question 4-exit](images/q4-exit.jpeg)

`[sign:9]` means that the programme was forcibly terminated before it had finished. It can be obtained with the use of another program running at the same time in a different terminal (for instance `sleep`and `kill`). The parent tells that his kid died.

## Question 5: Measure of the execution time of the command with `clock_gettime`

Corresponding files: [`precedent.c`](enseash/src/precedent.c)
[`precedent.h`](enseash/src/precedent.h)

##### <u> Important part of the code: </u>

We need to establish a new function that will measure the time needed:

```bash
clock_gettime(CLOCK_MONOTONIC, &start);
clock_gettime(CLOCK_MONOTONIC,&end);
```

We have to start and end the chrono:

```bash
clock_gettime(CLOCK_MONOTONIC, &start);
clock_gettime(CLOCK_MONOTONIC, &end);
```

Now, we need to calculate the time in millisecond.

```bash
execution_time = (end.tv_sec - start.tv_sec) * 1000
               + (end.tv_nsec - start.tv_nsec) / 1000000;
```

##### <u> Results: </u>

We now manage to get the duration of the command.
Here, for the `true` we get 2 ms. It is pretty quick.

![Result question 5](images/q5.jpeg)

## Question 6: Execution of a complex command

Corresponding files: [`complex.c`](enseash/src/complex.c)
[`complex.h`](enseash/src/complex.h)

##### <u> Important part of the code: </u>

We need to split the complex line into tokens:
```bash
char *token = strtok(buffer, " \t");
```

We store each token in args.

```bash
while (token != NULL && i < MAX_ARGS - 1)
{
    args[i] = token;
    i++;
    token = strtok(NULL, " \t");
}
```
We can now use complex arguments.

##### <u> Results: </u>

We manage to get the hostname and the expected result.

![Result question 6](images/q6.jpeg)


## Question 7: Redirections towards `stdin` and `stdout` with `<` and `>`

Corresponding files: [`redirection.c`](enseash/src/redirection.c)
[`redirection.h`](enseash/src/redirection.h)


##### <u> Important part of the code: </u>

We need to open the file:

```bash
int fd = open("filelist.txt", ...);
```
We have the reading and writing descriptors:

```bash
dup2(fd, STDOUT_FILENO);   // for ">"
dup2(fd, STDIN_FILENO);    // for "<"
```
We have now established the redirection process with '<' & '>'.

##### <u> Results: </u>

We have achieved what we wanted as a result.

![Result question 7](images/q7.jpeg)

## Question 8

## Question 9







