// file: fork_example.c
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    
    pid_t pid = fork();
   
    printf("PID: %d\n", getpid());

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }
    else if (pid == 0) {
        printf("Child Process\n");
        printf("Child PID: %d\n", getpid());
        printf("Parent PID: %d\n", getppid());
        exit(0);
    }
    else {
        wait(NULL);
        printf("Parent Process\n");
        printf("Parent PID: %d\n", getpid());
    }

    return 0;
}