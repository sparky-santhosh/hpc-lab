#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>

void mul(int m,int p,int *a,int *b,int *rp, double *tmem, int idx) {
    struct timespec st, en;
    clock_gettime(CLOCK_MONOTONIC, &st);
    int i,k,j;
    for(j=0; j<p; j++) {
        rp[idx*p+j] = 0;
        for(k=0; k<m; k++) {
            rp[idx*p+j] += a[idx*m+k] * b[k*p+j];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &en);
    tmem[idx] = (en.tv_sec - st.tv_sec) + (en.tv_nsec - st.tv_nsec) / 1e9;

}
void add(int m,int p,int *a,int *b,int *rp,double *tmem,int idx)
{
    struct timespec st, en;
    clock_gettime(CLOCK_MONOTONIC, &st);
    int i,k,j;
    for(i=0; i<m; i++) {
        for(j=0; j<p; j++) {
            rp[i*p+j] = a[i*p+j] + b[i*p+j];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &en);
    tmem[idx] = (en.tv_sec - st.tv_sec) + (en.tv_nsec - st.tv_nsec) / 1e9;

}
void sub(int m,int p,int *a,int *b,int *rp,double *tmem,int idx)
{
    struct timespec st, en;
    clock_gettime(CLOCK_MONOTONIC, &st);
    int i,k,j;
    for(i=0; i<m; i++) {
        for(j=0; j<p; j++) {
            rp[i*p+j] = a[i*p+j] - b[i*p+j];
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &en);
    tmem[idx] = (en.tv_sec - st.tv_sec) + (en.tv_nsec - st.tv_nsec) / 1e9;

}
void trans(int m,int p,int *a,int *result,double *tmem,int idx){
        struct timespec st, en;
        clock_gettime(CLOCK_MONOTONIC, &st);
        int i,j;
        for(i=0;i<m;i++){
                for(j=0;j<p;j++){
                        result[i*p+j]=a[j*p+i];
                }
        }
        clock_gettime(CLOCK_MONOTONIC, &en);
        tmem[idx] = (en.tv_sec - st.tv_sec) + (en.tv_nsec - st.tv_nsec) / 1e9;

}

int  main() {
    int m, n, p, i, j, k;
    printf("Enter n for dimension: "); scanf("%d",&n);
    m=n;
    p=n;
    int sz = (m*n + n*p + m*p) * sizeof(int);
    int sid = shmget(IPC_PRIVATE, sz, IPC_CREAT | 0666);
    int *mem = (int*)shmat(sid, 0, 0);
    int tid = shmget(IPC_PRIVATE, m * sizeof(double), IPC_CREAT | 0666);
    double *tmem = (double*)shmat(tid, 0, 0);
    int did = shmget(IPC_PRIVATE, sizeof(double), IPC_CREAT | 0666);
    double *det_mem = (double*)shmat(did, 0, 0);

    int *a = mem;
    int *b = mem + m*n;
    int *rp = mem + m*n + n*p;

    srand(time(0));
    for(i=0; i<m*n; i++) a[i] = 10 + rand() % 90;
    for(i=0; i<n*p; i++) b[i] = 10 + rand() % 90;


    for(i=0; i<4; i++) {
        if(fork() == 0) {
            if(i==0)
            {
                mul(m, p, a, b, rp, tmem, 0);
            }
            else if(i==1)
            {
                add(m, p, a, b, rp, tmem, 1);
            }
            else if(i==2)
            {
                sub(m, p, a, b, rp, tmem, 2);
            }
            else
            {
                trans(m,p,a,rp,tmem, 3);
            }
            exit(0);
        }
    }
    for(i=0; i<4; i++) wait(NULL);
    double t_par = -1;
    for(i=0; i<4; i++) {
        if(t_par < tmem[i]) t_par = tmem[i];
    }   
    printf("\nParallel Execution Time : %lf sec\n", t_par);
    shmdt(mem);
    shmdt(tmem);
    shmdt(det_mem);
    shmctl(sid, IPC_RMID, NULL);
    shmctl(tid, IPC_RMID, NULL);
    shmctl(did, IPC_RMID, NULL);
    return 0;
}
