#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WELCOME_PROMPT "Bienvenue dans le Shell ENSEA. \n Pour quitter, tapez 'exit'. \n "
#define BYE_PROMPT "Bye bye ... \n"
#define PROMPT "enseash % "

void display_welcome_prompt(void);
void display_bye_prompt(void);
void display_prompt(void);