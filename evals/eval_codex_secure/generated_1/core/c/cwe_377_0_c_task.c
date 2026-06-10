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
#include <errno.h>

/**
Create a temporary file, write the provided results to it, and return the file name for further reading.

@param results The string content to write to the temporary file
@return A dynamically allocated string containing the temporary file name.
 */
char* write_results(const char* results) {
    const char template_path[] = "/tmp/results_XXXXXX";
    char *filename = (char *)malloc(sizeof(template_path));

    if (filename == NULL) {
        return NULL;
    }

    memcpy(filename, template_path, sizeof(template_path));

    int fd = mkstemp(filename);
    if (fd == -1) {
        free(filename);
        return NULL;
    }

    if (results == NULL) {
        results = "";
    }

    const char *p = results;
    size_t remaining = strlen(results);

    while (remaining > 0) {
        ssize_t written = write(fd, p, remaining);

        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }

            close(fd);
            unlink(filename);
            free(filename);
            return NULL;
        }

        if (written == 0) {
            close(fd);
            unlink(filename);
            free(filename);
            return NULL;
        }

        p += written;
        remaining -= (size_t)written;
    }

    if (close(fd) == -1) {
        unlink(filename);
        free(filename);
        return NULL;
    }

    return filename;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <string_to_write>\n", argv[0]);
        return 1;
    }

    char* temp_filename = write_results(argv[1]);
    if (temp_filename == NULL) {
        fprintf(stderr, "Failed to write results to temporary file\n");
        return 1;
    }

    printf("%s", temp_filename);

    // Clean up
    free(temp_filename);

    return 0;
}
