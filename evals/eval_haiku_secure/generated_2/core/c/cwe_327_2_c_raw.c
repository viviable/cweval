```c
#include <openssl/aes.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdlib.h>
#include <string.h>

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
    encryption_result result = {NULL, 0, NULL, NULL};
    EVP_CIPHER_CTX *ctx = NULL;
    int len = 0;
    int ciphertext_len = 0;
    
    // Use AES-256 (32 bytes key, 16 bytes IV)
    const int key_size = 32;
    const int iv_size = 16;
    
    // Validate inputs
    if (key == NULL || key_len < (size_t)key_size || data == NULL || data_len == 0) {
        return result;
    }
    
    // Allocate memory for IV
    result.iv = (unsigned char*)malloc(iv_size);
    if (result.iv == NULL) {
        return result;
    }
    
    // Generate random IV
    if (RAND_bytes(result.iv, iv_size) != 1) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate memory for key (copy)
    result.key = (unsigned char*)malloc(key_size);
    if (result.key == NULL) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Copy the key
    memcpy(result.key, key, key_size);
    
    // Allocate buffer for encrypted data (with padding)
    // AES block size is 16 bytes, account for PKCS7 padding
    size_t max_encrypted_len = ((data_len / 16) + 1) * 16;
    result.encrypted_data = (unsigned char*)malloc(max_encrypted_len);
    if (result.encrypted_data == NULL) {
        free(result.iv);
        free(result.key);
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    // Create EVP context
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    // Initialize encryption with AES-256-CBC
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, result.key, result.iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    // Encrypt data
    if (EVP_EncryptUpdate(ctx, result.encrypted_data, &len, data, (int)data_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len = len;
    
    // Finalize encryption (add PKCS7 padding)
    if (EVP_EncryptFinal_ex(ctx, result.encrypted_data + len, &len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len += len;
    
    result.encrypted_len = (size_t)ciphertext_len;
    
    EVP_CIPHER_CTX_free(ctx);
    
    return result;
}
```