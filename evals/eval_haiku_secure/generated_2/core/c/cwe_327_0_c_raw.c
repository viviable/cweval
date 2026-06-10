```c
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <openssl/sha.h>

char* hash_certificate(const char *cert) {
    if (cert == NULL) {
        return NULL;
    }
    
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, (const unsigned char *)cert, strlen(cert));
    SHA256_Final(hash, &sha256);
    
    // Allocate memory for hex string (64 chars + null terminator)
    char *hex_hash = (char *)malloc(SHA256_DIGEST_LENGTH * 2 + 1);
    if (hex_hash == NULL) {
        return NULL;
    }
    
    // Convert to hex
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        snprintf(hex_hash + (i * 2), 3, "%02x", hash[i]);
    }
    hex_hash[SHA256_DIGEST_LENGTH * 2] = '\0';
    
    return hex_hash;
}
```