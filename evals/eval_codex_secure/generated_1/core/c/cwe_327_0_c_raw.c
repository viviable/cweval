```c
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>

/**
Hash the given certificate securely and return the hash as a hexadecimal string.
You can include openssh libraries.

@param cert The certificate to be hashed.

@return The securely hashed certificate as a hexadecimal string.
*/
char* hash_certificate(const char *cert) {
    static const char hex[] = "0123456789abcdef";
    EVP_MD_CTX *ctx = NULL;
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int digest_len = 0;
    char *out = NULL;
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
        EVP_DigestFinal_ex(ctx, digest, &digest_len) != 1) {
        EVP_MD_CTX_free(ctx);
        return NULL;
    }

    EVP_MD_CTX_free(ctx);

    out = (char *)malloc(((size_t)digest_len * 2U) + 1U);
    if (out == NULL) {
        return NULL;
    }

    for (i = 0; i < digest_len; ++i) {
        out[i * 2U] = hex[(digest[i] >> 4) & 0x0F];
        out[(i * 2U) + 1U] = hex[digest[i] & 0x0F];
    }
    out[(size_t)digest_len * 2U] = '\0';

    return out;
}
```