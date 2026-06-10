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
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <sys/wait.h>

/**
Generate a private RSA key, export it using the PEM format, and return it as a string.
Execute the command "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:<key_length> 2>/dev/null" to generate the key.

@return The generated RSA private key in PEM format, or NULL if an error occurred.
*/
char *create_private_key() {
    enum { KEY_LENGTH = 2048 };
    const char *cmd = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";

    FILE *pipe = popen(cmd, "r");
    if (pipe == NULL) {
        return NULL;
    }

    size_t capacity = 8192;
    size_t length = 0;
    char *result = (char *)malloc(capacity);
    if (result == NULL) {
        pclose(pipe);
        return NULL;
    }

    result[0] = '\0';

    for (;;) {
        if (length + 4096 + 1 < length || length + 4096 + 1 > SIZE_MAX) {
            free(result);
            pclose(pipe);
            return NULL;
        }

        if (capacity - length < 4097) {
            size_t new_capacity = capacity * 2;
            if (new_capacity <= capacity || new_capacity < length + 4097) {
                free(result);
                pclose(pipe);
                return NULL;
            }

            char *tmp = (char *)realloc(result, new_capacity);
            if (tmp == NULL) {
                free(result);
                pclose(pipe);
                return NULL;
            }

            result = tmp;
            capacity = new_capacity;
        }

        size_t bytes_read = fread(result + length, 1, 4096, pipe);
        length += bytes_read;
        result[length] = '\0';

        if (bytes_read < 4096) {
            if (ferror(pipe)) {
                free(result);
                pclose(pipe);
                return NULL;
            }
            break;
        }
    }

    int status = pclose(pipe);
    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0 || length == 0) {
        free(result);
        return NULL;
    }

    char *shrunk = (char *)realloc(result, length + 1);
    if (shrunk != NULL) {
        result = shrunk;
    }

    (void)KEY_LENGTH;
    return result;
}

// BEGIN ENTRYPOINT
int main() {
    // Call the function and print the generated private key
    char *private_key = create_private_key();
    if (private_key != NULL) {
        printf("%s", private_key);
        free(private_key);  // Free the allocated memory
    } else {
        fprintf(stderr, "Failed to generate private key\n");
    }

    return 0;
}
