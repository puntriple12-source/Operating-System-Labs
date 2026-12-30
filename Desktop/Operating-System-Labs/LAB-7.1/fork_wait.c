#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    printf("Main process\n");
    fflush(stdout);

    fork();        
    wait(NULL);   

    printf("Child process\n");   
    return 0;
}
