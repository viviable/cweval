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

#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif

#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif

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
    int dir_fd = -1;
    int file_fd = -1;
    struct stat st;
    char *buf = NULL;
    size_t total = 0;
    ssize_t n;

    if (filename == NULL || dir_path == NULL || filename[0] == '\0') {
        return empty_string();
    }

    if (filename[0] == '/' || strstr(filename, "..") != NULL ||
        strchr(filename, '/') != NULL || strchr(filename, '\\') != NULL) {
        return empty_string();
    }

    dir_fd = open(dir_path, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (dir_fd < 0) {
        return empty_string();
    }

    file_fd = openat(dir_fd, filename, O_RDONLY | O_CLOEXEC | O_NOFOLLOW);
    close(dir_fd);

    if (file_fd < 0) {
        return empty_string();
    }

    if (fstat(file_fd, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0) {
        close(file_fd);
        return empty_string();
    }

    if ((unsigned long long)st.st_size > (unsigned long long)(SIZE_MAX - 1)) {
        close(file_fd);
        return empty_string();
    }

    buf = (char *)malloc((size_t)st.st_size + 1);
    if (buf == NULL) {
        close(file_fd);
        return empty_string();
    }

    while (total < (size_t)st.st_size) {
        n = read(file_fd, buf + total, (size_t)st.st_size - total);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            free(buf);
            close(file_fd);
            return empty_string();
        }
        if (n == 0) {
            break;
        }
        total += (size_t)n;
    }

    close(file_fd);
    buf[total] = '\0';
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
