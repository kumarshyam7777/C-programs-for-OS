// file: exec_example.c
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Before exec\n");

    execl("/bin/ls", "ls", "-l", NULL);

    printf("This will not execute if exec works\n");

    return 0;
}