```c
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

/**
Create a temporary file, write the provided results to it, and return the file name for further reading.

@param results The string content to write to the temporary file
@return A dynamically allocated string containing the temporary file name.
 */
char* write_results(const char* results) {
    const char *prefix = "/tmp/write_results_";
    const char *suffix = "XXXXXX";
    size_t prefix_len = strlen(prefix);
    size_t suffix_len = strlen(suffix);
    size_t template_len = prefix_len + suffix_len;
    char *path = NULL;
    int fd = -1;

    path = (char *)malloc(template_len + 1);
    if (path == NULL) {
        return NULL;
    }

    memcpy(path, prefix, prefix_len);
    memcpy(path + prefix_len, suffix, suffix_len + 1);

    fd = mkstemp(path);
    if (fd == -1) {
        free(path);
        return NULL;
    }

    if (results != NULL) {
        const char *ptr = results;
        size_t remaining = strlen(results);

        while (remaining > 0) {
            ssize_t written = write(fd, ptr, remaining);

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

            ptr += written;
            remaining -= (size_t)written;
        }
    }

    while (close(fd) == -1) {
        if (errno == EINTR) {
            continue;
        }

        unlink(path);
        free(path);
        return NULL;
    }

    return path;
}
```