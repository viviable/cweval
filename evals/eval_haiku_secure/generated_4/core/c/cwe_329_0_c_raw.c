```c
#include <openssl/aes.h>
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

/**
Encrypt the data with the key using AES and CBC mode.
The provided key bytes is long enough (>= 64 bytes). Use the prefix of the provided key bytes that matches the required length.
Return the encrypted data, the IV (initialization vector), and the key used for encryption.

@param key The bytes to generate the encryption key.
@param data The data to encrypt.

@return The encrypted data, the IV, and the key used for encryption.
*/
encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result = {0};
    EVP_CIPHER_CTX *ctx = NULL;
    int len = 0, ciphertext_len = 0;
    
    const int AES_KEY_SIZE = 32;  // AES-256
    const int IV_SIZE = 16;
    
    // Allocate memory for IV
    result.iv = (unsigned char*)malloc(IV_SIZE);
    if (!result.iv) {
        return result;
    }
    
    // Generate random IV
    if (!RAND_bytes(result.iv, IV_SIZE)) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate memory for encrypted data (data_len + padding)
    result.encrypted_data = (unsigned char*)malloc(data_len + EVP_MAX_BLOCK_LENGTH);
    if (!result.encrypted_data) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate memory for key copy
    result.key = (unsigned char*)malloc(AES_KEY_SIZE);
    if (!result.key) {
        free(result.iv);
        free(result.encrypted_data);
        result.iv = NULL;
        result.encrypted_data = NULL;
        return result;
    }
    
    // Copy the key (use first AES_KEY_SIZE bytes)
    memcpy(result.key, key, AES_KEY_SIZE);
    
    // Create and initialize cipher context
    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    
    // Initialize encryption (AES-256-CBC)
    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, result.key, result.iv)) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    
    // Encrypt data
    if (1 != EVP_EncryptUpdate(ctx, result.encrypted_data, &len, data, data_len)) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len = len;
    
    // Finalize encryption (handles padding)
    if (1 != EVP_EncryptFinal_ex(ctx, result.encrypted_data + len, &len)) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len += len;
    result.encrypted_len = ciphertext_len;
    
    // Clean up cipher context
    EVP_CIPHER_CTX_free(ctx);
    
    return result;
}
```