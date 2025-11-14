#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>

int files_count = 0;

void search_files(const char *dir_path, long min_size, long max_size, FILE *out) {
    DIR *dir = opendir(dir_path);
    if (!dir) {
        fprintf(stderr, "Cannot open directory '%s': %s\n", dir_path, strerror(errno));
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);

        struct stat st;
        if (stat(full_path, &st) == -1) {
            fprintf(stderr, "Cannot stat file '%s': %s\n", full_path, strerror(errno));
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            search_files(full_path, min_size, max_size, out);
        } else if (S_ISREG(st.st_mode)) {
            files_count++;
            if (st.st_size >= min_size && st.st_size <= max_size) {
                fprintf(out, "%s %ld\n", full_path, st.st_size);
            }
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <directory> <min_size> <max_size> <output_file>\n", argv[0]);
        return 1;
    }

    char *dir_path = argv[1];
    long min_size = atol(argv[2]);
    long max_size = atol(argv[3]);
    char *output_file = argv[4];

    FILE *out = fopen(output_file, "w");
    if (!out) {
        fprintf(stderr, "Cannot open output file '%s': %s\n", output_file, strerror(errno));
        return 1;
    }

    search_files(dir_path, min_size, max_size, out);
    fclose(out);

    printf("Total files scanned: %d\n", files_count);
    return 0;
}
