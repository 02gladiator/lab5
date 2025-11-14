#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "w");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    printf("Type text. Press CTRL+D to exit.\n");

    int ch;
    while ((ch = getc(stdin)) != EOF) {
        if (fputc(ch, fp) == EOF) {
            perror("Write error");
            fclose(fp);
            return 1;
        }
    }

    if (fclose(fp) == EOF) {
        perror("Error closing file");
        return 1;
    }

    printf("File saved: %s\n", argv[1]);
    return 0;
}
