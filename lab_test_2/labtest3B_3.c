#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m <= 0) {
        fprintf(stderr, "Invalid dimensions.\n");
        return 1;
    }

    /* Allocate original A (n x m) and result R (n x m) as flat arrays */
    int *A = (int *)malloc((size_t)n * (size_t)m * sizeof *A);
    int *R = (int *)malloc((size_t)n * (size_t)m * sizeof *R);
    if (!A || !R) {
        perror("malloc");
        free(A); free(R);
        return 1;
    }

    /* Read A using pointer arithmetic (row-major) */
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (scanf("%d", A + (size_t)i * m + j) != 1) {
                fprintf(stderr, "Invalid element input.\n");
                free(A); free(R);
                return 1;
            }
        }
    }

    /* Print original matrix */
    printf("Original matrix:\n");
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j) putchar(' ');
            printf("%d", *(A + (size_t)i * m + j));
        }
        putchar('\n');
    }

    /* Manipulate: multiply non-diagonals by 0-based row index i */
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int val = *(A + (size_t)i * m + j);
            if (i == j) {
                *(R + (size_t)i * m + j) = val;        /* keep diagonal */
            } else {
                *(R + (size_t)i * m + j) = i * val;    /* multiply by row index */
            }
        }
    }

    /* Print manipulated matrix */
    printf("Manipulated matrix:\n");
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j) putchar(' ');
            printf("%d", *(R + (size_t)i * m + j));
        }
        putchar('\n');
    }

    free(A);
    free(R);
    return 0;
}