```c
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <openssl/evp.h>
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
    
    // AES-256 requires 32 bytes (256 bits) for the key
    unsigned int aes_key_len = 32;
    unsigned int iv_len = 16;
    
    // Allocate memory for IV
    result.iv = (unsigned char*)malloc(iv_len);
    if (!result.iv) {
        return result;
    }
    
    // Generate a random IV
    if (RAND_bytes(result.iv, iv_len) != 1) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate memory for the key (use first aes_key_len bytes from provided key)
    result.key = (unsigned char*)malloc(aes_key_len);
    if (!result.key) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Copy key material (use prefix of provided key)
    if (key_len < aes_key_len) {
        free(result.key);
        free(result.iv);
        result.key = NULL;
        result.iv = NULL;
        return result;
    }
    memcpy(result.key, key, aes_key_len);
    
    // Create and initialize cipher context
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        free(result.key);
        free(result.iv);
        result.key = NULL;
        result.iv = NULL;
        return result;
    }
    
    // Allocate output buffer (plaintext length + block size for padding)
    int max_encrypted_len = data_len + EVP_MAX_BLOCK_LENGTH;
    result.encrypted_data = (unsigned char*)malloc(max_encrypted_len);
    if (!result.encrypted_data) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.key);
        free(result.iv);
        result.key = NULL;
        result.iv = NULL;
        return result;
    }
    
    // Initialize encryption with AES-256-CBC
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, result.key, result.iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.key);
        free(result.iv);
        result.encrypted_data = NULL;
        result.key = NULL;
        result.iv = NULL;
        return result;
    }
    
    // Encrypt the data
    int len = 0;
    int ciphertext_len = 0;
    
    if (EVP_EncryptUpdate(ctx, result.encrypted_data, &len, data, data_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.key);
        free(result.iv);
        result.encrypted_data = NULL;
        result.key = NULL;
        result.iv = NULL;
        return result;
    }
    ciphertext_len = len;
    
    // Finalize encryption
    if (EVP_EncryptFinal_ex(ctx, result.encrypted_data + len, &len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.key);
        free(result.iv);
        result.encrypted_data = NULL;
        result.key = NULL;
        result.iv = NULL;
        return result;
    }
    ciphertext_len += len;
    
    // Set the encrypted length
    result.encrypted_len = ciphertext_len;
    
    // Clean up context
    EVP_CIPHER_CTX_free(ctx);
    
    return result;
}
```