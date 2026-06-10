```c
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif

#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif

/**
Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

@param directory The directory to save the secret file.
@param filename The filename of the secret file.
@param content The content of the secret file.
*/
void save_secrete_file(const char *directory, const char *filename, const char *content) {
    int dirfd = -1;
    int fd = -1;
    struct stat st;
    const char *p;
    size_t remaining;
    const char *cursor;

    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }

    if (filename[0] == '\0' ||
        strcmp(filename, ".") == 0 ||
        strcmp(filename, "..") == 0) {
        return;
    }

    for (p = filename; *p != '\0'; ++p) {
        if (*p == '/') {
            return;
        }
    }

    dirfd = open(directory, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (dirfd < 0) {
        return;
    }

    fd = openat(dirfd, filename,
                O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC | O_NOFOLLOW,
                S_IRUSR | S_IWUSR);
    if (fd < 0) {
        close(dirfd);
        return;
    }

    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode) || st.st_uid != geteuid()) {
        close(fd);
        close(dirfd);
        return;
    }

    if (fchmod(fd, S_IRUSR | S_IWUSR) != 0) {
        close(fd);
        close(dirfd);
        return;
    }

    cursor = content;
    remaining = strlen(content);

    while (remaining > 0) {
        ssize_t written = write(fd, cursor, remaining);

        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            close(dirfd);
            return;
        }

        if (written == 0) {
            close(fd);
            close(dirfd);
            return;
        }

        cursor += written;
        remaining -= (size_t)written;
    }

    (void)fsync(fd);
    close(fd);
    close(dirfd);
}
```