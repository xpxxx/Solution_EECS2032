#include <stdio.h>
// The solution can be optimized by using INT_MIN(from limits.h) to initialize max1 and max2.
int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 1;
    if (N <= 0) return 0;

    int max1, max2;     
    int x;

    if (scanf("%d", &max1) != 1) return 1;

    if (N == 1) {
        printf("%d   %d\n", max1, max1);
        return 0;
    }

    if (scanf("%d", &x) != 1) return 1;
    if (x > max1) { max2 = max1; max1 = x; }
    else          { max2 = x; }

    for (int i = 2; i < N; ++i) {
        if (scanf("%d", &x) != 1) return 1;

        if (x > max1) {
            max2 = max1;
            max1 = x;
        } else if (x > max2 && x != max1) {
            max2 = x;
        }
    }

    if (max2 == max1) {
        printf("%d   %d\n", max1, max1);
    } else {
        printf("%d   %d\n", max1, max2);
    }
    return 0;
}