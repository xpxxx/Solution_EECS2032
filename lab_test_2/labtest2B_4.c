#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 1;
    if (n <= 0 || m <= 0) return 0;
    // you can write int *row = (int *)malloc(m * sizeof(int)); instead of int *row = (int *)malloc((size_t)m * sizeof *row);
    /* 
    *  sizeof(int) vs sizeof *row
    *
    *   • sizeof(int): hard-codes the element type as int.
    *   • sizeof *row: automatically follows the actual type that 'row' points to (deduced at compile time).
    *   • Advantage: if we later change 'row' to another type (e.g., long long*, double*),
    *     sizeof *row will still be correct automatically, avoiding mistakes like
    *     forgetting to change sizeof(long long) and causing insufficient allocation or overflow.
    *    Conclusion: In C, using sizeof *row (type-deduced form) is safer and less error-prone.
    */
    int *row = (int *)malloc((size_t)m * sizeof *row);
    if (!row) return 1;

    for (int i = 0; i < n; ++i) {
        int all_positive = 1;

        for (int j = 0; j < m; ++j) {
            if (scanf("%d", &row[j]) != 1) { free(row); return 1; }
            if (row[j] <= 0) all_positive = 0;   // strictly positive
        }

        if (all_positive) {
            for (int j = 0; j < m; ++j) {
                if (j) putchar(' ');
                printf("%d", row[j]);
            }
            putchar('\n');
        }
    }

    free(row);
    return 0;
}