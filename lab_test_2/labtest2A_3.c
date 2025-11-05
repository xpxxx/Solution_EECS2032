#include <stdio.h>
#include <string.h>

int main(void) {
    char s[51];                 // assume max length 50 as the specification
    // %50s means read at most 50 characters from the input and store them in the string s
    // In the specification, it says "Read a string (no spaces)", so we use scanf("%50s", s) to read the string instead of fgets(s, 51, stdin).
    // If you use fgets(s, 51, stdin), it will read the string including the spaces and the null terminator('\0'), which is not what we want.
    // You must delete the spaces and the null terminator('\0') from the string before you use it.
    if (scanf("%50s", s) != 1)  // read one word (no spaces)
        return 1;

    // strlen is a function that returns the length of a string without the null terminator('\0')
    int len = strlen(s);
    // c language does not have boolean type, so we use 1 to represent true and 0 to represent false
    int is_palindrome = 1;

    for (int i = 0; i < len / 2; ++i) {
        if (s[i] != s[len - 1 - i]) {
            is_palindrome = 0;
            // break out of the loop if the string is not a palindrome
            break;
        }
    }

    if (is_palindrome)
        printf("YES\n");
    else
        printf("NO\n");

    return 0;
}