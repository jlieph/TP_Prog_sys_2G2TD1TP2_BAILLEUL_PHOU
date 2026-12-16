#include "display.h"

void display_welcome_prompt()
{
    write(STDOUT_FILENO, WELCOME_PROMPT, strlen(WELCOME_PROMPT));
}

void display_bye_prompt()
{
    write(STDOUT_FILENO, BYE_PROMPT, strlen(BYE_PROMPT));
}

void display_prompt()
{
    write(STDOUT_FILENO, PROMPT, strlen(PROMPT));
}
