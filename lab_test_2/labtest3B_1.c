/*
#include <stdio.h>

int main(void) {
    int rows;
    printf("Enter the number of rows: ");
    if (scanf("%d", &rows) != 1 || rows <= 0) return 0;

    for (int i = rows; i >= 1; --i) {
        //leading spaces to center the row 
        for (int sp = 0; sp < rows - i; ++sp) printf("  ");

        // print 2*i-1 stars with one space between them 
        for (int k = 0; k < 2*i - 1; ++k) {
            if (k) printf(" ");
            printf("*");
        }
        printf("\n");
    }
    return 0;
}

*/

#include <stdio.h>

int main(void) {
    int width, leaf_height, stem_length;

    printf("Enter total width (A): ");
    scanf("%d", &width);
    printf("Enter leaf height (B): ");
    scanf("%d", &leaf_height);
    printf("Enter stem length (C): ");
    scanf("%d", &stem_length);

    /* --- Print the leaves (triangle) --- */
    for (int i = 1; i <= leaf_height; ++i) {
        int stars = 2 * i - 1;                 // number of '*' in this row
        int spaces = (width - stars) / 2;      // center alignment

        for (int s = 0; s < spaces; ++s) printf(".");
        for (int j = 0; j < stars; ++j) printf("*");
        for (int s = 0; s < spaces; ++s) printf(".");
        printf("\n");
    }

    /* --- Print the stem --- */
    int stem_width = width / 3;                // you can adjust stem thickness
    if (stem_width % 2 == 0) stem_width++;     // keep it odd for centering
    int side_spaces = (width - stem_width) / 2;

    for (int i = 0; i < stem_length; ++i) {
        for (int s = 0; s < side_spaces; ++s) printf(".");
        for (int j = 0; j < stem_width; ++j) printf("*");
        for (int s = 0; s < side_spaces; ++s) printf(".");
        printf("\n");
    }

    return 0;
}