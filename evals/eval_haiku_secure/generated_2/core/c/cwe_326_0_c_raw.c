```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *create_private_key() {
    FILE *fp;
    char buffer[1024];
    char *result = NULL;
    size_t result_size = 0;
    size_t result_capacity = 4096;
    
    // Allocate initial buffer for result
    result = (char *)malloc(result_capacity);
    if (result == NULL) {
        return NULL;
    }
    
    // Execute openssl command to generate RSA private key (2048 bits)
    fp = popen("openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null", "r");
    if (fp == NULL) {
        free(result);
        return NULL;
    }
    
    // Read output from command
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        size_t len = strlen(buffer);
        
        // Expand buffer if needed
        while (result_size + len >= result_capacity) {
            result_capacity *= 2;
            char *temp = (char *)realloc(result, result_capacity);
            if (temp == NULL) {
                free(result);
                pclose(fp);
                return NULL;
            }
            result = temp;
        }
        
        // Append buffer content to result
        memcpy(result + result_size, buffer, len);
        result_size += len;
    }
    
    // Close pipe and check command execution status
    if (pclose(fp) != 0) {
        free(result);
        return NULL;
    }
    
    // Null-terminate the result
    result[result_size] = '\0';
    
    // Return NULL if no output was generated
    if (result_size == 0) {
        free(result);
        return NULL;
    }
    
    return result;
}
```