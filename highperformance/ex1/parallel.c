#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>
int main() {
    int N,i,j,k;
    printf("Enter matrix dimension (N for NxN): ");
    if (scanf("%d", &N) != 1) return 1;
    size_t matrix_size = N * N * sizeof(double);
    size_t total_shm_size = matrix_size * 6;
    int shmid = shmget(IPC_PRIVATE, total_shm_size, IPC_CREAT | 0666);
    if (shmid < 0) 
    { 
       perror("shmget");
       exit(1);
    }
    void *shm_ptr = shmat(shmid, NULL, 0);
    double *A     = (double *)shm_ptr;
    double *B     = (double *)(shm_ptr + matrix_size);
    double *Add   = (double *)(shm_ptr + 2 * matrix_size);
    double *Sub   = (double *)(shm_ptr + 3 * matrix_size);
    double *Mul   = (double *)(shm_ptr + 4 * matrix_size);
    double *Trans = (double *)(shm_ptr + 5 * matrix_size);
    srand(time(NULL));
    for (i = 0; i < N * N; i++) {
        A[i] = (double)rand() / RAND_MAX;
        B[i] = (double)rand() / RAND_MAX;
    }
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    if (fork() == 0) {
        for (i = 0; i < N * N; i++){
	   Add[i] = A[i] + B[i];
	}
	   exit(0);
    }
    if (fork() == 0) {
        for (i = 0; i < N * N; i++) 
	   Sub[i] = A[i] - B[i];
        exit(0);
    }
    if (fork() == 0) {
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++)
                Trans[j * N + i] = A[i * N + j];
        exit(0);
    }
    if (fork() == 0) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                Mul[i*N+j]=0;
                for (k = 0; k < N; k++)
                    Mul[i*N+j]+= A[i * N + k] * B[k * N + j];
            }
        }
        exit(0);
}
for (i = 0; i < 4; i++)
wait(NULL);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("\nExecution Time : %f seconds\n", time_taken);
    shmdt(shm_ptr);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}

