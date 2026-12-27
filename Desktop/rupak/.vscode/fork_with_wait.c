#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
  int shared_var = 100;
  pid_t pid = fork(); // fork call

  if (pid == 0)
  {
    shared_var = 200;
    printf("Child Process: shared_var = %d\n", shared_var);
  } else {
    wait(NULL);
    printf("Parent Process: shared_var = %d\n", shared_var);
  }
  return 0;
}
