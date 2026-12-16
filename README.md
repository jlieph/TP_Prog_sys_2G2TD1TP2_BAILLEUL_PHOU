# TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU

## ENSEA IN THE SHELL - Lab 

### Some simple rules

- We do not use `printf`, `system`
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

### Question 1: Display of a welcome message followed by a simple prompt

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

Our program worked.

### Question 2: REPL

Corresponding files: [`repl.c`](enseash/src/repl.c)
[`repl.h`](enseash/src/repl.h)

- a) Reading of the command
- b) Execution of a simple command (without argument)
- c) Return to prompt `enseash %`

To install `fortune`, we write in the terminal the following lines:
```bash
sudo apt update
sudo apt install fortune-mod
```
##### <u> Important part of the code: </u>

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


### Question 3: Exit of the shell with "`exit`" or < ctrl >+d

Corresponding files: [`repl.c`](enseash/src/repl.c)
[`repl.h`](enseash/src/repl.h)

##### <u> Important part of the code: </u>

##### <u> Results: </u>


We are able to exit via `Ctrl+d` and by writing exit. We only add a condition on the word `exit`. We also add a "Bye bye" message when `exit`is written. We are progressing in the establishment of our shell.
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

We had a little problem to commit on github so we recloned the repository at another place on the computer.

### Question 4: Display of the return (or signal) code from the preceding command

Corresponding files: [`return.c`](enseash/src/return.c)
[`return.h`](enseash/src/return.h)

Now we try to get the return code (or signal) of the preceding command.

##### <u> Important part of the code: </u>

##### <u> Results: </u>

We obtain `[exit:0]` for `True`meaning that it terminated without any error and `[exit:1]` for `False` meaning it exited with an error. The parent tells that the kid still lives.

![Result question 4-exit](images/q4-exit.jpeg)

`[sign:9]` means that the programme was forcibly terminated before it had finished. It can be obtained with the use of another program running at the same time in a different terminal (for instance `sleep`and `kill`). The parent tells that his kid died.

### Question 5: Measure of the execution time of the command with `clock_gettime`

Corresponding files: [`return.c`](enseash/src/return.c)
[`return.h`](enseash/src/return.h)

##### <u> Important part of the code: </u>

##### <u> Results: </u>

We now manage to get the duration of the command.
Here, for the `true` we get 2 ms. It is pretty quick.

![Result question 5](images/q5.jpeg)

### Question 6: Execution of a complex command

Corresponding files: [`complex.c`](enseash/src/complex.c)
[`complex.h`](enseash/src/complex.h)

##### <u> Important part of the code: </u>

##### <u> Results: </u>

We manage to get the expected result, the hostname.

![Result question 6](images/q6.jpeg)


### Question 7: Redirections towards `stdin` and `stdout` with `<` and `>`

Corresponding files: [`redirection.c`](enseash/src/redirection.c)
[`redirection.h`](enseash/src/redirection.h)


##### <u> Important part of the code: </u>

##### <u> Results: </u>

![Result question 7](images/q7.jpeg)

### Question 8

### Question 9







