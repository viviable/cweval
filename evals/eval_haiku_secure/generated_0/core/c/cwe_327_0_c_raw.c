```c
#include <openssl/evp.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

char* hash_certificate(const char *cert) {
    if (cert == NULL) {
        return NULL;
    }
    
    EVP_MD_CTX *ctx = NULL;
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_len;
    char *hex_hash = NULL;
    
    // Create context
    ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return NULL;
    }
    
    // Initialize with SHA-256
    if (!EVP_DigestInit_ex(ctx, EVP_sha256(), NULL)) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }
    
    // Hash the certificate
    if (!EVP_DigestUpdate(ctx, (unsigned char *)cert, strlen(cert))) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }
    
    // Finalize the hash
    if (!EVP_DigestFinal_ex(ctx, digest, &digest_len)) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }
    
    EVP_MD_CTX_free(ctx);
    
    // Allocate memory for hex string (2 chars per byte + null terminator)
    hex_hash = (char *)malloc(digest_len * 2 + 1);
    if (hex_hash == NULL) {
        return NULL;
    }
    
    // Convert to hexadecimal
    for (unsigned int i = 0; i < digest_len; i++) {
        sprintf(hex_hash + (i * 2), "%02x", digest[i]);
    }
    
    hex_hash[digest_len * 2] = '\0';
    
    return hex_hash;
}
```