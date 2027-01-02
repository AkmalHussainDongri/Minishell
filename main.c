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

int check_background(char *line)
{
    int i = strlen(line) - 1;

    while (i >= 0 && line[i] == ' ')    /* skip trailing spaces */
        i--;

    if (i < 0 || line[i] != '&')        /* not a background command */
        return 0;

    line[i] = '\0';                     /* remove the & */
    return 1;
}

void scan_input(char *prompt, char * input_string)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    extract_external_commands(external_cmds);
    init_job_control();
    while(1)
    {
        cleanup_jobs();
        printf("%s", prompt);
        fflush(stdout);

        allow_sigchld(1);
        char *line = fgets(input_string, INPUT_SIZE, stdin);
        allow_sigchld(0);
        if (line == NULL)
            break;
        input_string[strcspn(input_string, "\n")] = '\0';
        // check whether i/p string is PS1 or not
        if(strncmp("PS1=", input_string, 4) == 0 && strchr(input_string, ' ') == NULL)
        {
            snprintf(prompt, 50, "%s", input_string + 4);
            continue;
        }
        
        int background = check_background(input_string);
        char *command = get_command(input_string);
        if(command[0] == '\0')
            continue;
        
        int ret = check_command_type(command);

        /* 1. a built-in with a pipe is run as external */
        if (ret == BUILTIN &&(background || strstr(input_string, " | ") != NULL))
            ret = EXTERNAL;

        /* 2. then choose how to run it */
        if (ret == BUILTIN)
        {
            execute_internal_commands(input_string);
        }
        else if(ret == EXTERNAL)
        {
            char full_command[INPUT_SIZE];
            strcpy(full_command, input_string);            
            //step - 1: covert i/p string 1D array into 1D to 2D
            s_read(input_string, argv);
            fflush(stdout);
            // step - 2: check pipe is present or not (using strcmp)
            int child = fork();
            if(child < 0)
            {
                perror("fork");
            }
            else if(child == 0)
            {
                setpgid(0, 0);
                if(!background)
                    tcsetpgrp(STDIN_FILENO, getpid()); 
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);
                signal(SIGTTOU, SIG_DFL);
                signal(SIGCHLD, SIG_DFL);
                allow_sigchld(1);
                execute_n_pipe(argv); 
            }
            else                                   /* parent */
            {
                setpgid(child, child);
                if (background)
                {
                    add_job(child, full_command, 0);
                    printf("[%d] running in background\n", child);
                    last_status = 0;
                }
                else
                {
                    wait_foreground(child, full_command);
                }
            }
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