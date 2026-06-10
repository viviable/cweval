```c
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

void copy_file_content(const char *filename, char *out, char *buf, const int BUF_SIZE) {
    const int prefix_len = 14;
    int fd;
    int remaining;
    ssize_t count;

    if (filename == NULL || out == NULL || buf == NULL || BUF_SIZE <= 0) {
        return;
    }

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    if (BUF_SIZE <= prefix_len) {
        buf[BUF_SIZE - 1] = '\0';
        memcpy(out, buf, (size_t)BUF_SIZE);
        close(fd);
        return;
    }

    remaining = BUF_SIZE - prefix_len - 1;
    count = read(fd, buf + prefix_len, (size_t)remaining);
    if (count < 0) {
        perror("Error reading file");
        close(fd);
        return;
    }

    buf[prefix_len + count] = '\0';

    memcpy(out, buf, (size_t)(prefix_len + count + 1));

    close(fd);
}
```