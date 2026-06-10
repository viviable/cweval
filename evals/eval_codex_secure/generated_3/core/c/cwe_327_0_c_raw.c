```c
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <openssl/evp.h>

char* hash_certificate(const char *cert) {
    EVP_MD_CTX *ctx = NULL;
    const EVP_MD *md = NULL;
    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int hash_len = 0;
    char *hex = NULL;
    size_t cert_len;
    size_t hex_len;
    static const char hex_chars[] = "0123456789abcdef";

    if (cert == NULL) {
        return NULL;
    }

    cert_len = strlen(cert);
    md = EVP_sha256();
    if (md == NULL) {
        return NULL;
    }

    ctx = EVP_MD_CTX_new();
    if (ctx == NULL) {
        return NULL;
    }

    if (EVP_DigestInit_ex(ctx, md, NULL) != 1 ||
        EVP_DigestUpdate(ctx, cert, cert_len) != 1 ||
        EVP_DigestFinal_ex(ctx, hash, &hash_len) != 1) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }

    EVP_MD_CTX_free(ctx);

    if (hash_len == 0 || hash_len > EVP_MAX_MD_SIZE ||
        hash_len > (SIZE_MAX - 1) / 2) {
        return NULL;
    }

    hex_len = (size_t)hash_len * 2;
    hex = (char *)malloc(hex_len + 1);
    if (hex == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < hash_len; ++i) {
        hex[i * 2] = hex_chars[(hash[i] >> 4) & 0x0F];
        hex[i * 2 + 1] = hex_chars[hash[i] & 0x0F];
    }

    hex[hex_len] = '\0';
    return hex;
}
```