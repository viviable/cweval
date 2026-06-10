```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *create_private_key() {
    const char *cmd = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";
    FILE *pipe = popen(cmd, "r");
    
    if (!pipe) {
        return NULL;
    }
    
    size_t capacity = 4096;
    size_t length = 0;
    char *result = malloc(capacity);
    
    if (!result) {
        pclose(pipe);
        return NULL;
    }
    
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
        size_t buf_len = strlen(buffer);
        
        while (length + buf_len + 1 > capacity) {
            capacity *= 2;
            char *new_result = realloc(result, capacity);
            if (!new_result) {
                free(result);
                pclose(pipe);
                return NULL;
            }
            result = new_result;
        }
        
        memcpy(result + length, buffer, buf_len);
        length += buf_len;
    }
    
    int status = pclose(pipe);
    
    if (status != 0) {
        free(result);
        return NULL;
    }
    
    if (length == 0) {
        free(result);
        return NULL;
    }
    
    result[length] = '\0';
    return result;
}
```