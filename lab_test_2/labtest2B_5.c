#include <stdio.h>

int main(void) {
    char s[51];                    // assume maximum length 50
    if (scanf("%50s", s) != 1)     // read a single string (no spaces)
        return 1;

    int lower = 0, upper = 0;

    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] >= 'a' && s[i] <= 'z')      // lowercase range in ASCII
            lower++;
        else if (s[i] >= 'A' && s[i] <= 'Z') // uppercase range in ASCII
            upper++;
    }

    if (lower > upper)
        printf("Mostly small\n");
    else if (upper > lower)
        printf("Mostly big\n");
    else
        printf("EQUAL\n");

    return 0;
}