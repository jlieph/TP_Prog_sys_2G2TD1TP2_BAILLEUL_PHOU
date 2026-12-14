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

### Question 1:

Corresponding files : [`display.c`](enseash/src/display.c)
[`display.h`](enseash/src/display.h)

We display a welcome message followed by a simple prompt.

We decide to divise our code into two files: a  `display.c` file that contains the `display_welcome_prompt` and a `display.h` file where we have

```bash
$ ./enseash
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'. 
enseash %
```
We obtain the following result:

![Résultat question 1](images/q1.jpeg)

```bash
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$  gcc -Wall -Wextra -o bin/enseash src/main.c src/display.c
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$ ./bin/enseash

Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %
```

Our program worked.

### Question 2

- a) Reading of the command
- b) Execution of a simple command (without argument)
- c) Return to prompt `enseash %`

To install `fortune`, we write in the terminal the following lines:
```bash
sudo apt update
sudo apt install fortune-mod
```

We obtain a quote and a date if we write `fortune` or `date` in the terminal:

![Résultat question 2](images/q2.jpeg)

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


### Question 3

We are able to exit via `Ctrl+d` and by writing exit. We only add a condition on the word `exit`. We also add a "Bye bye" message when `exit`is written. We are progressing in the establishment of our shell.
We obtain this result:

![Résultat question 3](images/q3.jpeg)

``` bash
julie@pcjulie:/mnt/c/Users/julie/Desktop/TP_Prog_sys_2G2TD1TP2_BAILLEUL_PHOU-main/enseash$  ./bin/enseash
Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %  Bienvenue dans le Shell ENSEA.
 Pour quitter, tapez 'exit'.
 enseash %  exit
Bye bye ...
```


### Question 4

Now we try to get

### Question 5

### Question 6

### Question 7

### Question 8

### Question 9







