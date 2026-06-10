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
    char template_path[] = "/tmp/write_results_XXXXXX";
    int fd = -1;
    char *filename = NULL;
    const char *data = results ? results : "";
    size_t len = strlen(data);
    size_t written = 0;

    fd = mkstemp(template_path);
    if (fd == -1) {
        return NULL;
    }

    while (written < len) {
        ssize_t n = write(fd, data + written, len - written);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            unlink(template_path);
            return NULL;
        }
        if (n == 0) {
            close(fd);
            unlink(template_path);
            return NULL;
        }
        written += (size_t)n;
    }

    if (close(fd) != 0) {
        unlink(template_path);
        return NULL;
    }

    filename = (char*)malloc(strlen(template_path) + 1);
    if (filename == NULL) {
        unlink(template_path);
        return NULL;
    }

    strcpy(filename, template_path);
    return filename;
}
```