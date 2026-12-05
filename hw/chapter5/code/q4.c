#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

extern char **environ;

int main(void) {
    char *argv[] = {"ls", "-l", NULL};

    for (int i = 0; i < 6; i++) {
        pid_t rc = fork();
        if (rc < 0) {
            perror("fork failed");
            exit(1);
        } else if (rc == 0) {
            printf("=== Running exec variant %d ===\n", i + 1);
            fflush(stdout);
            switch (i) {
                case 0: execl("/bin/ls", "ls", "-l", NULL); break;
                case 1: execle("/bin/ls", "ls", "-l", NULL, environ); break;
                case 2: execlp("ls", "ls", "-l", NULL); break;
                case 3: execv("/bin/ls", argv); break;
                case 4: execvp("ls", argv); break;
                case 5: execvpe("ls", argv, environ); break;
            }
            perror("exec failed");
            exit(1);
        } else {
            wait(NULL);
        }
    }
    return 0;
}
