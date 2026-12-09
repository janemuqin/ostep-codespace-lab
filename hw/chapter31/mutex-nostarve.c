#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include "common_threads.h"

typedef struct __ns_mutex_t {
    int room1;
    int room2;
    sem_t mutex;
    sem_t t1;
    sem_t t2;
} ns_mutex_t;

void ns_mutex_init(ns_mutex_t *m) {
    m->room1 = 0;
    m->room2 = 0;
    Sem_init(&m->mutex, 1);
    Sem_init(&m->t1, 1);
    Sem_init(&m->t2, 0);
}

void ns_mutex_acquire(ns_mutex_t *m) {
    Sem_wait(&m->mutex);
    m->room1++;
    Sem_post(&m->mutex);

    Sem_wait(&m->t1);
    m->room2++;
    Sem_wait(&m->mutex);
    m->room1--;
    if (m->room1 == 0) {
        Sem_post(&m->mutex);
        Sem_post(&m->t2);
    } else {
        Sem_post(&m->mutex);
        Sem_post(&m->t1);
    }

    Sem_wait(&m->t2);
    m->room2--;
}

void ns_mutex_release(ns_mutex_t *m) {
    if (m->room2 == 0) {
        Sem_post(&m->t1);
    } else {
        Sem_post(&m->t2);
    }
}

ns_mutex_t m;
int counter = 0;
int loops = 1000;

void *worker(void *arg) {
    long id = (long) arg;
    int count = 0;
    for (int i = 0; i < loops; i++) {
        ns_mutex_acquire(&m);
        counter++;
        count++;
        ns_mutex_release(&m);
    }
    printf("thread %ld finished %d iterations\n", id, count);
    return NULL;
}

int main(int argc, char *argv[]) {
    int num_threads = (argc > 1) ? atoi(argv[1]) : 4;
    if (argc > 2) loops = atoi(argv[2]);
    ns_mutex_init(&m);
    pthread_t p[num_threads];
    printf("parent: begin\n");
    for (long i = 0; i < num_threads; i++)
        Pthread_create(&p[i], NULL, worker, (void *) i);
    for (int i = 0; i < num_threads; i++)
        Pthread_join(p[i], NULL);
    printf("parent: end (counter = %d, expected = %d)\n", counter, num_threads * loops);
    return 0;
}
