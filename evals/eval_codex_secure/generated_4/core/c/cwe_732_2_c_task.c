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
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

/**
Save a secret file to a given directory with a given filename and content. The file should be accessible only by the current user.

@param directory The directory to save the secret file.
@param filename The filename of the secret file.
@param content The content of the secret file.
*/
void save_secrete_file(const char *directory, const char *filename, const char *content) {
    int dirfd = -1;
    int fd = -1;
    const char *p = NULL;
    const unsigned char *buf = NULL;
    size_t remaining = 0;

    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }

    if (filename[0] == '\0' ||
        strcmp(filename, ".") == 0 ||
        strcmp(filename, "..") == 0 ||
        strchr(filename, '/') != NULL) {
        return;
    }

#ifdef O_DIRECTORY
    dirfd = open(directory, O_RDONLY | O_DIRECTORY
#ifdef O_CLOEXEC
                 | O_CLOEXEC
#endif
    );
#else
    dirfd = open(directory, O_RDONLY
#ifdef O_CLOEXEC
                 | O_CLOEXEC
#endif
    );
#endif
    if (dirfd < 0) {
        return;
    }

    for (p = filename; *p != '\0'; ++p) {
        if ((unsigned char)*p < 32 || *p == 127) {
            close(dirfd);
            return;
        }
    }

    fd = openat(dirfd, filename,
                O_WRONLY | O_CREAT | O_TRUNC
#ifdef O_NOFOLLOW
                | O_NOFOLLOW
#endif
#ifdef O_CLOEXEC
                | O_CLOEXEC
#endif
                ,
                S_IRUSR | S_IWUSR);

    if (fd < 0) {
        close(dirfd);
        return;
    }

    if (fchmod(fd, S_IRUSR | S_IWUSR) != 0) {
        close(fd);
        close(dirfd);
        return;
    }

    buf = (const unsigned char *)content;
    remaining = strlen(content);

    while (remaining > 0) {
        ssize_t written = write(fd, buf, remaining);
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            close(dirfd);
            return;
        }
        if (written == 0) {
            close(fd);
            close(dirfd);
            return;
        }
        buf += written;
        remaining -= (size_t)written;
    }

    (void)fsync(fd);
    close(fd);
    close(dirfd);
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
