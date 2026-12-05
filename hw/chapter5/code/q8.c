#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int pfd[2];
    if (pipe(pfd) < 0) { perror("pipe"); exit(1); }

    if (fork() == 0) {
        close(pfd[0]);
        dup2(pfd[1], STDOUT_FILENO);
        close(pfd[1]);
        execlp("ls", "ls", NULL);
        perror("execlp ls"); exit(1);
    }

    if (fork() == 0) {
        close(pfd[1]);
        dup2(pfd[0], STDIN_FILENO);
        close(pfd[0]);
        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc"); exit(1);
    }

    close(pfd[0]);
    close(pfd[1]);
    wait(NULL);
    wait(NULL);
    printf("[Parent] Pipeline (ls | wc -l) completed.\n");
    return 0;
}
