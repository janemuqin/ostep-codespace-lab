#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    int fd = open("hw/chapter5/data/code_q2.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open failed");
        exit(1);
    }

    pid_t rc = fork();
    if (rc < 0) {
        perror("fork failed");
        exit(1);
    } else if (rc == 0) {
        const char *msg = "Child writing line...\n";
        for (int i = 0; i < 5; i++) {
            write(fd, msg, strlen(msg));
        }
    } else {
        const char *msg = "Parent writing line...\n";
        for (int i = 0; i < 5; i++) {
            write(fd, msg, strlen(msg));
        }
        wait(NULL);
    }
    close(fd);
    return 0;
}
