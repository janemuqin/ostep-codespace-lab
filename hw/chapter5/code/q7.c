#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t rc = fork();
    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        close(STDOUT_FILENO);
        printf("This message will NOT appear on stdout!\n");
    } else {
        wait(NULL);
        printf("[Parent] Child finished; parent stdout still works.\n");
    }
    return 0;
}
