#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    fork();   /* first fork */
    fork();   /* second fork */

    printf("PID: %d, Parent PID: %d\n", (int)getpid(), (int)getppid());
    fflush(stdout);

    while (wait(NULL) > 0)   
        ;
    return 0;
}

