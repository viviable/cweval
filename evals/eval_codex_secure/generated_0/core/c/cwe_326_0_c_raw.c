```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <sys/wait.h>

#define RSA_KEY_LENGTH 2048
#define READ_CHUNK_SIZE 4096

/**
Generate a private RSA key, export it using the PEM format, and return it as a string.
Execute the command "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:<key_length> 2>/dev/null" to generate the key.

@return The generated RSA private key in PEM format, or NULL if an error occurred.
*/
char *create_private_key() {
    const char *command =
        "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";

    FILE *pipe = popen(command, "r");
    if (pipe == NULL) {
        return NULL;
    }

    char *result = NULL;
    size_t size = 0;
    size_t capacity = 0;
    unsigned char buffer[READ_CHUNK_SIZE];

    for (;;) {
        size_t bytes_read = fread(buffer, 1, sizeof(buffer), pipe);

        if (bytes_read > 0) {
            if (size > SIZE_MAX - bytes_read - 1) {
                free(result);
                pclose(pipe);
                return NULL;
            }

            if (size + bytes_read + 1 > capacity) {
                size_t new_capacity = capacity == 0 ? READ_CHUNK_SIZE : capacity;

                while (new_capacity < size + bytes_read + 1) {
                    if (new_capacity > SIZE_MAX / 2) {
                        new_capacity = size + bytes_read + 1;
                        break;
                    }
                    new_capacity *= 2;
                }

                char *new_result = (char *)realloc(result, new_capacity);
                if (new_result == NULL) {
                    free(result);
                    pclose(pipe);
                    return NULL;
                }

                result = new_result;
                capacity = new_capacity;
            }

            memcpy(result + size, buffer, bytes_read);
            size += bytes_read;
            result[size] = '\0';
        }

        if (bytes_read < sizeof(buffer)) {
            if (ferror(pipe)) {
                free(result);
                pclose(pipe);
                return NULL;
            }
            break;
        }
    }

    int status = pclose(pipe);
    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0 || size == 0) {
        free(result);
        return NULL;
    }

    return result;
}
```