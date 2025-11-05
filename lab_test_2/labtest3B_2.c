#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int n1, n2, n3;
} threeNum;

int main(void) {
    const char *fname = "records.bin";

    /* --- write phase ---------------------------------------------------- */
    FILE *fp = fopen(fname, "wb");
    if (!fp) { perror("fopen write"); return 1; }
    printf("Enter the number of records (N): ");
    int N;
    if (scanf("%d", &N) != 1 || N < 0) {
        fprintf(stderr, "Invalid record count.\n");
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < N; ++i) {
        threeNum rec;
        if (scanf("%d %d %d", &rec.n1, &rec.n2, &rec.n3) != 3) {
            fprintf(stderr, "Invalid record at index %d.\n", i + 1);
            fclose(fp);
            return 1;
        }
        if (fwrite(&rec, sizeof rec, 1, fp) != 1) {
            perror("fwrite");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    /* --- read & display phase (even-numbered records: 2,4,6,...) -------- */
    fp = fopen(fname, "rb");
    if (!fp) { perror("fopen read"); return 1; }

    threeNum rec;
    int idx = 0;  /* human-friendly numbering: first record is #1 */
    while (fread(&rec, sizeof rec, 1, fp) == 1) {
        if ((idx % 2) == 0) {
            printf("%d\n%d\n%d\n", rec.n1, rec.n2, rec.n3);
            /* optional blank line between records:
               putchar('\n'); */
        }
        idx++;
    }

    if (!feof(fp)) {              /* fread failed before EOF -> error */
        perror("fread");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}