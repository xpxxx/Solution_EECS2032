#include <stdio.h>

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 1;
    if (N <= 0) return 0;                 // nothing to judge

    long long a0;                         // first term
    if (scanf("%lld", &a0) != 1) return 1;

    // special case: a single term fits both; choose Arithmetic
    // sequences like 0, 0, 0 are both arithmetic (d=0) and geometric; we print Arithmetic first by design.
	// N = 1 or N = 2: any two terms are arithmetic; geometric needs a0 != 0 (any ratio) or both zero.
    if (N == 1) {                         // a single term fits both; choose Arithmetic
        puts("Arithmetic");
        return 0;
    }

    long long a1;
    if (scanf("%lld", &a1) != 1) return 1;

    int is_arith = 1, is_geom = 1;

    // arithmetic: constant difference
    long long diff = a1 - a0;

    // geometric: handle zero carefully
    // case A: a0 == 0 -> must have all terms zero to be geometric
    // case B: a0 != 0 -> check cross-multiplication: prev * a1 == cur * a0
    long long prev = a1;

    for (int i = 2; i < N; ++i) {
        long long x;
        if (scanf("%lld", &x) != 1) return 1;

        // arithmetic check
        if (is_arith && x - prev != diff) is_arith = 0;

        // geometric check
        if (is_geom) {
            if (a0 == 0) {
                if (x != 0 || a1 != 0) is_geom = 0;   // any nonzero breaks it
            } else {
                // Do not use doubles for ratio equality—rounding will bite you. Cross-multiply with integers instead.
                if (prev * a1 != x * a0) is_geom = 0; // avoids floating error
            }
        }

        prev = x;
    }

    // For N==2:
    // - Arithmetic is always true (any two terms define a difference).
    // - Geometric is true iff (a0!=0 and any ratio) or (a0==0 -> a1 must be 0).
    if (N == 2) {
        if (a0 == 0 && a1 != 0) is_geom = 0;
    } 

    if (is_arith)       puts("Arithmetic");
    else if (is_geom)   puts("Geometric");
    else                puts("NONE");

    return 0;
}