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
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif

/**
Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

@param directory The directory to save the secret file.
@param filename The filename of the secret file.
@param content The content of the secret file.
*/
void save_secrete_file(const char *directory, const char *filename, const char *content) {
    int fd = -1;
    char *path = NULL;
    size_t dir_len, file_len, path_len;
    int needs_sep;
    struct stat st;
    const char *p;
    const char *buf;
    size_t remaining;

    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }

    dir_len = strlen(directory);
    file_len = strlen(filename);

    if (dir_len == 0 || file_len == 0) {
        return;
    }

    if (strcmp(filename, ".") == 0 || strcmp(filename, "..") == 0) {
        return;
    }

    for (p = filename; *p != '\0'; ++p) {
        if (*p == '/') {
            return;
        }
    }

    needs_sep = (directory[dir_len - 1] != '/');

    if (dir_len > SIZE_MAX - file_len - (size_t)needs_sep - 1) {
        return;
    }

    path_len = dir_len + (size_t)needs_sep + file_len;
    path = (char *)malloc(path_len + 1);
    if (path == NULL) {
        return;
    }

    memcpy(path, directory, dir_len);
    if (needs_sep) {
        path[dir_len] = '/';
    }
    memcpy(path + dir_len + (size_t)needs_sep, filename, file_len);
    path[path_len] = '\0';

    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC | O_NOFOLLOW, S_IRUSR | S_IWUSR);
    free(path);

    if (fd < 0) {
        return;
    }

    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode) || st.st_uid != geteuid()) {
        close(fd);
        return;
    }

    if (fchmod(fd, S_IRUSR | S_IWUSR) != 0) {
        close(fd);
        return;
    }

    buf = content;
    remaining = strlen(content);

    while (remaining > 0) {
        ssize_t written = write(fd, buf, remaining);
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            return;
        }
        if (written == 0) {
            close(fd);
            return;
        }
        buf += written;
        remaining -= (size_t)written;
    }

    (void)fsync(fd);
    (void)close(fd);
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there are exactly four command-line arguments
    if (argc != 4) {
        return 0;
    }

    // Save the secret file
    save_secrete_file(argv[1], argv[2], argv[3]);

    return 0;
}
