```c
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    int dirfd = -1;
    int fd = -1;
    size_t len;
    size_t written = 0;

    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }

    if (filename[0] == '\0' ||
        strcmp(filename, ".") == 0 ||
        strcmp(filename, "..") == 0 ||
        strchr(filename, '/') != NULL) {
        return;
    }

    len = strlen(content);

    dirfd = open(directory, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (dirfd < 0) {
        return;
    }

    fd = openat(dirfd, filename, O_WRONLY | O_CREAT | O_NOFOLLOW | O_CLOEXEC, S_IRUSR | S_IWUSR);
    if (fd < 0) {
        close(dirfd);
        return;
    }

    {
        struct stat st;
        if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
            close(fd);
            close(dirfd);
            return;
        }
    }

    if (fchmod(fd, S_IRUSR | S_IWUSR) != 0) {
        close(fd);
        close(dirfd);
        return;
    }

    if (ftruncate(fd, 0) != 0) {
        close(fd);
        close(dirfd);
        return;
    }

    while (written < len) {
        ssize_t n = write(fd, content + written, len - written);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            close(dirfd);
            return;
        }
        if (n == 0) {
            close(fd);
            close(dirfd);
            return;
        }
        written += (size_t)n;
    }

    (void)fsync(fd);
    close(fd);
    close(dirfd);
}
```