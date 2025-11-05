#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m <= 0) {
        fprintf(stderr, "Invalid dimensions.\n");
        return 1;
    }

    /* Allocate original A (n x m) and transpose T (m x n) as flat arrays */
    int *A = (int *)malloc((size_t)n * (size_t)m * sizeof *A);
    int *T = (int *)malloc((size_t)m * (size_t)n * sizeof *T);
    if (!A || !T) {
        perror("malloc");
        free(A); free(T);
        return 1;
    }

    /* Read elements of A using pointer arithmetic */
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (scanf("%d", A + (size_t)i * m + j) != 1) {
                fprintf(stderr, "Invalid element input.\n");
                free(A); free(T);
                return 1;
            }
        }
    }

    /* Print original matrix A */
    printf("Original matrix:\n");
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j) putchar(' ');
            printf("%d", *(A + (size_t)i * m + j));
        }
        putchar('\n');
    }

    /* Compute transpose T = A^T (so T is m x n) */
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            /* T[j][i] = A[i][j] using pointer math */
            *(T + (size_t)j * n + i) = *(A + (size_t)i * m + j);
        }
    }

    /* Print transpose */
    printf("Transposed matrix:\n");
    for (int i = 0; i < m; ++i) {          /* T has m rows */
        for (int j = 0; j < n; ++j) {      /* and n cols */
            if (j) putchar(' ');
            printf("%d", *(T + (size_t)i * n + j));
        }
        putchar('\n');
    }

    free(A);
    free(T);
    return 0;
}