#include "main.h"
extern int pid;

void signal_handler(int signum)
{
    // if child is not present
    if(pid == 0)
    {
        write(STDOUT_FILENO, "\n", 1);
        write(STDOUT_FILENO, prompt, strlen(prompt));
    }
    else
    {
        // if child is present
            //if signum is SIGTSTP
                //store the process into LL as insert_first(stack)

        
    }

    
}