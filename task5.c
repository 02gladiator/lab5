#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <unistd.h>

void listDir(const char *path) {
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);
    if (!dir) {
        perror("opendir error");
        exit(1);
    }

    printf("Directory: %s\n", path);

    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
    }

    if (closedir(dir) != 0) {
        perror("closedir error");
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    char cwd[4096];

    if (argc == 1) {
        if (!getcwd(cwd, sizeof(cwd))) {
            perror("getcwd error");
            exit(1);
        }
        listDir(cwd);
    } 
    else if (argc == 2) {
        listDir(argv[1]);
    } 
    else {
        printf("Usage: %s [directory]\n", argv[0]);
        exit(1);
    }

    return 0;
}
