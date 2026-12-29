#include "main.h"

void execute_internal_commands(char *input_string)
{
    // 1. exit 2. pwd 3. cd 4. echo
    char *args[64];
    if(s_read(input_string, args) == 0)
        return;

    if(strcmp(args[0], "exit") == 0)
    {
        exit(last_status);
    }
    else if(strcmp(args[0], "pwd") == 0)
    {
       char cwd[1024];
       //char *getcwd(char *buf, size_t size);
       if(getcwd(cwd, sizeof(cwd)) != NULL)                 // it is used to get current working directory (getcwd)
       {
            //print the buffer 
            printf("%s\n", cwd);
            last_status = 0;
       }
       else
       {
            perror("pwd");
            last_status = 1;
       }
       
    }

    else if(strcmp(args[0], "cd") == 0)
    {
        // change the directory using chdir()
        char *path;
        if(args[1] == NULL)
            path = getenv("HOME");
        else
            path = args[1];

        if(path == NULL || chdir(path) != 0)
        {
            // if not successful print error
            perror("chdir");
            last_status = 1;
        }
        else
        {
            last_status = 0;
        }
    }

    else if(strcmp(args[0], "echo") == 0)
    {
        for(int i = 1; args[i] != NULL; i++)
        {
            if(i > 1)
                printf(" ");

            if(strcmp(args[i], "$?") == 0)
                printf("%d",last_status);
            else if(strcmp(args[i], "$$") == 0)
                printf("%d", getpid());
            else if(strcmp(args[i], "$SHELL") == 0)
            {
                char path[1024];
                ssize_t len = readlink("/proc/self/exe",path, sizeof(path) - 1);            // /proc/self/exe is a special symbolic link that points to the executable file of the currently running process 

                if(len > 0)
                {
                    path[len] = '\0';
                    printf("%s", path);
                }
                else
                {
                    printf("%s", args[i]);
                }
            }
            printf("\n");
            last_status = 0;
        }
        
        //if echo $SHELL
            getenv("SHELL");
        // if echo $?
            //print the last completed child exit status
        // if echo $$
            //use getpid() & print the pid
    }

    //jobs:
    //call print_list(head); 

    //fg: foreground process
    //kill(pid, SIGCONT); -> to execute the process in forground
    // waitpid(pid, NULL, WUNTRACED); -> to wait for the process to complete


    //bg: background process
    //1. register the signal handler for SIGCHLD
    // 2. write the signal handler
    // void sigchld_handler(int signum)
    // if(signum == SIGCINT || signum == SIGTSTP)
    // {  ....  }
    // if(signum == SIGCHLD)
    // waitpid
    // delete_at_first


}