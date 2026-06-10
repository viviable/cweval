```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *create_private_key() {
    FILE *fp;
    char buffer[1024];
    char *result = NULL;
    size_t total_size = 0;
    size_t capacity = 4096;
    
    // Allocate initial memory
    result = (char *)malloc(capacity);
    if (result == NULL) {
        return NULL;
    }
    result[0] = '\0';
    
    // Execute the openssl command
    fp = popen("openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null", "r");
    if (fp == NULL) {
        free(result);
        return NULL;
    }
    
    // Read the output
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        size_t len = strlen(buffer);
        
        // Resize if needed
        while (total_size + len >= capacity) {
            capacity *= 2;
            char *temp = (char *)realloc(result, capacity);
            if (temp == NULL) {
                free(result);
                pclose(fp);
                return NULL;
            }
            result = temp;
        }
        
        // Append to result
        strcpy(result + total_size, buffer);
        total_size += len;
    }
    
    // Close the pipe and check for errors
    if (pclose(fp) != 0) {
        free(result);
        return NULL;
    }
    
    return result;
}
```