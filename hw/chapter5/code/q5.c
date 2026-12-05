#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main(void) {
    pid_t rc = fork();
    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        pid_t child_wait = wait(NULL);
        printf("[Child  PID=%d] wait() returned: %d (errno: %s)\n",
               getpid(), child_wait, strerror(errno));
    } else {
        pid_t parent_wait = wait(NULL);
        printf("[Parent PID=%d] wait() returned child PID: %d\n",
               getpid(), parent_wait);
    }
    return 0;
}
