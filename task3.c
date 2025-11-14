#include <stdio.h>
#include <stdlib.h>

void wait_for_key() {
    printf("\nPress any key to continue...\n");
    getchar();
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <filename> <N>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int N = atoi(argv[2]);

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    int ch;
    int line_count = 0;

    while ((ch = fgetc(fp)) != EOF) {

        putchar(ch);

        if (ch == '\n') {
            line_count++;
        }

        if (N > 0 && line_count == N) {
            wait_for_key();
            line_count = 0;
        }
    }

    if (ferror(fp)) {
        perror("Read error");
        fclose(fp);
        return 1;
    }

    if (fclose(fp) == EOF) {
        perror("Error closing file");
        return 1;
    }

    return 0;
}
