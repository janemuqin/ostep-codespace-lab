#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    int pfd[2];
    if (pipe(pfd) < 0) {
        perror("pipe failed");
        exit(1);
    }

    pid_t rc = fork();
    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        close(pfd[0]);
        printf("hello\n");
        fflush(stdout);
        if (write(pfd[1], "x", 1) < 0) {
            perror("write failed");
        }
        close(pfd[1]);
    } else {
        close(pfd[1]);
        char buf;
        if (read(pfd[0], &buf, 1) < 0) {
            perror("read failed");
        }
        printf("goodbye\n");
        close(pfd[0]);
    }
    return 0;
}
