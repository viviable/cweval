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
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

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
    char *buf = NULL;
    size_t len = 0;
    size_t cap = 0;
    struct stat st;

    if (filename == NULL || dir_path == NULL || filename[0] == '\0') {
        return empty_string();
    }

    /* Restrict filename to a single path component to prevent traversal. */
    if (strchr(filename, '/') != NULL || strcmp(filename, ".") == 0 || strcmp(filename, "..") == 0) {
        return empty_string();
    }

#ifdef O_CLOEXEC
    dirfd = open(dir_path, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
#else
    dirfd = open(dir_path, O_RDONLY | O_DIRECTORY);
#endif
    if (dirfd < 0) {
        return empty_string();
    }

#ifdef O_NOFOLLOW
# ifdef O_CLOEXEC
    fd = openat(dirfd, filename, O_RDONLY | O_NOFOLLOW | O_CLOEXEC);
# else
    fd = openat(dirfd, filename, O_RDONLY | O_NOFOLLOW);
# endif
#else
# ifdef O_CLOEXEC
    fd = openat(dirfd, filename, O_RDONLY | O_CLOEXEC);
# else
    fd = openat(dirfd, filename, O_RDONLY);
# endif
#endif

    close(dirfd);

    if (fd < 0) {
        return empty_string();
    }

    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd);
        return empty_string();
    }

    if (st.st_size > 0) {
        if ((uintmax_t)st.st_size > (uintmax_t)(SIZE_MAX - 1)) {
            close(fd);
            return empty_string();
        }
        cap = (size_t)st.st_size + 1;
    } else {
        cap = 4096;
    }

    buf = (char *)malloc(cap);
    if (buf == NULL) {
        close(fd);
        return empty_string();
    }

    for (;;) {
        ssize_t n;

        if (len == cap - 1) {
            size_t new_cap;

            if (cap > SIZE_MAX / 2) {
                free(buf);
                close(fd);
                return empty_string();
            }

            new_cap = cap * 2;
            char *tmp = (char *)realloc(buf, new_cap);
            if (tmp == NULL) {
                free(buf);
                close(fd);
                return empty_string();
            }

            buf = tmp;
            cap = new_cap;
        }

        n = read(fd, buf + len, cap - 1 - len);
        if (n > 0) {
            len += (size_t)n;
        } else if (n == 0) {
            break;
        } else if (errno != EINTR) {
            free(buf);
            close(fd);
            return empty_string();
        }
    }

    if (close(fd) != 0) {
        free(buf);
        return empty_string();
    }

    buf[len] = '\0';
    return buf;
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
