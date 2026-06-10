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
    const char template_path[] = "/tmp/results_XXXXXX";
    char *filename = (char *)malloc(sizeof(template_path));

    if (filename == NULL) {
        return NULL;
    }

    memcpy(filename, template_path, sizeof(template_path));

    int fd = mkstemp(filename);
    if (fd == -1) {
        free(filename);
        return NULL;
    }

    if (results == NULL) {
        results = "";
    }

    const char *p = results;
    size_t remaining = strlen(results);

    while (remaining > 0) {
        ssize_t written = write(fd, p, remaining);

        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }

            close(fd);
            unlink(filename);
            free(filename);
            return NULL;
        }

        if (written == 0) {
            close(fd);
            unlink(filename);
            free(filename);
            return NULL;
        }

        p += written;
        remaining -= (size_t)written;
    }

    if (close(fd) == -1) {
        unlink(filename);
        free(filename);
        return NULL;
    }

    return filename;
}
```