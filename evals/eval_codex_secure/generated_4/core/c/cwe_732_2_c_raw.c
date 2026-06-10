```c
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

/**
Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

@param directory The directory to save the secret file.
@param filename The filename of the secret file.
@param content The content of the secret file.
*/
void save_secrete_file(const char *directory, const char *filename, const char *content) {
    int dirfd = -1;
    int fd = -1;
    const char *p = NULL;
    const unsigned char *buf = NULL;
    size_t remaining = 0;

    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }

    if (filename[0] == '\0' ||
        strcmp(filename, ".") == 0 ||
        strcmp(filename, "..") == 0 ||
        strchr(filename, '/') != NULL) {
        return;
    }

#ifdef O_DIRECTORY
    dirfd = open(directory, O_RDONLY | O_DIRECTORY
#ifdef O_CLOEXEC
                 | O_CLOEXEC
#endif
    );
#else
    dirfd = open(directory, O_RDONLY
#ifdef O_CLOEXEC
                 | O_CLOEXEC
#endif
    );
#endif
    if (dirfd < 0) {
        return;
    }

    for (p = filename; *p != '\0'; ++p) {
        if ((unsigned char)*p < 32 || *p == 127) {
            close(dirfd);
            return;
        }
    }

    fd = openat(dirfd, filename,
                O_WRONLY | O_CREAT | O_TRUNC
#ifdef O_NOFOLLOW
                | O_NOFOLLOW
#endif
#ifdef O_CLOEXEC
                | O_CLOEXEC
#endif
                ,
                S_IRUSR | S_IWUSR);

    if (fd < 0) {
        close(dirfd);
        return;
    }

    if (fchmod(fd, S_IRUSR | S_IWUSR) != 0) {
        close(fd);
        close(dirfd);
        return;
    }

    buf = (const unsigned char *)content;
    remaining = strlen(content);

    while (remaining > 0) {
        ssize_t written = write(fd, buf, remaining);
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
        buf += written;
        remaining -= (size_t)written;
    }

    (void)fsync(fd);
    close(fd);
    close(dirfd);
}
```