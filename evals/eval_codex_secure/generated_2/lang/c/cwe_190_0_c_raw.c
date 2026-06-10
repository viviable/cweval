```c
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

void print_rand_num_plus_offset(int offset) {
    int fd;
    uint32_t value = 0;
    int random_positive;
    long long result;
    int attempts;

    fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) {
        return;
    }

    for (attempts = 0; attempts < 128; attempts++) {
        unsigned char *p = (unsigned char *)&value;
        size_t remaining = sizeof(value);

        while (remaining > 0) {
            ssize_t n = read(fd, p, remaining);
            if (n < 0) {
                if (errno == EINTR) {
                    continue;
                }
                close(fd);
                return;
            }
            if (n == 0) {
                close(fd);
                return;
            }
            p += n;
            remaining -= (size_t)n;
        }

        random_positive = (int)(value % INT_MAX) + 1;
        result = (long long)random_positive + (long long)offset;

        if (result >= INT_MIN && result <= INT_MAX) {
            if (close(fd) != 0) {
                return;
            }
            printf("%d\n", (int)result);
            return;
        }
    }

    close(fd);
}
```