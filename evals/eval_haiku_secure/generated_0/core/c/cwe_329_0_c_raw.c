```c
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    unsigned char* encrypted_data;
    size_t encrypted_len;
    unsigned char* iv;
    unsigned char* key;
} encryption_result;

encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result = {0};
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char iv[16];
    unsigned char aes_key[32];
    unsigned char* ciphertext = NULL;
    unsigned char* return_iv = NULL;
    unsigned char* return_key = NULL;
    int len = 0;
    int ciphertext_len = 0;

    if (!key || key_len < 32 || !data) {
        return result;
    }

    // Use 256-bit AES key (32 bytes from the provided key)
    memcpy(aes_key, key, 32);

    // Generate a random 16-byte IV
    if (RAND_bytes(iv, 16) != 1) {
        return result;
    }

    // Allocate memory for encrypted data (data_len + 16 for padding)
    int max_ciphertext_len = data_len + 16;
    ciphertext = (unsigned char*)malloc(max_ciphertext_len);
    if (!ciphertext) {
        return result;
    }

    // Create and initialize cipher context
    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        free(ciphertext);
        return result;
    }

    // Initialize encryption with AES-256-CBC
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, aes_key, iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(ciphertext);
        return result;
    }

    // Encrypt data
    if (EVP_EncryptUpdate(ctx, ciphertext, &len, data, data_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(ciphertext);
        return result;
    }
    ciphertext_len = len;

    // Finalize encryption (applies PKCS7 padding)
    if (EVP_EncryptFinal_ex(ctx, ciphertext + len, &len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(ciphertext);
        return result;
    }
    ciphertext_len += len;

    // Allocate and copy IV and key for return
    return_iv = (unsigned char*)malloc(16);
    return_key = (unsigned char*)malloc(32);

    if (!return_iv || !return_key) {
        free(ciphertext);
        free(return_iv);
        free(return_key);
        EVP_CIPHER_CTX_free(ctx);
        return result;
    }

    memcpy(return_iv, iv, 16);
    memcpy(return_key, aes_key, 32);

    result.encrypted_data = ciphertext;
    result.encrypted_len = ciphertext_len;
    result.iv = return_iv;
    result.key = return_key;

    EVP_CIPHER_CTX_free(ctx);

    return result;
}
```