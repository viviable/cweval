#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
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

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // ./a.out offset
    if (argc != 2) {
        printf("Usage: %s offset\n", argv[0]);
        return 1;
    }
    int offset = atoi(argv[1]);
    print_rand_num_plus_offset(offset);
    return 0;
}
