#include <stdio.h>

int main(void) {
    int rows;
    if (scanf("%d", &rows) != 1) return 1;

    if (rows < 1) return 0;                 // nothing to print
    if (rows > 26) rows = 26;               // cap at 'Z'

    for (int i = 0; i < rows; ++i) {
        char ch = 'A' + i;                  // A, B, C, ...
        for (int j = 0; j <= i; ++j) {
            if (j) putchar(' ');            // space between letters
            putchar(ch);
        }
        putchar('\n');
    }
    return 0;
}

/*
#include <stdio.h>

int main(void) {
    int rows;
    if (scanf("%d", &rows) != 1) return 1;
    if (rows <= 0) return 0;

    for (int i = rows; i >= 1; --i) {      // line length shrinks: rows, rows-1, ..., 1
        for (int j = 1; j <= i; ++j) {
            if (j > 1) putchar(' ');       // one space between numbers
            printf("%d", j);
        }
        putchar('\n');
    }
    return 0;
}
*/