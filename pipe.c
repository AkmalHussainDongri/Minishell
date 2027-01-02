#include "main.h"

void execute_n_pipe(char **argv)            // It runs inside the child so it never returns
{
    int start = 0;                          // First word of the current command

    for(int i = 0; argv[i] != NULL; i++)
    {
        if(strcmp(argv[i], "|") != 0)
            continue;

        argv[i] = NULL;                     // Ending this command here as the above condition we have checked for pipe, if it is not present then no need
        
        if(argv[start] == NULL || argv[i + 1] == NULL)
        {
            fprintf(stderr, "syntax error near |\n");
            _exit(2);
        }

        int fd[2];
        if(pipe(fd) < 0)
        {
            perror("pipe");
            _exit(1);
        }

        pid_t child = fork();
        if(child < 0)
        {
            perror("fork");
            _exit(1);
        }

        if(child == 0)                                      // It is used for writing into the file
        {
            close(fd[0]);
            dup2(fd[1], STDOUT_FILENO);
            close(fd[1]);
            execvp(argv[start], argv + start);
            perror(argv[start]);
            _exit(127);
        }
        else                                                // It is used for reading into the file
        {
            close(fd[1]);
            dup2(fd[0], STDIN_FILENO);
            close(fd[0]);
            start = i + 1;
        } 
    }
    execvp(argv[start], argv + start);
    perror(argv[start]);
    _exit(127);
}