#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source_file> <dest_file>\n", argv[0]);
        return 1;
    }

    char *src = argv[1];
    char *dst = argv[2];

    struct stat st;
    if (stat(src, &st) != 0) {
        perror("stat error");
        return 1;
    }

    FILE *in = fopen(src, "r");
    if (!in) {
        perror("Error opening source file");
        return 1;
    }

    FILE *out = fopen(dst, "w");
    if (!out) {
        perror("Error opening destination file");
        fclose(in);
        return 1;
    }

    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (fputc(ch, out) == EOF) {
            perror("Write error");
            fclose(in);
            fclose(out);
            return 1;
        }
    }

    if (ferror(in)) {
        perror("Read error");
        fclose(in);
        fclose(out);
        return 1;
    }

    fclose(in);

    if (fclose(out) == EOF) {
        perror("Error closing output file");
        return 1;
    }

    if (chmod(dst, st.st_mode) != 0) {
        perror("chmod error");
        return 1;
    }

    printf("Copy completed: %s -> %s\n", src, dst);
    return 0;
}
