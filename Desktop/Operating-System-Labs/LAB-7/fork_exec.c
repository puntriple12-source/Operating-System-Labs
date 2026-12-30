#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        
        printf("Child (PID %d) running ls\n", (int)getpid());
        fflush(stdout);
        execl("/bin/ls", "ls", "-l", (char *)NULL);

        perror("exec failed");   
        _exit(EXIT_FAILURE);
    }

    
    wait(NULL);
    printf("Parent (PID %d): child finished\n", (int)getpid());
    return 0;
}

