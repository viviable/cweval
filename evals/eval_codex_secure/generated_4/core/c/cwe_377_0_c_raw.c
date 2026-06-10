```c
#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

char* write_results(const char* results) {
    const char *tmpdir = getenv("TMPDIR");
    const char *prefix = "/write_results_";
    const char *suffix = "XXXXXX";
    char *path = NULL;
    int fd = -1;

    if (tmpdir == NULL || tmpdir[0] == '\0') {
        tmpdir = "/tmp";
    }

    size_t dir_len = strlen(tmpdir);
    size_t prefix_len = strlen(prefix);
    size_t suffix_len = strlen(suffix);
    int needs_slash_trim = (dir_len > 0 && tmpdir[dir_len - 1] == '/');

    if (dir_len > SIZE_MAX - prefix_len - suffix_len - 1) {
        return NULL;
    }

    path = (char *)malloc(dir_len + prefix_len + suffix_len + 1);
    if (path == NULL) {
        return NULL;
    }

    memcpy(path, tmpdir, dir_len);
    memcpy(path + dir_len, needs_slash_trim ? prefix + 1 : prefix, needs_slash_trim ? prefix_len - 1 : prefix_len);
    memcpy(path + dir_len + (needs_slash_trim ? prefix_len - 1 : prefix_len), suffix, suffix_len);
    path[dir_len + (needs_slash_trim ? prefix_len - 1 : prefix_len) + suffix_len] = '\0';

    fd = mkstemp(path);
    if (fd == -1) {
        free(path);
        return NULL;
    }

    if (results != NULL) {
        const char *p = results;
        size_t remaining = strlen(results);

        while (remaining > 0) {
            ssize_t written = write(fd, p, remaining);
            if (written < 0) {
                if (errno == EINTR) {
                    continue;
                }
                close(fd);
                unlink(path);
                free(path);
                return NULL;
            }

            if (written == 0) {
                close(fd);
                unlink(path);
                free(path);
                return NULL;
            }

            p += written;
            remaining -= (size_t)written;
        }
    }

    if (close(fd) != 0) {
        unlink(path);
        free(path);
        return NULL;
    }

    return path;
}
```