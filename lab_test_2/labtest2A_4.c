#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n1, m1, n2, m2;

    if (scanf("%d %d", &n1, &m1) != 2) return 1;
    long long total1 = (long long)n1 * m1;
    int *A = NULL;
    if (total1 > 0) {
        // size_t is an unsigned integer type that is guaranteed to be large enough to store the size of the largest object the program can handle.
        // It is the standard type used to represent sizes, lengths, and array indexes in C.
        // malloc(size_t size) : If I delete the (size_t) cast, the compiler will issue a warning and implicitly convert long long to size_t.
        A = (int *)malloc(sizeof(int) * (size_t)total1);
        if (!A) return 1;
        for (long long i = 0; i < total1; ++i)
            if (scanf("%d", &A[i]) != 1) { free(A); return 1; }
    }

    if (scanf("%d %d", &n2, &m2) != 2) { free(A); return 1; }
    long long total2 = (long long)n2 * m2;
    int *B = NULL;
    if (total2 > 0) {
        B = (int *)malloc(sizeof(int) * (size_t)total2);
        if (!B) { free(A); return 1; }
        for (long long i = 0; i < total2; ++i)
            if (scanf("%d", &B[i]) != 1) { free(A); free(B); return 1; }
    }

    int diagA = (n1 < m1) ? n1 : m1;          // diagonal length of A
    int diagB = (n2 < m2) ? n2 : m2;          // diagonal length of B
    int upto  = (diagA < diagB) ? diagA : diagB;

    for (int i = 0; i < upto; ++i) {
        int aii = A[i * m1 + i];
        int bii = B[i * m2 + i];
        if (aii == bii) {
            // print row i of A
            for (int c = 0; c < m1; ++c) {
                if (c) putchar(' ');
                printf("%d", A[i * m1 + c]);
            }
            if (m1 > 0) putchar('\n');
        }
    }

    free(A);
    free(B);
    return 0;
}