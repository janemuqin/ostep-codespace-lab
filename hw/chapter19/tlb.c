#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sched.h>
#include <unistd.h>
int main(int argc, char *argv[]){
    if(argc<3) return 1;
    int np=atoi(argv[1]); long nt=atol(argv[2]);
    int jump=sysconf(_SC_PAGESIZE)/sizeof(int);
    cpu_set_t s; CPU_ZERO(&s); CPU_SET(0,&s); sched_setaffinity(0,sizeof(s),&s);
    size_t tot=(size_t)np*jump;
    int *a=calloc(tot,sizeof(int));
    for(size_t i=0;i<tot;i+=jump) a[i]=1;
    struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
    for(long t=0;t<nt;t++) for(size_t i=0;i<tot;i+=jump) a[i]+=1;
    clock_gettime(CLOCK_MONOTONIC,&t1);
    volatile int sink=a[0]; (void)sink;
    double ns=(t1.tv_sec-t0.tv_sec)*1e9+(t1.tv_nsec-t0.tv_nsec);
    printf("%d\t%.3f\n",np,ns/((double)np*nt));
    free(a); return 0;
}
