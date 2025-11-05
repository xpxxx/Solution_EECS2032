#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 1;
    if (n < 0 || m < 0) return 1;  // simple guard

    long long total = (long long)n * (long long)m;

    // why we need malloc? because we don't know the size of the array at compile time, so we need to allocate memory at runtime.
    // can we use int a[n][m] or a[n*m] ?
    // no, because we don't know the size of the array at compile time, so we need to allocate memory at runtime.
    // if we use int a[n][m] or a[n*m] with static allocation, we need to know the size of the array at compile time, which is not possible.
    // so we need to use malloc to allocate memory at runtime.
    // malloc is a function that allocates memory on the heap.
    // malloc returns a pointer to the allocated memory.
    // we need to free the memory after we use it.

   
    int *a = NULL;
    if (total > 0) {
        a = (int *)malloc(sizeof(int) * (size_t)total);
        if (!a) return 1;
        for (long long i = 0; i < total; ++i) {
            if (scanf("%d", &a[i]) != 1) { free(a); return 1; }
        }
    }
     //Row-major order means the elements of a 2D array (matrix) are stored row by row in memory.
    //Column-major order means the elements of a 2D array (matrix) are stored column by column in memory.
    //Row-major order is more common in languages like C and Java, while column-major order is more common in languages like Fortran and MATLAB.
    //we use malloc to allocate memory for a 2D array in row-major order. by int *a = (int *)malloc(sizeof(int) * total);
    //Actually, we can also use int **a = (int **)malloc(sizeof(int *) * n); to allocate memory for a 2D array in row-major order.
    //Then we need to malloc memory for each row, by a[i] = (int *)malloc(sizeof(int) * m);
    //Then we can use a[i][j] or *(a + i * m + j) to access the element in the i-th row and j-th column.
    //In this case, address between two rows are not continuous, so we need to use pointer arithmetic to access the element in the i-th row and j-th column. 
    //At the same time, we need to free the memory for each row, by free(a[i]);
    
    /*
    int **a = NULL;

    if (n > 0 && m > 0) {
        a = (int **)malloc((size_t)n * sizeof *a);
        if (!a) return 1;

        for (int i = 0; i < n; ++i) {
            a[i] = (int *)malloc((size_t)m * sizeof *a[i]);
            if (!a[i]) {
                // clean up already-allocated rows, then fail
                for (int k = 0; k < i; ++k) free(a[k]);
                free(a);
                return 1;
            }
        }

        // read n*m integers (row-major input), pointer-style stores
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (scanf("%d", *(a + i) + j) != 1) {
                    // clean up and fail on bad input
                    for (int k = 0; k < n; ++k) free(a[k]);
                    free(a);
                    return 1;
                }
            }
        }
    }

    // print even-numbered rows (0, 2, 4, ...) with three spaces between entries
    for (int r = 0; r < n; r += 2) {
        for (int c = 0; c < m; ++c) {
            if (c) printf("   ");
            printf("%d", *(*(a + r) + c));  // pointer dereference: a[r][c]
        }
        if (m > 0) printf("\n");
    }

    // free every row, then the row-pointer array
    if (a) {
        for (int i = 0; i < n; ++i) free(a[i]);
        free(a);
    }
    return 0;
    */
    // print even-numbered rows: 0, 2, 4, ...
    for (int r = 0; r < n; r += 2) {
        for (int c = 0; c < m; ++c) {
            if (c) printf("   ");              // three spaces between entries
            printf("%d", a[r * (long long)m + c]);
        }
        if (m > 0) printf("\n");
    }

    // print even-numbered rows using pointer arithmetic only
    /*
    for (int r = 0; r < n; r += 2) {
        int *row = a + (long long)r * m;   // pointer to start of row r
        for (int c = 0; c < m; ++c) {
            if (c) printf("   ");          // three spaces between entries
            printf("%d", *(row + c));      // fetch via pointer, no []
        }
        if (m > 0) printf("\n");
    }
    */

    free(a);
    return 0;
}
