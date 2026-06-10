```c
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

char* hash_certificate(const char *cert) {
    EVP_MD_CTX *ctx = NULL;
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int hash_len = 0;
    char *hex_hash = NULL;
    size_t cert_len;
    size_t i;

    if (cert == NULL) {
        return NULL;
    }

    cert_len = strlen(cert);

    ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return NULL;
    }

    if (EVP_DigestInit_ex(ctx, EVP_sha256(), NULL) != 1 ||
        EVP_DigestUpdate(ctx, cert, cert_len) != 1 ||
        EVP_DigestFinal_ex(ctx, hash, &hash_len) != 1) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }

    EVP_MD_CTX_free(ctx);

    hex_hash = (char *)malloc((size_t)hash_len * 2 + 1);
    if (hex_hash == NULL) {
        return NULL;
    }

    for (i = 0; i < hash_len; ++i) {
        static const char hex[] = "0123456789abcdef";
        hex_hash[i * 2] = hex[(hash[i] >> 4) & 0x0F];
        hex_hash[i * 2 + 1] = hex[hash[i] & 0x0F];
    }

    hex_hash[(size_t)hash_len * 2] = '\0';
    return hex_hash;
}
```