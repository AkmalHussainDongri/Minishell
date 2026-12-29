# Minishell (msh) - in progress
A Linux shell written in C.

## Done
- msh> prompt, customizable with PS1
- External commands using fork, execvp and waitpid
- Built-ins: cd, pwd, echo, exit
- Special variables: $?, $$, $SHELL

## To do
Signals, pipes, job control

## Run
    gcc -Wall main.c check_cmd.c internal.c signal.c -o msh
    ./msh
