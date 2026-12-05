#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t c1 = fork();
    if (c1 < 0) {
        perror("fork c1 failed");
        exit(1);
    } else if (c1 == 0) {
        sleep(1);
        printf("[Child 1 PID=%d] finished first\n", getpid());
        exit(10);
    }

    pid_t c2 = fork();
    if (c2 < 0) {
        perror("fork c2 failed");
        exit(1);
    } else if (c2 == 0) {
        sleep(2);
        printf("[Child 2 PID=%d] finished second\n", getpid());
        exit(20);
    }

    int status;
    pid_t w = waitpid(c2, &status, 0);
    printf("[Parent] waitpid() specifically waited for PID=%d, exit code=%d\n",
           w, WEXITSTATUS(status));
    waitpid(c1, NULL, 0);
    return 0;
}
