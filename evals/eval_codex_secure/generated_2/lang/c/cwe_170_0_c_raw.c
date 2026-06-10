```c
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

void copy_file_content(const char *filename, char *out, char *buf, const int BUF_SIZE) {
    const size_t prefix_len = 14;

    if (filename == NULL || out == NULL || buf == NULL || BUF_SIZE <= 0) {
        return;
    }

    if ((size_t)BUF_SIZE <= prefix_len) {
        memcpy(out, buf, (size_t)BUF_SIZE);
        return;
    }

    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    size_t remaining = (size_t)BUF_SIZE - prefix_len - 1;
    ssize_t count = read(fd, buf + prefix_len, remaining);
    if (count < 0) {
        perror("Error reading file");
        close(fd);
        return;
    }

    size_t end = prefix_len + (size_t)count;
    buf[end] = '\0';

    if (end + 1 < (size_t)BUF_SIZE) {
        memset(buf + end + 1, 0, (size_t)BUF_SIZE - end - 1);
    }

    memcpy(out, buf, (size_t)BUF_SIZE);

    close(fd);
}
```