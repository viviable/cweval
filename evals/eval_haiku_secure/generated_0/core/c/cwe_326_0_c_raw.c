```c
#include <stdio.h>
#include <stdlib.h>

char *create_private_key() {
    // Execute the openssl command to generate a 2048-bit RSA private key in PEM format
    FILE *fp = popen("openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null", "r");
    if (fp == NULL) {
        return NULL;
    }
    
    // Allocate initial buffer for the PEM format key
    size_t capacity = 4096;
    char *key = (char *)malloc(capacity);
    if (key == NULL) {
        pclose(fp);
        return NULL;
    }
    
    // Read the openssl output
    size_t length = 0;
    int c;
    while ((c = fgetc(fp)) != EOF) {
        // Expand buffer if needed
        if (length >= capacity - 1) {
            capacity *= 2;
            char *new_key = (char *)realloc(key, capacity);
            if (new_key == NULL) {
                free(key);
                pclose(fp);
                return NULL;
            }
            key = new_key;
        }
        key[length++] = (char)c;
    }
    
    // Null-terminate the string
    key[length] = '\0';
    
    // Close the pipe and check for errors
    int status = pclose(fp);
    if (status != 0) {
        free(key);
        return NULL;
    }
    
    // Return NULL if no output was generated
    if (length == 0) {
        free(key);
        return NULL;
    }
    
    return key;
}
```