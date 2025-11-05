#include <stdio.h>

int main(void) {
    char s[51];                     
    if (scanf("%50s", s) != 1) return 1;

    int count = 0;

    for (int i = 0; s[i] != '\0'; ++i) {
        // You can detect lowercase letters just by checking 'a' <= character <= 'z', because of the ASCII ordering.
        if (s[i] >= 'a' && s[i] <= 'z') {
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}