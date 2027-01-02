#include "main.h"

void signal_handler(int signum)
{
    (void)signum;                  /* same action for SIGINT and SIGTSTP */

    if (pid == 0)                  /* no foreground program */
    {
        write(STDOUT_FILENO, "\n", 1);
        write(STDOUT_FILENO, prompt, strlen(prompt));
    }
}