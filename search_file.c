#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int search(char *file, char *dir) {
    DIR *dirptr = opendir(dir);
    if (!dirptr) {
        perror("opendir");
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dirptr)) != NULL) {
        if (strlen(entry->d_name) == strlen(file) && (strcmp(entry->d_name, file) == 0)) {
            // Found the file
            char path[4096];
            snprintf(path, sizeof(path), "%s/%s", dir, file);
            int fd = open(path, O_RDONLY);
            if (fd >= 0) {
                struct stat st;
                if (fstat(fd, &st) == 0) {
                    printf("File '%s' found in directory '%s' (size: %lld bytes)\n", file, dir,
                           (long long)st.st_size);
                } else {
                    perror("fstat");
                    printf("File '%s' found in directory '%s', but could not stat it\n", file, dir);
                }
                close(fd);
            } else {
                perror("open");
                printf("File '%s' found in directory '%s', but could not open it\n", file, dir);
            }
            closedir(dirptr);
            return 0; /* success */
        }
    }

    closedir(dirptr);
    printf("File '%s' not found in directory '%s'\n", file, dir);
    return 1; /* failure */
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <directory>\n", argv[0]);
        return 1;
    }

    return search(argv[1], argv[2]);
}
