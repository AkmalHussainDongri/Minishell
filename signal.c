#include "main.h"
extern int pid;

void signal_handler(int signum)
{
    // if child is not present
    if(pid == 0)
    {
        printf("\n");
        printf("%s", prompt);
        fflush(stdout);
    }
    else
    {
        // if child is present
            //if signum is SIGTSTP
                //store the process into LL as insert_first(stack)

        
    }

    
}