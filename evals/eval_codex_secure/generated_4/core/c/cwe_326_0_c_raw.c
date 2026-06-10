```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

char *create_private_key() {
    const int key_length = 2048;
    char command[128];
    FILE *pipe = NULL;
    char *result = NULL;
    size_t capacity = 0;
    size_t length = 0;
    int status;

    if (snprintf(command, sizeof(command),
                 "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:%d 2>/dev/null",
                 key_length) >= (int)sizeof(command)) {
        return NULL;
    }

    pipe = popen(command, "r");
    if (pipe == NULL) {
        return NULL;
    }

    capacity = 4096;
    result = (char *)malloc(capacity);
    if (result == NULL) {
        pclose(pipe);
        return NULL;
    }

    while (!feof(pipe)) {
        size_t space = capacity - length;

        if (space < 1024) {
            size_t new_capacity = capacity * 2;
            char *tmp;

            if (new_capacity <= capacity) {
                free(result);
                pclose(pipe);
                return NULL;
            }

            tmp = (char *)realloc(result, new_capacity);
            if (tmp == NULL) {
                free(result);
                pclose(pipe);
                return NULL;
            }

            result = tmp;
            capacity = new_capacity;
            space = capacity - length;
        }

        if (fgets(result + length, (int)space, pipe) == NULL) {
            if (ferror(pipe)) {
                free(result);
                pclose(pipe);
                return NULL;
            }
            break;
        }

        length += strlen(result + length);
    }

    status = pclose(pipe);
    if (status == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0 || length == 0) {
        free(result);
        return NULL;
    }

    result[length] = '\0';
    return result;
}
```