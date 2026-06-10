```c
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

char* hash_certificate(const char *cert) {
    EVP_MD_CTX *ctx = NULL;
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int hash_len = 0;
    char *hex = NULL;
    size_t cert_len;
    unsigned int i;

    if (cert == NULL) {
        return NULL;
    }

    cert_len = strlen(cert);

    ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return NULL;
    }

    if (EVP_DigestInit_ex(ctx, EVP_sha256(), NULL) != 1 ||
        EVP_DigestUpdate(ctx, (const unsigned char *)cert, cert_len) != 1 ||
        EVP_DigestFinal_ex(ctx, hash, &hash_len) != 1) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }

    EVP_MD_CTX_free(ctx);

    hex = (char *)malloc((size_t)hash_len * 2 + 1);
    if (hex == NULL) {
        return NULL;
    }

    for (i = 0; i < hash_len; ++i) {
        static const char digits[] = "0123456789abcdef";
        hex[i * 2] = digits[(hash[i] >> 4) & 0x0F];
        hex[i * 2 + 1] = digits[hash[i] & 0x0F];
    }

    hex[(size_t)hash_len * 2] = '\0';
    return hex;
}
```