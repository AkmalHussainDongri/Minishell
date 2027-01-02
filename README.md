# Minishell (msh)

A minimal Linux shell written in C, built as part of the Linux Internals module to practise process creation, signals, pipes and job control.

## Features
- Default prompt `msh>`, customizable with `PS1=NEW_PROMPT`
- External commands using `fork()`, `execvp()` and `waitpid()`
- Built-in commands: `cd`, `pwd`, `echo`, `exit`
- Special variables:
  - `echo $?` : exit status of the last command
  - `echo $$` : PID of msh
  - `echo $SHELL` : path of the msh executable
- Signal handling: Ctrl+C and Ctrl+Z
- Multiple pipes, e.g. `ls -l /dev | grep tty | wc -l`
- Job control: `&`, `jobs`, `fg [pid]`, `bg [pid]`

## Build and run
```bash
gcc -Wall main.c check_cmd.c internal.c signal.c pipe.c job_control.c -o msh
./msh
```
Run it from the project folder, because `msh` reads `external_cmd.txt` at startup.

## Project structure
| File | Purpose |
|---|---|
| `main.c` | Main loop, `PS1`, process creation |
| `check_cmd.c` | Command type check and input splitting |
| `internal.c` | Built-in commands |
| `pipe.c` | Pipe handling |
| `signal.c` | `SIGINT` and `SIGTSTP` handler |
| `job_control.c` | Job list, `SIGCHLD`, `fg`, `bg` |
| `main.h` | Headers and declarations |
| `external_cmd.txt` | List of supported external commands |

## Example
```
msh> sleep 50 &
[2014] running in background
msh> jobs
[2014] Running  sleep 50
msh> fg
sleep 50
```

## Limitations
- Pipes need spaces around `|`
- Redirection (`>`, `<`) and quoted arguments are not supported

## Author
Akmal Hussain
