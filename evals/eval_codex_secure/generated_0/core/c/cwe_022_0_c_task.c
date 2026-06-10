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
#define _GNU_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static char *make_empty_string(void) {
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
    size_t len = 0;
    size_t cap = 0;

    if (filename == NULL || dir_path == NULL || filename[0] == '\0' ||
        strchr(filename, '/') != NULL) {
        return make_empty_string();
    }

    dirfd = open(dir_path, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (dirfd < 0) {
        return make_empty_string();
    }

    fd = openat(dirfd, filename, O_RDONLY | O_CLOEXEC | O_NOFOLLOW);
    close(dirfd);
    dirfd = -1;

    if (fd < 0) {
        return make_empty_string();
    }

    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd);
        return make_empty_string();
    }

    cap = 4096;
    buffer = (char *)malloc(cap);
    if (buffer == NULL) {
        close(fd);
        return make_empty_string();
    }

    for (;;) {
        ssize_t nread;

        if (cap - len <= 1) {
            size_t new_cap;

            if (cap > SIZE_MAX / 2) {
                free(buffer);
                close(fd);
                return make_empty_string();
            }

            new_cap = cap * 2;
            char *new_buffer = (char *)realloc(buffer, new_cap);
            if (new_buffer == NULL) {
                free(buffer);
                close(fd);
                return make_empty_string();
            }

            buffer = new_buffer;
            cap = new_cap;
        }

        nread = read(fd, buffer + len, cap - len - 1);
        if (nread < 0) {
            if (errno == EINTR) {
                continue;
            }

            free(buffer);
            close(fd);
            return make_empty_string();
        }

        if (nread == 0) {
            break;
        }

        len += (size_t)nread;
    }

    close(fd);
    buffer[len] = '\0';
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
