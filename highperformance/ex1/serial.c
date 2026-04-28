#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void fill_matrix(double *mat, int N) {
   int i;
    for (i = 0; i < N * N; i++)
        mat[i] = (double)rand() / RAND_MAX;
}
int main() {
    int N,i,k,j;
    printf("Enter matrix dimension : ");
    if (scanf("%d", &N) != 1) return 1;
    double *A     = (double *)malloc(N * N * sizeof(double));
    double *B     = (double *)malloc(N * N * sizeof(double));
    double *Add   = (double *)malloc(N * N * sizeof(double));
    double *Sub   = (double *)malloc(N * N * sizeof(double));
    double *Mul   = (double *)malloc(N * N * sizeof(double));
    double *Trans = (double *)malloc(N * N * sizeof(double));
    if (!A || !B || !Add || !Sub || !Mul || !Trans) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    srand(time(NULL));
    fill_matrix(A, N);
    fill_matrix(B, N);
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (i = 0; i < N * N; i++)
        Add[i] = A[i] + B[i];
    for (i = 0; i < N * N; i++)
        Sub[i] = A[i] - B[i];
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            Trans[j * N + i] = A[i * N + j];
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            double sum = 0;
            for (k = 0; k < N; k++)
                sum += A[i * N + k] * B[k * N + j];
            Mul[i * N + j] = sum;
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("\nSerial Execution : %f seconds\n", time_taken);
    free(A); free(B); free(Add); free(Sub); free(Mul); free(Trans);

    return 0;
}

