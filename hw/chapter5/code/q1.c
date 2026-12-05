#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void) {
    int x = 100;
    printf("[Parent before fork] PID=%d, x=%d\n", getpid(), x);

    pid_t rc = fork();
    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        printf("[Child initial]      PID=%d, x=%d\n", getpid(), x);
        x = 200;
        printf("[Child modified]     PID=%d, x=%d\n", getpid(), x);
    } else {
        x = 300;
        printf("[Parent modified]    PID=%d, x=%d\n", getpid(), x);
        wait(NULL);
        printf("[Parent after wait]  PID=%d, x=%d\n", getpid(), x);
    }
    return 0;
}
