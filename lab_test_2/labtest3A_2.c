#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int n1, n2, n3;
} threeNum;

int main(void) {
    // constant char pointer: the string is stored in the read-only section of the program, so it is safe to use.
    const char *fname = "records.bin";
    // fopen(const char *filename, const char *mode) : open a file and return a pointer to the file stream.
    // "wb" : write binary mode.
    FILE *fp = fopen(fname, "wb");
    if (!fp) { perror("fopen write"); return 1; }

    // ---- Input phase: read triples until EOF and write them as binary records
    // Input is assumed like:
    // 3 5 4
    // 2 1 7
    // 8 3 6
    // (whitespace/newlines don't matter for scanf)

    // always jump to for loop
    for (;;) {
        threeNum rec;
        // use doc to fetch the value in structure rec.n1, n2, n3
        if (scanf("%d", &rec.n1) != 1) break;
        if (scanf("%d", &rec.n2) != 1) break;
        if (scanf("%d", &rec.n3) != 1) break;
        // you can also use int r = scanf("%d %d %d", &rec.n1, &rec.n2, &rec.n3) instead of three scanf statements.
        // check the return value of scanf to see if the input is valid. if (r != 3) break;
        
        // &rec — pointer to the data buffer
        // sizeof rec — size (in bytes) of one element
        // 1 — count (number of elements) to write
        // fp — pointer to the file stream
        // Returns the number of elements successfully written (here, 0 or 1)
        // perror() prints a human-readable error message to the standard error stream
        if (fwrite(&rec, sizeof rec, 1, fp) != 1) {
            perror("fwrite");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    // ---- Reading phase: open for reading, determine number of records
    fp = fopen(fname, "rb");
    if (!fp) { perror("fopen read"); return 1; }

    // int fseek(FILE *stream, long offset, int origin);
    // SEEK_END: set the position to the end of the file
    // SEEK_SET: set the position to the beginning of the file
    // SEEK_CUR: set the position to the current position
    // ftell(fp) returns the number of bytes from the beginning of the file to the current position
    if (fseek(fp, 0, SEEK_END) != 0) { perror("fseek end"); fclose(fp); return 1; }
    long bytes = ftell(fp);
    if (bytes < 0) { perror("ftell"); fclose(fp); return 1; }
    long count = bytes / (long)sizeof(threeNum);

    // ---- Print in reverse order (last to first)
    // Format: each number on its own line, and a blank line between records
    for (long i = count - 1; i >= 0; --i) {
        threeNum rec;
        if (fseek(fp, i * (long)sizeof(threeNum), SEEK_SET) != 0) {
            perror("fseek rec"); fclose(fp); return 1;
        }
        if (fread(&rec, sizeof rec, 1, fp) != 1) {
            perror("fread"); fclose(fp); return 1;
        }
        printf("%d\n%d\n%d\n", rec.n1, rec.n2, rec.n3);
        if (i > 0) putchar('\n');          // blank line between records
    }

    fclose(fp);
    return 0;
}

/*
#include <stdio.h>
#include <ctype.h>   // isspace()

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");   // binary mode counts all bytes (incl. \n, \r)
    if (!fp) {
        perror("fopen");
        return 1;
    }

    long long characters = 0;
    long long words = 0;
    int in_word = 0;
    int ch;

    while ((ch = fgetc(fp)) != EOF) {
        characters++;

        if (isspace((unsigned char)ch)) {
            in_word = 0;                    // we’re between words
        } else {
            if (!in_word) {                 // just entered a word
                words++;
                in_word = 1;
            }
        }
        //if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        //    in_word = 0;          // end of a word
        //} else {
        //    if (!in_word) {       // start of a new word
        //        words++;
        //        in_word = 1;
        //    }
        //}
    }

    fclose(fp);

    printf("Words = %lld\n", words);
    printf("Characters = %lld\n", characters);
    return 0;
}


*/