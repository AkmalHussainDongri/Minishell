#include "main.h"
#include<stdio.h>
#include<errno.h>

char prompt[50] = "msh> ";
char *external_cmds[200];  
char *argv[50];
int pid;
int last_status; 
int main()
{
    system("clear");
    char input_string[INPUT_SIZE];
    scan_input(prompt, input_string);
}

void scan_input(char *prompt, char * input_string)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    extract_external_commands(external_cmds);
    while(1)
    {
        printf("%s", prompt);
        fflush(stdout);

        if(fgets(input_string, INPUT_SIZE, stdin) == NULL)
            break;
        input_string[strcspn(input_string, "\n")] = '\0';
        // check whether i/p string is PS1 or not
        if(strncmp("PS1=", input_string, 4) == 0 && strchr(input_string, ' ') == NULL)
        {
            snprintf(prompt, 50, "%s", input_string + 4);
            continue;
        }
        
        char *command = get_command(input_string);
        if(command[0] == '\0')
            continue;
        
        int ret = check_command_type(command);

        /* 1. a built-in with a pipe is run as external */
        if (ret == BUILTIN && strstr(input_string, " | ") != NULL)
            ret = EXTERNAL;

        /* 2. then choose how to run it */
        if (ret == BUILTIN)
        {
            execute_internal_commands(input_string);
        }
        else if(ret == EXTERNAL)
        {
            //step - 1: covert i/p string 1D array into 1D to 2D
            s_read(input_string, argv);
            // step - 2: check pipe is present or not (using strcmp)
            int status;
            pid = fork();
            if(pid < 0)
            {
                perror("fork");
            }
            else if(pid == 0)
            {
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);
                execute_n_pipe(argv); 
            }
            else
            {
                //parent 
                waitpid(pid, &status, WUNTRACED);
                if(WIFEXITED(status))
                    last_status = WEXITSTATUS(status);
                else if(WIFSIGNALED(status))
                {
                    last_status = 128 + WTERMSIG(status);
                    printf("\n");
                }
                else if(WIFSTOPPED(status))
                {
                    last_status = 128 + WSTOPSIG(status);
                    printf("\nStopped, pid = %d\n",pid);
                }
            }
            pid = 0;    
            }
            else 
            {
                //print error
                printf("%s: Command not found\n", command);
                last_status = 127;
            }
        }

    }

char *get_command(char *input_string)
{
    // cd batch => cmd = cd
    // ls -l =>cmd = ls
    //get the first word of the i/p string and return it
    static char command[INPUT_SIZE];
    command[0] = '\0';
    sscanf(input_string, "%s", command);        // to take first word only as it is a command
    return command;
}