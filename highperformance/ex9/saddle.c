#include <stdio.h>
#include <omp.h>
int main() {
    int n,i,j,k,c=0;
    printf("Enter matrix dimension: ");
    scanf("%d",&n);
    int arr[n][n];
    printf("Enter the elements of the matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &arr[i][j]);
        }
    }
    #pragma omp parallel for reduction(+:c)
    for (i = 0; i < n; i++) {
        int row_min = arr[i][0];
        int col_index = 0;
        for (j = 1; j < n; j++) {
            if (arr[i][j] < row_min) {
                row_min = arr[i][j];
                col_index = j;
            }
        }
        int f = 1;
        for (k = 0; k <n; k++) {
            if (arr[k][col_index] > row_min) {
                f = 0;
                break;
            }
        }
        if (f) {
            c++;
        }
    }
    printf("\nTotal Saddle Points found: %d\n", c);
    return 0;
}

