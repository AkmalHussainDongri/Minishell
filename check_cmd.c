#include "main.h"

extern char *external_cmds[200];

int check_command_type(char *command)
{
    char *builtins[] = {"echo", "cd", "pwd", "exit", "jobs", "fg", "bg", NULL};

    for(int i = 0; builtins[i] != NULL; i++)
    {
        if(strcmp(builtins[i], command) == 0)
            return BUILTIN;
    }

    for(int i = 0; external_cmds[i] != NULL; i++)
    {
        if(strcmp(external_cmds[i] , command) == 0)
            return EXTERNAL;
    }

    return NO_COMMAND;
}

void extract_external_commands(char **external_commands)
{
    char line[100];
    int i = 0;
    FILE *fp = fopen("external_cmd.txt", "r");
    if(fp == NULL)
    {
        perror("external_cmd.txt");
        exit(1);
    }

    while(i < 199 && fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';         // to remove newline character
        external_commands[i++] = strdup(line);
    }

    external_commands[i] = NULL;
    fclose(fp);
}

int s_read(char *input_string, char **argv)
{
    int i = 0;
    char *token = strtok(input_string, " ");
    while(token != NULL)
    {
        argv[i++] = token;
        token = strtok(NULL, " ");
    }
    argv[i] = NULL;
    return i;
}