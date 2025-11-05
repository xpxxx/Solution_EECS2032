#include <stdio.h>
#include <string.h>

int main(void) {
    char s1[51], s2[51];
    if (scanf("%50s %50s", s1, s2) != 2) return 1;

    int mark[256] = {0};   // ASCII table markers (0–255)

    // mark all characters that appear in s2
    // why unsigned char: (unsigned char)'A'-65 but (unsigned char)0xE9-233 may be negative in some systems.
    // negative values will cause undefined behavior when used as array indexes.
    for (int i = 0; s2[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)s2[i];
        mark[c] = 1;
    }

    // filter s1: print only chars not marked
    for (int i = 0; s1[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)s1[i];
        if (!mark[c])
            putchar(c);
    }
    putchar('\n');
    return 0;
}