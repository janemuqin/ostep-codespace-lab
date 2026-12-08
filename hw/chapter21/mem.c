#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

double Time_GetSeconds() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec / 1e6;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: spin <memory (MB)>\n");
        exit(1);
    }
    long long int size = (long long int) atoi(argv[1]) * 1024 * 1024;
    char *x = (char *) malloc(size);
    if (x == NULL) {
        fprintf(stderr, "memory allocation failed\n");
        exit(1);
    }
    long long int num_ints = size / sizeof(int);
    int *p = (int *) x;
    printf("allocating %lld bytes (%.2f MB)\n", size, size / (1024.0 * 1024.0));
    fflush(stdout);

    int loop_count = 0;
    while (1) {
        double t1 = Time_GetSeconds();
        for (long long int i = 0; i < num_ints; i++) {
            p[i] += 1;
        }
        double t2 = Time_GetSeconds();
        printf("loop %d in %.2f ms (bandwidth: %.2f MB/s)\n", loop_count++, (t2 - t1) * 1000.0, size / (1024.0 * 1024.0 * (t2 - t1)));
        fflush(stdout);
    }
    return 0;
}
