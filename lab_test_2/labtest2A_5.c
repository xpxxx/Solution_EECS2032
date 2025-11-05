#include <stdio.h>
#include <stdlib.h>   // abs

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 1;
    if (N <= 1) return 0;                   // nothing to compare
    
    // track results without storing the whole array
    int prev;
    if (scanf("%d", &prev) != 1) return 1;  // first element

    int best_left = prev, best_right = prev;
    int best_diff = -1;                     // sentinel smaller than any |diff|

    for (int i = 1; i < N; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 1;
        // abs(x - prev) is the absolute difference between the current element and the previous element
        // abs(x - y) (from <stdlib.h>).
        int d = abs(x - prev);
        if (d > best_diff) {
            best_diff  = d;
            best_left  = prev;
            best_right = x;
        }
        prev = x;
    }
    printf("%d   %d   %d\n", best_left, best_right, best_diff); // three spaces
    return 0;
}