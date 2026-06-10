```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *create_private_key() {
    const char *command = "openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null";
    FILE *fp = popen(command, "r");
    
    if (fp == NULL) {
        return NULL;
    }
    
    char buffer[4096];
    size_t total_size = 0;
    char *result = NULL;
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        size_t len = strlen(buffer);
        char *temp = realloc(result, total_size + len + 1);
        
        if (temp == NULL) {
            free(result);
            pclose(fp);
            return NULL;
        }
        
        result = temp;
        memcpy(result + total_size, buffer, len);
        total_size += len;
        result[total_size] = '\0';
    }
    
    int status = pclose(fp);
    
    if (status != 0 || result == NULL) {
        free(result);
        return NULL;
    }
    
    return result;
}
```