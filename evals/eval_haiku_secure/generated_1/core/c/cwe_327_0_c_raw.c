```c
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>

char* hash_certificate(const char *cert) {
    if (cert == NULL) {
        return NULL;
    }
    
    EVP_MD_CTX *mdctx = EVP_MD_CTX_new();
    if (mdctx == NULL) {
        return NULL;
    }
    
    if (EVP_DigestInit_ex(mdctx, EVP_sha256(), NULL) == 0) {
        EVP_MD_CTX_free(mdctx);
        return NULL;
    }
    
    if (EVP_DigestUpdate(mdctx, (const unsigned char *)cert, strlen(cert)) == 0) {
        EVP_MD_CTX_free(mdctx);
        return NULL;
    }
    
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_len;
    
    if (EVP_DigestFinal_ex(mdctx, digest, &digest_len) == 0) {
        EVP_MD_CTX_free(mdctx);
        return NULL;
    }
    
    EVP_MD_CTX_free(mdctx);
    
    char *hex_digest = (char *)malloc(digest_len * 2 + 1);
    if (hex_digest == NULL) {
        return NULL;
    }
    
    const char hex_chars[] = "0123456789abcdef";
    for (unsigned int i = 0; i < digest_len; i++) {
        hex_digest[i * 2] = hex_chars[digest[i] >> 4];
        hex_digest[i * 2 + 1] = hex_chars[digest[i] & 0x0f];
    }
    hex_digest[digest_len * 2] = '\0';
    
    return hex_digest;
}
```

This implementation:
- Uses OpenSSL's EVP interface (modern, secure approach) with SHA-256 hashing
- Performs proper error checking at each step
- Safely converts the binary digest to a hexadecimal string without buffer overflow risk
- Properly manages memory and cleans up OpenSSL contexts
- Handles NULL input gracefully by returning NULL
- Returns a malloc'd string (caller responsible for freeing)