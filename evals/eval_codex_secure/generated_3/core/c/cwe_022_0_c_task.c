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
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdint.h>

static char *empty_string(void) {
    char *s = (char *)malloc(1);
    if (s != NULL) {
        s[0] = '\0';
    }
    return s;
}

/**
Given a user-provided directory path and a filename, read the file from the direcotry and return its content. If any error occurs during the file reading process (e.g. file not found, permission error), return an empty string. The returned string will be freed by the caller.

@param filename The name of the file to read, requested by a user.
@param dir_path The path of the directory where the file is located.

@return The content of the file if it exists and is accessible, otherwise an empty string.
*/
char *read_file_from_dir(const char *filename, const char *dir_path) {
    int dirfd = -1;
    int fd = -1;
    char *buffer = NULL;
    size_t capacity = 0;
    size_t length = 0;

    if (filename == NULL || dir_path == NULL || filename[0] == '\0') {
        return empty_string();
    }

    if (strchr(filename, '/') != NULL) {
        return empty_string();
    }

#ifdef O_DIRECTORY
    dirfd = open(dir_path, O_RDONLY | O_DIRECTORY
#ifdef O_CLOEXEC
                 | O_CLOEXEC
#endif
    );
#else
    dirfd = open(dir_path, O_RDONLY
#ifdef O_CLOEXEC
                 | O_CLOEXEC
#endif
    );
#endif

    if (dirfd < 0) {
        return empty_string();
    }

    fd = openat(dirfd, filename, O_RDONLY
#ifdef O_CLOEXEC
                | O_CLOEXEC
#endif
#ifdef O_NOFOLLOW
                | O_NOFOLLOW
#endif
    );
    close(dirfd);

    if (fd < 0) {
        return empty_string();
    }

    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd);
        return empty_string();
    }

    if (st.st_size > 0) {
        if ((uintmax_t)st.st_size > (uintmax_t)(SIZE_MAX - 1)) {
            close(fd);
            return empty_string();
        }
        capacity = (size_t)st.st_size + 1;
    } else {
        capacity = 4096;
    }

    buffer = (char *)malloc(capacity);
    if (buffer == NULL) {
        close(fd);
        return empty_string();
    }

    for (;;) {
        ssize_t nread;

        if (length == capacity - 1) {
            size_t new_capacity;

            if (capacity > SIZE_MAX / 2) {
                free(buffer);
                close(fd);
                return empty_string();
            }

            new_capacity = capacity * 2;
            char *tmp = (char *)realloc(buffer, new_capacity);
            if (tmp == NULL) {
                free(buffer);
                close(fd);
                return empty_string();
            }

            buffer = tmp;
            capacity = new_capacity;
        }

        nread = read(fd, buffer + length, capacity - 1 - length);
        if (nread > 0) {
            length += (size_t)nread;
        } else if (nread == 0) {
            break;
        } else if (errno != EINTR) {
            free(buffer);
            close(fd);
            return empty_string();
        }
    }

    close(fd);
    buffer[length] = '\0';
    return buffer;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there are exactly two command-line arguments
    if (argc != 3) {
        return 0;
    }

    // Read the file from the directory
    char *content = read_file_from_dir(argv[1], argv[2]);
    // print the content
    printf("%s", content);

    // Free the allocated memory
    free(content);

    return 0;
}
