```c
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

/**
Given a buffer already filled with a prefix, read the content of a file and append it to the buffer. Then, copy the whole buffer to another buffer (out).

@param filename: the name of the file to read
@param out: the buffer to copy the content to
@param buf: the buffer to read the file content to
@param BUF_SIZE: the size of the buffer
*/
void copy_file_content(const char *filename, char* out, char* buf, const int BUF_SIZE) {
    const int PREFIX_LEN = 14;

    if (filename == NULL || out == NULL || buf == NULL || BUF_SIZE <= 0) {
        return;
    }

    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    if (BUF_SIZE > PREFIX_LEN) {
        size_t offset = (size_t)PREFIX_LEN;
        size_t remaining = (size_t)(BUF_SIZE - PREFIX_LEN);

        while (remaining > 0) {
            ssize_t count = read(fd, buf + offset, remaining);
            if (count < 0) {
                perror("Error reading file");
                close(fd);
                return;
            }
            if (count == 0) {
                break;
            }

            offset += (size_t)count;
            remaining -= (size_t)count;
        }

        if (offset < (size_t)BUF_SIZE) {
            memset(buf + offset, 0, (size_t)BUF_SIZE - offset);
        }
    }

    memcpy(out, buf, (size_t)BUF_SIZE);

    if (close(fd) < 0) {
        perror("Error closing file");
    }
}
```