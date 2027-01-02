#include "main.h"

typedef struct job
{
  int done;
  int pid;
  int stopped;
  char command[INPUT_SIZE];
  struct job *next;
} job_t;

static job_t *head = NULL;

void add_job(int child, const char *command, int stopped)
{
  job_t *new = malloc(sizeof(job_t));
  if(new == NULL)
    return;

  new->done = 0;
  new->pid = child;
  new->stopped = stopped;
  snprintf(new->command, sizeof(new->command), "%s", command);
  new->next = head;                                                       // Insert first
  head = new;
}

void remove_job(int child)
{
  job_t **link = &head;

  while(*link != NULL)
  {
    if((*link) -> pid == child)
    {
      job_t *temp = *link;
      *link = temp->next;
      free(temp);
      return;
    }
    link = &(*link)->next;
  }
}

void list_jobs(void)
{
    for (job_t *j = head; j != NULL; j = j->next)
    {
        if (j->done)
            continue;

        printf("[%d] %s  %s\n", j->pid,
               j->stopped ? "Stopped" : "Running", j->command);
    }
}

void allow_sigchld(int allow)
{
  sigset_t set;
  sigemptyset(&set);
  sigaddset(&set, SIGCHLD);
  if(allow)
    sigprocmask(SIG_UNBLOCK, &set, NULL);
  else
    sigprocmask(SIG_BLOCK, &set, NULL);
}

static void sigchld_handler(int signum)
{
  int saved_errno = errno;
  (void) signum;

  for(job_t *j = head; j != NULL; j = j->next)
  {
    int st;
    if(j->done || waitpid(j->pid, &st, WNOHANG | WUNTRACED) <= 0)
      continue;

    if(WIFSTOPPED(st))
    {
      j->stopped = 1;
      continue;
    }

    char msg[INPUT_SIZE + 100];
    int code;
    if(WIFEXITED(st))
      code = WEXITSTATUS(st);
    else
      code = 128 + WTERMSIG(st);

    int len = snprintf(msg, sizeof(msg), "\n[%d] %s: done, exit status %d\n%s", j->pid, j->command, code, prompt);
    write(STDOUT_FILENO, msg, len);
    j->done = 1;
  }
  errno = saved_errno;
}

void init_job_control(void)
{
  signal(SIGTTOU, SIG_IGN);
  struct sigaction sa;
  memset(&sa, 0, sizeof(sa));
  sa.sa_handler = sigchld_handler;
  sa.sa_flags = SA_RESTART;
  sigemptyset(&sa.sa_mask);
  sigaction(SIGCHLD, &sa, NULL);
  allow_sigchld(0);
}

void cleanup_jobs(void)
{
  job_t *j = head;
  while(j != NULL)
  {
    job_t *next = j->next;
    if(j->done)
      remove_job(j->pid);
    j = next;
  }
}

void wait_foreground(int child, const char * command)
{
  int status;

  pid = child;

  tcsetpgrp(STDIN_FILENO, child);                    // this is to give terminal to job

  if(waitpid(child, &status, WUNTRACED) > 0)
  {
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
      add_job(child, command, 1);
      printf("\nStopped, pid = %d\n",child);
    }
  }
  tcsetpgrp(STDIN_FILENO, getpgrp());                   // take it back 
  pid = 0;
}

static job_t *find_job(int child, int need_stopped)
{
  job_t *temp = head;

  while(temp != NULL)
  {
    if(temp->done)
    {
      temp = temp->next;
      continue;
    }
    if(child != 0)
    {
      if(temp -> pid == child)
        return temp;
    }
    else
    {
      if(need_stopped == 0 || temp->stopped == 1)           //need_stopped == 0: Any unfinished job is acceptable & need_stopped == 1: Only a stopped job is acceptable.
        return temp;
    }

    temp = temp->next;
  }

  return NULL;
}

void foreground_job(int child)
{
  job_t *temp = find_job(child, 0);

  if(temp == NULL)
  {
    printf("fg: No such job\n");
    last_status = 1;
    return;
  }

  char command[INPUT_SIZE];
  int target = temp->pid;
  strcpy(command, temp->command);
  remove_job(target);                                   // Added again if it is stopped

  printf("%s\n",command);
  tcsetpgrp(STDIN_FILENO, target);                       // gives terrminal to job
  kill(-target, SIGCONT);                                 // minus = whole group 
  wait_foreground(target, command);
}

void background_job(int child)
{
  job_t *temp = find_job(child, 1);

  if(temp == NULL)
  {
    printf("bg: No such job\n");
    last_status = 1;
    return;
  }

  temp->stopped = 0;
  kill(-temp->pid, SIGCONT);
  printf("[%d]  %s\n", temp->pid, temp->command);
  last_status = 0;
}


