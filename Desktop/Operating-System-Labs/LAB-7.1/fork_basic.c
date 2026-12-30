#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    printf("Before fork | My PID: %d\n", (int)getpid());
    fflush(stdout);

    fork();

    printf("After fork  | My PID: %d\n", (int)getpid());
    wait(NULL);
    return 0;
}

